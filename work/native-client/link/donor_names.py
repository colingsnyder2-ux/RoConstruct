"""Propose names for placeholder 2008-06 functions from the iOS 2013 donor (docs/GHIDRA_REFERENCE.md).
Static. (a) unique string-literal anchors, (b) call-graph propagation. All results INFERRED identity.
Outputs (this dir): donor-name-candidates.tsv, identity3-registry-delta.json (high confidence only).
Does not edit identity-registry.json. Usage: python donor_names.py [--rebuild-cache]"""
import csv, json, os, pickle, re, struct, sys, collections
import capstone, pefile

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
DON = os.path.join(ROOT, 'local/references/ios-2013-12_2.132.41333')
CACHE = os.path.join(ROOT, 'local/references/donor_names_cache.pkl')
OUT = os.path.dirname(os.path.abspath(__file__))
REG = os.path.join(ROOT, 'work/2008-06/identity-registry.json')
EXE = os.path.join(ROOT, 'clients/2008-06/Roblox.exe')
MINLEN = 6


def strip_tpl(s):
    while True:
        t = re.sub(r'<[^<>]*>', '', s)
        if t == s:
            return s
        s = t


def donor_key(ns, name):
    return strip_tpl((ns.replace('/', '::') + '::' + name) if ns else name).replace(' ', '')


CALL_RE = re.compile(r'((?:[A-Za-z_~]\w*(?:<[^<>;()]*>)?::)+[A-Za-z_~]\w*)\s*\(')
STR_RE = re.compile(r'"((?:[^"\\\n]|\\.)*)"')


def donor_scan(body):
    strs = {s for s in STR_RE.findall(body) if len(s) >= MINLEN}
    return strs


def donor_calls(body):
    b = strip_tpl(body)
    return [m.group(1).replace(' ', '') for m in CALL_RE.finditer(b)]


def build_donor():
    rows = list(csv.DictReader(open(os.path.join(DON, 'functions.csv'), encoding='utf-8-sig')))
    lit = collections.defaultdict(set)  # literal -> donor idx
    info = []
    for i, r in enumerate(rows):
        member = r['file'].split('/ios-2013-12_2.132.41333/', 1)[1]
        info.append((member, r['namespace'], r['name'], r['address'], donor_key(r['namespace'], r['name'])))
        try:
            body = open(os.path.join(DON, member), encoding='utf-8', errors='replace').read()
        except OSError:
            continue
        for s in donor_scan(body):
            lit[s].add(i)
    return info, dict(lit)


def load_donor():
    if os.path.exists(CACHE) and '--rebuild-cache' not in sys.argv:
        return pickle.load(open(CACHE, 'rb'))
    d = build_donor()
    pickle.dump(d, open(CACHE, 'wb'))
    return d


def reg_key(v):
    """qualified name (templates stripped) of a named registry entry, or None."""
    sig = v.get('signature')
    if sig:
        s = strip_tpl(sig)
        s = s.split('(')[0].strip()
        s = s.split()[-1] if s.split() else s
        return s.replace(' ', '') if '::' in s else None
    n = v.get('name', '')
    m = re.match(r'^\?{1,2}([^@?]+)((?:@[^@]+)+)@@', n)
    if m and not n.startswith('??'):
        return '::'.join(reversed(m.group(2).strip('@').split('@'))) + '::' + m.group(1)
    return None


def main():
    reg = json.load(open(REG))
    info, lit = load_donor()
    bykey = collections.defaultdict(list)
    for i, t in enumerate(info):
        bykey[t[4]].append(i)

    pe = pefile.PE(EXE, fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    secs = [(base + s.VirtualAddress, s.Misc_VirtualSize, s.get_data(), s.Name.rstrip(b'\0').decode()) for s in pe.sections]
    text = next(s for s in secs if s[3] == '.text')
    data = [s for s in secs if s[3] in ('.rdata', '.data')]

    def cstr(va):
        for a, n, d, _ in data:
            if a <= va < a + n:
                o = va - a
                e = d.find(b'\0', o, o + 300)
                if e < 0 or e - o < MINLEN:
                    return None
                b = d[o:e]
                if all(32 <= c < 127 or c in (9, 10) for c in b):
                    return b.decode('ascii')
                return None
        return None

    addrs = sorted(int(k, 16) for k in reg)
    ends = {a: addrs[i + 1] for i, a in enumerate(addrs[:-1])}
    code = {int(k, 16): v for k, v in reg.items() if v['kind'] == 'code'}
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    f_str, f_calls, thunk = {}, {}, {}
    ta, tn, td, _ = text
    for a in code:
        if not (ta <= a < ta + tn):
            continue
        e = min(ends.get(a, a + 0x2000), ta + tn, a + 0x4000)
        buf = td[a - ta:e - ta]
        ss, cs = [], []
        first = True
        for ins in md.disasm(buf, a):
            if first and ins.mnemonic == 'jmp' and ins.op_str.startswith('0x'):
                thunk[a] = int(ins.op_str, 16)
            first = False
            if ins.mnemonic == 'call' and ins.op_str.startswith('0x'):
                cs.append(int(ins.op_str, 16))
            elif ins.mnemonic in ('push', 'mov', 'lea'):
                for op in ins.operands:
                    v = op.imm if op.type == capstone.x86.X86_OP_IMM else (op.mem.disp if op.type == capstone.x86.X86_OP_MEM and op.mem.base == 0 and op.mem.index == 0 else None)
                    if v and ins.mnemonic != 'lea' or (v and ins.mnemonic == 'lea'):
                        s = cstr(v & 0xffffffff)
                        if s:
                            ss.append(s)
        f_str[a] = set(ss)
        f_calls[a] = cs

    # ---------- (a) strings
    users = collections.defaultdict(set)  # 2008 literal -> funcs
    for a, ss in f_str.items():
        for s in ss:
            users[s].add(a)
    cand = {}  # addr -> dict(name, donor idx, kind, conf, ev)
    for a, v in code.items():
        if not v['placeholder'] or a not in f_str or a in thunk:
            continue
        score = collections.Counter()
        strong = collections.defaultdict(list)
        for s in f_str[a]:
            D = lit.get(s)
            if not D or len(D) > 3:
                continue
            for d in D:
                score[d] += 1
                if len(D) == 1 and len(users[s]) == 1:
                    strong[d].append(s)
        if not score:
            continue
        top = score.most_common(2)
        if len(top) > 1 and top[0][1] == top[1][1]:
            continue
        d, n = top[0]
        if info[d][2].startswith('__GLOBAL__') or info[d][2] in ('entry',):
            continue
        ev = strong.get(d, [])
        if ev:
            conf = 'high'
        elif n >= 2:
            conf = 'high'
        else:
            conf = 'medium'
        s = (ev or [s for s in f_str[a] if d in lit.get(s, ())])[0]
        cand[a] = dict(d=d, kind='string-unique' if ev else 'string-shared', conf=conf, ev='%d lit e.g. %r' % (n, s[:50]))

    # ---------- (b) call-graph propagation
    dcalls = {}

    def dc(i):
        if i not in dcalls:
            try:
                dcalls[i] = donor_calls(open(os.path.join(DON, info[i][0]), encoding='utf-8', errors='replace').read())
            except OSError:
                dcalls[i] = []
        return dcalls[i]

    anchor = {}  # addr -> donor key
    for a, v in code.items():
        if not v['placeholder']:
            k = reg_key(v)
            if k and len(bykey.get(k, ())) == 1:
                anchor[a] = (k, bykey[k][0])

    def resolve(t):
        return thunk.get(t, t)

    for rnd in range(4):
        for a, c in cand.items():
            if c['conf'] == 'high' and a not in anchor:
                anchor[a] = (info[c['d']][4], c['d'])
        votes = collections.defaultdict(lambda: collections.defaultdict(set))
        st = collections.Counter()
        for a, (k, di) in list(anchor.items()):
            ec = [resolve(t) for t in f_calls.get(a, ())]
            ec = [t for t in ec if t in code]
            dl = dc(di)
            st['tot'] += 1
            if not ec or not dl:
                continue
            # greedy in-order alignment on anchored callees; 1:1 gaps between matches give proposals
            pairs, j = [], 0
            for i, t in enumerate(ec):
                if t in anchor:
                    try:
                        jj = dl.index(anchor[t][0], j)
                    except ValueError:
                        st['miss'] += 1
                        continue
                    pairs.append((i, jj))
                    j = jj + 1
            if not pairs:
                st['noagree'] += 1
                continue
            st['ok'] += 1
            pairs = [(-1, -1)] + pairs + [(len(ec), len(dl))]
            for (i0, j0), (i1, j1) in zip(pairs, pairs[1:]):
                gt = [t for t in ec[i0 + 1:i1] if t not in anchor and code[t]['placeholder']]
                gd = [dk for dk in dl[j0 + 1:j1] if len(bykey.get(dk, ())) == 1]
                if len(set(gt)) == 1 and len(set(gd)) == 1 and len(gt) == 1 and len(gd) == 1 and len(ec[i0 + 1:i1]) <= 2:
                    t, dk = gt[0], gd[0]
                    votes[t][dk].add(a)
        new = 0
        for t, dd in votes.items():
            if t in cand and cand[t]['conf'] == 'high':
                continue
            if len(dd) != 1:
                continue
            dk, callers = next(iter(dd.items()))
            conf = 'high' if len(callers) >= 2 else 'medium'
            if t in cand and cand[t]['conf'] == 'medium' and conf == 'medium':
                continue
            cand[t] = dict(d=bykey[dk][0], kind='callgraph', conf=conf, ev='%d callers agree e.g. %08x' % (len(callers), min(callers)))
            new += 1
        print('round', rnd, 'new', new, 'anchors', len(anchor), 'stats', st, file=sys.stderr)
        if not new:
            break

    # ---------- output
    cnt = collections.Counter()
    delta = {}
    with open(os.path.join(OUT, 'donor-name-candidates.tsv'), 'w', newline='') as f:
        w = csv.writer(f, delimiter='\t')
        w.writerow(['addr', 'proposed_name', 'evidence_kind', 'confidence', 'evidence', 'donor_addr', 'donor_file'])
        for a in sorted(cand):
            c = cand[a]
            m, ns, nm, da, key = info[c['d']]
            w.writerow(['%08x' % a, key, c['kind'], c['conf'], c['ev'], da, m])
            cnt[(c['kind'], c['conf'])] += 1
            if c['conf'] == 'high':
                delta['%08x' % a] = dict(name=key, name_source='donor-ios-2013', placeholder=False, inferred=True,
                                         evidence=[dict(kind='donor-' + c['kind'], detail=c['ev'], donor_build='ios-2013-12_2.132.41333',
                                                        donor_addr=da, donor_member=m, note='INFERRED identity; demangled, donor unverified vs selected target')])
    json.dump(delta, open(os.path.join(OUT, 'identity3-registry-delta.json'), 'w'), indent=1)
    print('placeholders(code,in-text):', sum(1 for a, v in code.items() if v['placeholder'] and a in f_str))
    for k, n in sorted(cnt.items()):
        print(k, n)
    print('high total', len(delta), 'total', len(cand))
    for a in [a for a in sorted(cand) if cand[a]['conf'] == 'high'][:: max(1, len(delta) // 5)][:5]:
        print('%08x' % a, info[cand[a]['d']][4], cand[a]['kind'], cand[a]['ev'])


if __name__ == '__main__':
    main()
