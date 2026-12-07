"""shadow.py [GATE] : native exacts shadowed by another obj. For every rebuild/2008-06/native-classes/*.rows line ADDR=SYMBOL
(not NEAR), compare the original body at ADDR with the body our map links for SYMBOL. Linked but not exact = another obj wins
the symbol (stale layout obj, COMDAT order): swap/insert the native obj (12-07: 3 found by hand -> gate 172).
Output rounds/shadow.tsv: addr, symbol, winning obj, native file. Also counts exact / unlinked (unlinked: see rootcall.py)."""
import sys, os, bisect
from pathlib import Path
H = Path(__file__).resolve().parent; R = H.parents[2]
gate = sys.argv[1] if len(sys.argv) > 1 else open(H / 'canonical.gate').read().split()[1]
exe, mp = str(R / 'out/one-build/run' / (gate + '.exe')), str(R / 'out/one-build/run' / (gate + '.map'))
sys.argv = [sys.argv[0], exe, mp, '^$']
g = {'__file__': str(H / 'bodydiff_check.py')}; exec(open(H / 'bodydiff_check.py').read().split('rows = []')[0], g)
norm, gb, gbase, codes, ob, obase, st, names, objof = (g[k] for k in 'norm gb gbase codes ob obase st names objof'.split())
by = {n: a for a, ns in names.items() for n in ns}
end = lambda arr, a: arr[bisect.bisect_right(arr, a)]
n = {'exact': 0, 'unlinked': 0, 'shadowed': 0}; out = []
for f in sorted((R / 'rebuild/2008-06/native-classes').glob('*.rows')):
    for l in open(f, errors='ignore'):
        p = l.split()
        if not p or '=' not in p[0] or (len(p) > 1 and p[1] == 'NEAR'): continue
        a, s = p[0].split('=', 1); x = by.get(s)
        if x is None: n['unlinked'] += 1; continue
        try: o = int(a, 16); eq = norm(gb, gbase, o, end(codes, o)) == norm(ob, obase, x, end(st, x))
        except Exception: continue
        if eq: n['exact'] += 1; continue
        n['shadowed'] += 1; out.append('%s\t%s\t%s\t%s\n' % (a, s[:100], objof.get(x, '?'), f.stem))
open(os.environ.get('SHADOW_OUT') or H / 'rounds/shadow.tsv', 'w').write(''.join(out)); print(n, '-> rounds/shadow.tsv')
