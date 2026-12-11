"""alias_unprovencmp.py [gate=l6]: for alias-proof 'unproven' rows find original X (hex in FROM / registry evidence symbol / caller-site target) and masked-compare orig X vs our TO.
Writes rounds/alias-unprovencmp-GATE.tsv (class,from,to,X,how_X,lens,note)."""
import sys, re, json, bisect, collections
from pathlib import Path
H = Path(__file__).resolve().parent
gate = sys.argv[1] if len(sys.argv) > 1 else 'l6'
src = (H / 'alias_proof.py').read_text()
src = src.replace("rows = []\n", "rows = []; X3 = {}\n", 1)
src = src.replace("        if res == 'ok': pr += 1\n", "        for oa, oi in cands:\n            m = [i for i in oi if i.address - oa == off - 1]; tt = tgt(m[0]) if m else None\n            if tt in codeset: X3.setdefault(f, tt)\n        if res == 'ok': pr += 1\n", 1)
src = src.split("order = {")[0]
sys.argv = ['alias_proof.py', gate]
g = {'__file__': str(H / 'alias_proof.py'), '__name__': 'ap'}
exec(compile(src, 'alias_proof_patched', 'exec'), g)
X3, ob, obase, gb, gbase, cs, sym, fs, codes, byaddr, by, R = (g[k] for k in 'X3 ob obase gb gbase cs sym fs codes byaddr by R'.split())
reg = json.load(open(R / 'work/2008-06/identity-registry.json')); bysym = collections.defaultdict(set)
for a, v in reg.items():
    for e in (v if isinstance(v, list) else [v]):
        if not isinstance(e, dict) or e.get('kind') != 'code': continue
        for x in e.get('evidence', ()):
            if isinstance(x, dict) and x.get('symbol'): bysym[x['symbol']].add(int(a, 16))
codeset = set(codes)
def body(im, base, lo, hi):
    out = bytearray()
    for i in cs.disasm(bytes(im[lo - base:hi - base]), lo):
        b = bytearray(i.bytes)
        if i.mnemonic == 'int3': break
        if b[0] in (0xe8, 0xe9) and i.size == 5: b[1:5] = b'\0\0\0\0'
        else:
            for k in range(len(b) - 3):
                if 0x400000 <= int.from_bytes(b[k:k+4], 'little') < 0xA00000: b[k:k+4] = b'\0\0\0\0'
        out += b
    return bytes(out)
def end_orig(a):
    j = bisect.bisect_right(codes, a); return min(codes[j] if j < len(codes) else a + 0x400, a + 0x1500)
def end_our(a):
    j = bisect.bisect_right(fs, a); return min(fs[j] if j < len(fs) else a + 0x400, a + 0x1500)
def eq(a, b):
    n = min(len(a), len(b)); return n > 0 and a[:n] == b[:n] and abs(len(a) - len(b)) <= 16
out = []
for v, f, t, ta, nc, note in g['rows']:
    if v != 'unproven': continue
    ta = int(ta, 16); how = ''; X = None
    m = re.search(r'(?:func_|sub_|fn_|dz3t_)([0-9a-f]{6,8})', f)
    if m and int(m[1], 16) in codeset: X, how = int(m[1], 16), 'hex'
    elif bysym.get(f): X, how = min(bysym[f]), 'registry' + ('*' if len(bysym[f]) > 1 else '')
    elif f in X3: X, how = X3[f], 'caller'
    if ta not in set(fs) and ta not in fs: out.append(('NOTO', f, t, '', how, '', '')); continue
    if X is None: out.append(('NOX', f, t, '', '', '', '')); continue
    bo = body(ob, obase, ta, end_our(ta)); bx = body(gb, gbase, X, end_orig(X))
    c = 'PROVEN' if eq(bo, bx) else 'MISMATCH'; nt = ''
    Ys = by.get(t, ())
    if Ys and X not in Ys:
        if c == 'PROVEN': nt = 'RELABEL Y=' + ','.join('%08x' % y for y in sorted(Ys))
        else: nt = 'Y=' + ','.join('%08x' % y for y in sorted(Ys))
    out.append((c, f, t, '%08x' % X, how, 'ours=%d X=%d' % (len(bo), len(bx)), nt))
out.sort()
with open(H / f'rounds/alias-unprovencmp-{gate}.tsv', 'w', encoding='utf-8') as o:
    o.write('class\tfrom\tto\tX\thow_X\tlens\tnote\n')
    for r in out: o.write('\t'.join(r) + '\n')
print(len(out), collections.Counter(r[0] for r in out), collections.Counter(r[4] for r in out), sum('RELABEL' in r[6] for r in out))
for r in [r for r in out if r[0] == 'MISMATCH'][:40]: print(r[1][:45], '->', r[2][:45], r[3], r[4], r[5])
