"""bodyfind.py [GATE] [MAXSIM] : relabel finder. For every differing bodydiff row (sim <= MAXSIM, default 0.6), look the
ORIGINAL body up among ALL our linked functions (same normalization as bodydiff_check). An exact hit under another name =
the registry label is wrong (12-07: 00625d80 '_math_ceil' is our math_floor; 00625d50 placeholder is math_ceil).
Output rounds/bodyfind.tsv: orig addr, registry name, our exact-match names. Owner approves relabels (relabel-proposal.tsv)."""
import sys, bisect, collections
from pathlib import Path
H = Path(__file__).resolve().parent; R = H.parents[2]
a = sys.argv[1:]; gate = a[0] if a else open(H / 'canonical.gate').read().split()[1]; mx = float(a[1]) if len(a) > 1 else 0.6
exe, mp = str(R / 'out/one-build/run' / (gate + '.exe')), str(R / 'out/one-build/run' / (gate + '.map'))
import subprocess
rows = [l.split('\t') for l in subprocess.run([sys.executable, str(H / 'bodydiff_check.py'), exe, mp], capture_output=True, text=True).stdout.splitlines()]
rows = [(float(f[0]), f[1], int(f[2], 16)) for f in rows if len(f) >= 4 and f[0][:1].isdigit() and float(f[0]) <= mx]
sys.argv = [sys.argv[0], exe, mp, '^$']
g = {'__file__': str(H / 'bodydiff_check.py')}; exec(open(H / 'bodydiff_check.py').read().split('rows = []')[0], g)
norm, gb, gbase, codes, ob, obase, st, names = (g[k] for k in 'norm gb gbase codes ob obase st names'.split())
ours = collections.defaultdict(list)
for x, ns in names.items():
    try: ours[tuple(norm(ob, obase, x, st[bisect.bisect_right(st, x)]))].extend(ns)
    except Exception: pass
out = []
for sim, n, o in rows:
    b = norm(gb, gbase, o, codes[bisect.bisect_right(codes, o)])
    hit = [h for h in ours.get(tuple(b), []) if h != n]
    if hit and len(b) > 2: out.append('%08x\t%s\t%s\t%s\n' % (o, sim, n[:90], ' '.join(h[:90] for h in hit[:4])))
open(H / 'rounds/bodyfind.tsv', 'w').write(''.join(out))
print(len(rows), 'rows <=', mx, ';', len(out), 'have an exact body under another name -> rounds/bodyfind.tsv')
