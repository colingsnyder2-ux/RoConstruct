"""exactof.py GATE ADDR=SYMBOL... : is the body our GATE exe links for SYMBOL exactly the original at ADDR (bodydiff
normalization: jump tables, in-function labels and call targets kept; only out-of-function addresses masked)?
Prints EXACT, or the normalized diff. Use this, not rc.py --fast, as the final check: rc.py masks relocations, so a
switch-table order difference passed rc.py as exact (12-07 Surfaces 005eca30)."""
import sys, bisect, difflib
from pathlib import Path
H = Path(__file__).resolve().parent; R = H.parents[2]
gate, pairs = sys.argv[1], [a.split('=', 1) for a in sys.argv[2:]]
sys.argv = [sys.argv[0], str(R / 'out/one-build/run' / (gate + '.exe')), str(R / 'out/one-build/run' / (gate + '.map')), '^$']
g = {'__file__': str(H / 'bodydiff_check.py')}; exec(open(H / 'bodydiff_check.py').read().split('rows = []')[0], g)
norm, gb, gbase, codes, ob, obase, st, names = (g[k] for k in 'norm gb gbase codes ob obase st names'.split())
by = {n: a for a, ns in names.items() for n in ns}
end = lambda arr, a: arr[bisect.bisect_right(arr, a)]
for a, s in pairs:
    o, x = int(a, 16), by.get(s)
    if x is None: print(a, 'NOT LINKED', s[:80]); continue
    p, q = norm(gb, gbase, o, end(codes, o)), norm(ob, obase, x, end(st, x))
    if p == q: print(a, 'EXACT', hex(x)); continue
    print(a, 'DIFF', hex(x), len(p), len(q))
    for l in list(difflib.unified_diff(p, q, lineterm='', n=0))[2:22]: print('  ' + l)
