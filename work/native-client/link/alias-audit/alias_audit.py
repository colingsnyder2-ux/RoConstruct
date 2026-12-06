"""Alias audit: collect /alternatename pairs, resolve chains, verify against original exe.
Run: python alias_audit.py   (writes report.json, summary.md next to it)"""
import re, json, os, struct, sys, collections, difflib, bisect
R = r'C:\Users\colin\RoConstruct'
HERE = os.path.dirname(os.path.abspath(__file__))
RSP = R + r'\work\native-client\link\canonical.rsp'
EXE = R + r'\out\one-build\run\dev-datafix-20261205-playsolo9.exe'
MAP = R + r'\out\one-build\run\dev-datafix-20261205-playsolo9.map'
ORIG = R + r'\work\donorfree-route\run\RobloxOrig.exe'
FMAP = R + r'\docs\function-map.json'
ALT = re.compile(rb'/alternatename:([^\s\x00=]+)=([^\s\x00]+)')
H8 = re.compile(r'(?:func|sub|fn|loc)_([0-9a-fA-F]{8})')

def collect():
    pairs = []  # (from,to,source)
    files = []
    for ln in open(RSP, encoding='utf-8', errors='replace'):
        ln = ln.strip().strip('"')
        if ln.startswith('/alternatename:'):
            f, t = ln[15:].split('=', 1)
            pairs.append((f, t, 'rsp'))
        elif not ln.startswith('/'):
            files.append(ln)
    missing = []
    for p in files:
        if not os.path.isfile(p): missing.append(p); continue
        d = open(p, 'rb').read()
        for m in ALT.finditer(d):
            pairs.append((m.group(1).decode(), m.group(2).decode(), os.path.basename(p)))
    return pairs, files, missing

def parse_map():
    syms = {}; rows = []
    rx = re.compile(r'^\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(f\s+)?(i\s+)?(\S+)\s*$')
    started = False
    for ln in open(MAP, encoding='latin1'):
        if 'Publics by Value' in ln: started = True; continue
        if not started: continue
        m = rx.match(ln)
        if m:
            n, va, f, i, prov = m.groups()
            syms.setdefault(n, (int(va, 16), prov))
            rows.append((int(va, 16), n, prov, bool(f)))
    return syms, rows


import pefile, capstone
class Img:
    def __init__(self, path):
        self.pe = pefile.PE(path, fast_load=True); self.base = self.pe.OPTIONAL_HEADER.ImageBase
        self.secs = [(self.base + x.VirtualAddress, x.Misc_VirtualSize, x.get_data()) for x in self.pe.sections]
    def read(self, va, n):
        for b, sz, d in self.secs:
            if b <= va < b + len(d): return d[va - b: va - b + n]
        return b''
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
NUM = re.compile(r'0x[0-9a-f]+|\b\d+\b')
def disasm(img, va, size):
    code = img.read(va, size)
    code = code.rstrip(b'\xcc') or code
    out = []  # (addr, norm, calltarget or None)
    for i in md.disasm(code, va):
        t = None
        if i.mnemonic == 'call' and code[i.address - va] == 0xE8:
            t = (i.address + 5 + struct.unpack('<i', code[i.address - va + 1:i.address - va + 5])[0]) & 0xffffffff
            n = 'call'
        elif i.mnemonic in ('call', 'jmp') or i.mnemonic.startswith('j'):
            n = i.mnemonic
        else:
            n = i.mnemonic + ' ' + NUM.sub('N', i.op_str)
        out.append((i.address, n, t))
    return out
def ratio(a, b):
    if not a or not b: return 0.0
    return difflib.SequenceMatcher(None, [x[1] for x in a], [x[1] for x in b], autojunk=False).ratio()
def align_calls(a, b):
    sm = difflib.SequenceMatcher(None, [x[1] for x in a], [x[1] for x in b], autojunk=False)
    out = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal':
            for k in range(i2 - i1):
                if a[i1 + k][2] is not None: out.append((a[i1 + k][0], a[i1 + k][2], b[j1 + k][2]))
    return out

# ---- COFF parsing
def coff(path):
    d = open(path, 'rb').read()
    if d[:2] != b'\x4c\x01': return None
    nsec, _, symptr, nsym = struct.unpack_from('<HIII', d, 2)
    st = symptr + 18 * nsym
    def name(o):
        raw = d[o:o + 8]
        if raw[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', raw, 4)[0]; e = d.index(b'\0', st + off); return d[st + off:e].decode('latin1')
        return raw.rstrip(b'\0').decode('latin1')
    secs = []
    for i in range(nsec):
        o = 20 + 40 * i
        rawsz, rawptr, relptr, _, nrel = struct.unpack_from('<IIIIH', d, o + 16)
        flags = struct.unpack_from('<I', d, o + 36)[0]
        secs.append(dict(name=name(o), size=rawsz, relptr=relptr, nrel=nrel, flags=flags))
    syms = []; i = 0
    while i < nsym:
        o = symptr + 18 * i
        val, sec, typ, sc, na = struct.unpack_from('<IhHBB', d, o + 8)
        syms.append((name(o), val, sec, typ, sc)); syms.extend([None] * na); i += 1 + na
    return d, secs, syms


def main():
    pairs, files, missing = collect()
    syms, rows = parse_map()
    first = {}; allto = collections.defaultdict(list)
    for f, t, s in pairs:
        first.setdefault(f, t)
        if t not in [x for x, _ in allto[f]]: allto[f].append((t, s))
    conflicts = {f: [t for t, _ in v] for f, v in allto.items() if len(v) > 1}
    def is_import(n): return '.dll!' in n.lower()
    def resolve(n, depth=0):
        """follow aliases trying every candidate TO (first listed preferred). returns (name, hops, kind) kind: defined|import|undefined"""
        if n in syms: return n, depth, 'defined'
        if is_import(n):
            b = n.split('!', 1)[1]
            for c in (b, '__imp_' + b, '_imp_' + b):
                if c in syms: return c, depth, 'defined'
            return n, depth, 'import'
        if depth > 8: return n, depth, 'undefined'
        for t, _ in allto.get(n, []):
            r = resolve(t, depth + 1)
            if r[2] != 'undefined': return r
        return (first.get(n) or n), depth + 1, 'undefined'
    rows.sort(); starts = [r[0] for r in rows]
    byva = collections.defaultdict(list)
    for va, n, p, f in rows: byva[va].append((n, p))
    provfn = collections.Counter(p for va, n, p, f in rows if f)
    def ext(va):
        i = bisect.bisect_right(starts, va)
        nxt = starts[i] if i < len(starts) else va + 0x400
        return min(max(nxt - va, 1), 0x4000)
    ours = Img(EXE); orig = Img(ORIG)
    fm = json.load(open(FMAP))['functions']
    osz = {a: s for a, s, *_ in fm}
    # ---- scan objs
    undef = collections.defaultdict(set); sites = []
    for p in files:
        if not p.lower().endswith('.obj') or not os.path.isfile(p): continue
        c = coff(p)
        if not c: continue
        d, secs, sy = c
        fnsyms = collections.defaultdict(list)
        for s in sy:
            if s is None: continue
            n, val, sec, typ, sc = s
            if sc == 2 and sec == 0 and val == 0: undef[n].add(os.path.basename(p))
            elif sec > 0 and typ == 0x20 and sc in (2, 3): fnsyms[sec].append((val, n))
        base = os.path.basename(p); bh = H8.findall(base)
        for si, sc_ in enumerate(secs, 1):
            if not (sc_['flags'] & 0x20) or not sc_['nrel'] or si not in fnsyms: continue
            fl = sorted(fnsyms[si])
            for k in range(sc_['nrel']):
                vaddr, idx, typ = struct.unpack_from('<IIH', d, sc_['relptr'] + 10 * k)
                if typ != 0x14: continue
                t = sy[idx]
                if t is None or not (t[4] == 2 and t[2] == 0): continue
                cand = [x for x in fl if x[0] <= vaddr]
                if not cand: continue
                val, fn = cand[-1]
                sites.append(dict(obj=base, fn=fn, off=vaddr - val, target=t[0], fnhex=(H8.findall(fn) or bh or [None])[0]))

    live = collections.defaultdict(list)   # FROM -> [(obj, section, reltype, owner)] refs from symbols present in the map
    for p in files:
        if not p.lower().endswith('.obj') or not os.path.isfile(p): continue
        c = coff(p)
        if not c: continue
        d, secs, sy = c
        owners = collections.defaultdict(list)
        for s_ in sy:
            if s_ and s_[2] > 0 and s_[4] in (2, 3) and not s_[0].startswith('.'): owners[s_[2]].append((s_[1], s_[0]))
        for si, sc_ in enumerate(secs, 1):
            if not sc_['nrel']: continue
            ow = sorted(owners[si])
            for k in range(sc_['nrel']):
                va, idx, typ = struct.unpack_from('<IIH', d, sc_['relptr'] + 10 * k)
                t = sy[idx]
                if not t or t[2] != 0 or t[4] != 2 or t[0] not in first or t[0] in syms: continue
                cand = [x for x in ow if x[0] <= va]
                own = cand[-1][1] if cand else None
                if own in syms: live[t[0]].append(dict(obj=os.path.basename(p), sec=sc_['name'], type='rel32' if typ == 0x14 else 'dir32' if typ == 6 else str(typ), owner=own))
    def active(f): return f in first and f not in syms
    # ---- classify all aliases
    chains = []; per = {}
    for f in first:
        r = resolve(f)
        n = r[0]
        if r[1] > 1 and r[2] == 'defined': chains.append((f, r[0], r[1]))
    # ---- alias use in linked code
    used = collections.defaultdict(list)   # FROM -> sites with linked caller
    for s in sites:
        if active(s['target']) and s['fn'] in syms: used[s['target']].append(s)
    # ---- orig function skeleton index (lazy)
    oidx = {}
    def oskel(a):
        if a not in oidx: oidx[a] = disasm(orig, a, osz[a])
        return oidx[a]
    allo = sorted(osz)
    def find_orig(ska):
        n = len(ska)
        cm = collections.Counter(x[1] for x in ska)
        best = []
        for a in allo:
            sz = osz[a]
            if sz < 5 * n * 0.4 or sz > 5 * n * 4: continue
            sk = oskel(a)
            if not (0.6 * n <= len(sk) <= 1.6 * n): continue
            cb = collections.Counter(x[1] for x in sk)
            if sum((cm & cb).values()) < 0.8 * max(n, len(sk)): continue
            best.append((ratio(ska, sk), a))
        best.sort(reverse=True)
        return best[:2]
    def idents(va):
        ids = set()
        for n, p in byva.get(va, []):
            for h in H8.findall(n): ids.add(int(h, 16))
            ph = H8.findall(p)
            if ph and provfn[p] == 1: ids.add(int(ph[0], 16))
        return ids
    def verdict(tva, X):
        ids = idents(tva)
        if X in ids: return 'correct', 'identity'
        a = disasm(ours, tva, ext(tva)); b = disasm(orig, X, osz.get(X) or 0x200)
        r = ratio(a, b)
        if ids and any(i in osz for i in ids) and r < .8: return 'wrong', 'identity=%s r=%.2f' % (','.join('%08x' % i for i in sorted(ids)), r)
        if len(a) < 4 and len(b) < 4: return ('correct' if r > .99 else 'unverifiable'), 'tiny r=%.2f' % r
        if r >= .8: return 'correct', 'body r=%.2f' % r
        if r < .4: return 'wrong', 'body r=%.2f' % r
        return 'unverifiable', 'body r=%.2f' % r
    callers = {}
    evid = collections.defaultdict(list)
    stat = collections.Counter()
    for f, ss in used.items():
        to, hops, kind = resolve(f)
        if kind != 'defined': stat['site_unresolved'] += len(ss); continue
        for s in ss:
            fn = s['fn']; cva = syms[fn][0]
            if fn not in callers:
                A = int(s['fnhex'], 16) if s['fnhex'] and int(s['fnhex'], 16) in osz else None
                how = 'name'
                a = disasm(ours, cva, ext(cva))
                if A is None:
                    m = find_orig(a); how = 'match'
                    A = m[0][1] if m and m[0][0] >= .85 and (len(m) == 1 or m[0][0] - m[1][0] > .03) else None
                    conf = m[0][0] if m else 0
                else: conf = ratio(a, oskel(A))
                callers[fn] = (A, how, conf, a, disasm(orig, A, osz[A]) if A else None)
            A, how, conf, a, b = callers[fn]
            if A is None or conf < .5: stat['caller_unmatched'] += 1; evid[(f, to)].append(dict(caller=fn, verdict='unverifiable', why='caller has no orig match')); continue
            al = align_calls(a, b)
            site = cva + s['off'] - 1
            hit = [x for x in al if x[0] == site]
            if not hit: stat['site_unaligned'] += 1; evid[(f, to)].append(dict(caller=fn, orig_caller='%08x' % A, verdict='unverifiable', why='call not aligned')); continue
            _, t_o, X = hit[0]
            if X is None or t_o != syms[to][0]: stat['site_odd'] += 1; evid[(f, to)].append(dict(caller=fn, verdict='unverifiable', why='orig not direct call')); continue
            v, why = verdict(t_o, X)
            evid[(f, to)].append(dict(caller=fn, obj=s['obj'], orig_caller='%08x' % A, caller_how='%s r=%.2f' % (how, conf), expected='%08x' % X, verdict=v, why=why))
    # ---- method A: func_XXXXXXXX aliases (address is in FROM)
    for f in first:
        h = H8.findall(f)
        if not h or not active(f) or f not in undef: continue
        X = int(h[0], 16)
        if X not in osz: continue
        to, hops, kind = resolve(f)
        if kind != 'defined' or to not in syms: continue
        v, why = verdict(syms[to][0], X)
        evid[(f, to)].append(dict(caller='(FROM encodes address)', expected='%08x' % X, verdict=v, why=why))

    have = {f for (f, to) in evid}
    for f, refs in live.items():
        if f in have: continue
        to, hops, kind = resolve(f)
        evid[(f, to)].append(dict(caller=refs[0]['owner'], verdict='unverifiable', why='%s ref in %s (%s)' % (refs[0]['type'], refs[0]['sec'], kind)))
    byhex = collections.defaultdict(list)
    for va, n, p, f in rows:
        for h in H8.findall(n): byhex[int(h, 16)].append(n)
        ph = H8.findall(p)
        if ph and provfn[p] == 1: byhex[int(ph[0], 16)].append(n)
    byname = collections.defaultdict(list)
    for n in syms:
        m_ = re.match(r'\??\??\$?\??(\w+)@', n)
        if m_: byname[m_.group(1)].append(n)
    def suggest(f, exp):
        out = []
        if exp is not None: out += byhex.get(int(exp, 16), [])[:3]
        else:
            h = H8.findall(f)
            if h: out += byhex.get(int(h[0], 16), [])[:3]
        m_ = re.match(r'\??\??\$?\??(\w+)@', f)
        if not out and m_: out += [n for n in byname.get(m_.group(1), []) if n != f][:4]
        return out
    out = []
    cnt = collections.Counter()
    for (f, to), ev in evid.items():
        vs = {e['verdict'] for e in ev}
        v = 'wrong' if 'wrong' in vs else 'correct' if 'correct' in vs else 'unverifiable'
        cnt[('live_' if f in live else 'dormant_') + v] += 1
        exp = next((e['expected'] for e in ev if e.get('expected') and e['verdict'] == 'wrong'), None)
        out.append(dict(FROM=f, TO=to, live=f in live, suggested_TO=suggest(f, exp) if v == 'wrong' else [], verdict=v, kind=resolve(f)[2], live_refs=live.get(f, [])[:3], evidence=ev[:6]))
    unres = sorted({f for f in live if resolve(f)[2] != 'defined'})
    unres_info = [dict(FROM=f, chain_end=resolve(f)[0], kind=resolve(f)[2], callers=sorted({r['owner'] for r in live[f]})[:4], nsites=len(live[f])) for f in unres]
    # chain report: used aliases whose resolution passes through >1 hop
    usedchains = [dict(FROM=f, TO=first[f], final=resolve(f)[0], hops=resolve(f)[1]) for f in live if resolve(f)[1] > 1 and resolve(f)[2] == 'defined']
    rep = dict(
        counts=dict(rsp_alternatename=sum(1 for p in pairs if p[2] == 'rsp'), drectve_pairs=sum(1 for p in pairs if p[2] != 'rsp'),
            unique_from=len(first), unique_pairs=len({(a, b) for a, b, _ in pairs}), files_missing=len(missing),
            conflicts=len(conflicts), chains_all=len(chains), live_aliases=len(live), effective_aliases=len([f for f in first if f in undef and f not in syms]), used_sites=sum(len(v) for v in used.values()),
            used_chains=len(usedchains), used_unresolved=len(unres), audited_pairs=len(out), **dict(cnt), **dict(stat)),
        wrong=[o for o in out if o['verdict'] == 'wrong'],
        unresolved_suggest={u['FROM']: suggest(u['FROM'], None) for u in unres_info},
        correct=[dict(FROM=o['FROM'], TO=o['TO'], live=o['live']) for o in out if o['verdict'] == 'correct'],
        unverifiable=[dict(FROM=o['FROM'], TO=o['TO'], live=o['live'], why=o['evidence'][0].get('why')) for o in out if o['verdict'] == 'unverifiable'],
        unresolved=unres_info, used_chains=usedchains,
        conflicts={k: v for k, v in list(conflicts.items())})
    # suggested fix for wrong: orig function X -> provider in map via idents
    json.dump(rep, open(HERE + '/report.json', 'w'), indent=1)
    print(json.dumps(rep['counts'], indent=0))
    return locals()

if __name__ == '__main__':
    main()
