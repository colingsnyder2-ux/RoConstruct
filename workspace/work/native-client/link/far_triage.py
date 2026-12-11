"""Stage 5 far-row triage (static). Reads nearmiss.tsv 'far' rows, re-scans census objects (same matching as nearmiss.py),
classifies each: wrong-identity | analog-toy | boundary | ICF-fold | size-mismatch-inline | genuinely-different | no-object.
wrong-identity = our body (masked, rel32 branches masked) equals exactly ONE OTHER exe function -> identity2-registry-delta.json
{correct_addr: {name, from_addr, ...}}. Does not edit identity-registry.json.
usage: python far_triage.py [RUN_DIR ...]   out: far-triage.tsv, identity2-registry-delta.json"""
import sys, os, json, re, collections, hashlib
from multiprocessing import Pool
H = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(H, '..', '..', '..'))
sys.path.insert(0, ROOT); sys.path.insert(0, H)
from roc import match
import nearmiss as nm
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
cs = Cs(CS_ARCH_X86, CS_MODE_32)


def key(code, relocs):
    """masked-byte key: own relocs + rel32 call/jmp operands zeroed"""
    m = set(relocs)
    for i in cs.disasm(code, 0):
        b = i.bytes
        if len(b) == 5 and b[0] in (0xE8, 0xE9): m.add(i.address + 1)
        elif len(b) == 6 and b[0] == 0x0F and 0x80 <= b[1] <= 0x8F: m.add(i.address + 2)
    return hashlib.md5(match.masked(code, [r for r in m if r + 4 <= len(code)])).digest() + len(code).to_bytes(4, 'little')


def main():
    runs = [os.path.join(ROOT, r) for r in (sys.argv[1:] or [nm.RUN])]
    far = [l.split('\t') for l in open(os.path.join(H, 'nearmiss.tsv'))][1:]
    far = {r[0]: r for r in far if r[5].strip() == 'far'}
    reg = json.load(open(os.path.join(ROOT, 'work/2008-06/identity-registry.json')))
    rows = [json.loads(l) for l in open(os.path.join(ROOT, 'work/2008-06/functions.jsonl'))]
    funcs = {f['addr']: f for f in rows if f.get('kind', 'code') == 'code'}
    order = sorted(funcs)
    base, image = match._image('2008-06')
    def body(a):
        f = funcs[a]; o = int(a, 16) - base
        return bytes(image[o:o + f['size']]), list(f['relocs'])
    idx = collections.defaultdict(list)
    for a in order:
        c, r = body(a)
        idx[key(c, r)].append(a)
    byname = collections.defaultdict(list)
    for a, v in reg.items():
        if a in funcs and not re.match(r'(func|fn)_', v.get('name', '')): byname[v['name']].append(a)
    items = []
    for run in runs:
        for u in sorted(os.listdir(run)):
            r = os.path.join(run, u, 'receipt.json')
            if u.startswith('unit-') and os.path.isfile(r):
                j = json.load(open(r))
                if j.get('object') and os.path.isfile(j['object']): items.append((j['source'], j['object']))
    cand = collections.defaultdict(list)  # far addr -> [(src, sym, body, relocs)]
    with Pool(4) as p:
        for src, bodies in p.imap_unordered(nm.scan, items, chunksize=16):
            for n, b, r in bodies:
                hit = set(byname.get(n, [])) | {a.lower() for a in nm.ADDR.findall(n)} | {'00' + a.lower() for a in nm.ADDR6.findall(n)}
                if not hit and len(bodies) == 1: hit = {a.lower() for a in nm.ADDR.findall(os.path.basename(src))}
                for a in hit:
                    if a in far: cand[a].append((src, n, b, r))
    out, cnt, delta = [], collections.Counter(), {}
    for a in sorted(far):
        t, tr = body(a)
        cl = cand.get(a, [])
        if not cl:
            out.append((a, '', 'no-object', '', '')); cnt['no-object'] += 1; continue
        # best candidate by fuzzy (same as nearmiss), skip huge
        best = None
        for c in cl:
            if len(c[2]) > 30000 or len(t) > 30000: continue
            s = match.comparison_metrics(t, tr, c[2], c[3])['fuzzy_percent']
            if best is None or s > best[0]: best = (s, c)
        c = best[1] if best else cl[0]
        src, sym, cb, cr = c
        cls, note = None, ''
        # 1 wrong identity: any candidate body exact elsewhere
        for s2, n2, b2, r2 in cl:
            others = [x for x in idx.get(key(b2, r2), []) if x != a]
            if others:
                if len(b2) >= 16 and len(others) == 1:
                    cls = 'wrong-identity'; note = '%s=%s' % (others[0], n2)
                    if n2 != reg.get(others[0], {}).get('name') and not re.match(r'@?(fn|func)_', n2): delta[others[0]] = {'name': n2, 'from_addr': a, 'registry_name_at_from': reg.get(a, {}).get('name'),
                                        'old_name_at_correct': reg.get(others[0], {}).get('name'), 'size': len(b2), 'source': os.path.basename(s2)}
                else:
                    cls = 'wrong-identity-ambiguous'; note = ','.join(others[:4])
                break
        text = ''
        try: text = open(src, errors='replace').read(20000)
        except OSError: pass
        if not cls and (re.search(r'STOPGAP|\btoy\b|AutoRecover', text + os.path.basename(src), re.I)):
            cls = 'analog-toy'
        if not cls:
            ci = nm.__dict__.get('x')  # placeholder, no-op
            tm, cm = key(t, tr), None
            mask = set(tr)
            mt = match.masked(t, mask)
            mc = match.masked(cb, set(cr) | mask)
            L, M = len(t), len(cb)
            nxt = order[order.index(a) + 1] if order.index(a) + 1 < len(order) else None
            ext = (t + body(nxt)[0]) if nxt else t
            if M != L and (match.masked(t, set(tr) | set(cr))[:M] == mc[:M] and M < L or
                           match.masked(t, set(tr) | set(cr))[-M:] == mc[-M:] and M < L):
                cls, note = 'boundary', 'ours is prefix/suffix of target'
            elif M > L and mc[:L] == match.masked(t, set(tr) | set(cr))[:L]:
                cls, note = 'boundary', 'target is prefix of ours'
            elif M > L and len(ext) >= M and key(ext[:M], list(tr)) == key(cb, cr):
                cls, note = 'boundary', 'ours spans target+next'
        if not cls:
            twins = [x for x in idx.get(key(t, tr), []) if x != a]
            names = {x[1] for x in cl}
            if twins or len(names) > 1:
                cls, note = 'ICF-fold', 'twins=%s names=%d' % (','.join(twins[:3]), len(names))
        if not cls:
            r = max(len(cb), len(t)) / max(1, min(len(cb), len(t)))
            if r >= 1.4: cls, note = 'size-mismatch-inline', 'ours=%d target=%d' % (len(cb), len(t))
        if not cls:
            try: note = match.diagnose(t, tr, cb, cr)['mismatch_class']
            except Exception: note = ''
            cls = 'genuinely-different'
        out.append((a, os.path.basename(src), cls, '%.1f' % best[0] if best else '', note)); cnt[cls] += 1
    with open(os.path.join(H, 'far-triage.tsv'), 'w') as f:
        f.write('addr\tsource\tclass\tscore\tnote\n')
        for r in out: f.write('\t'.join(r) + '\n')
    json.dump(delta, open(os.path.join(H, 'identity2-registry-delta.json'), 'w'), indent=1, sort_keys=True)
    print(len(far), 'far;', dict(cnt), '; delta', len(delta))


if __name__ == '__main__':
    main()
