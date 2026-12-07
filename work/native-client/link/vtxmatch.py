"""vtxmatch.py EXE MAP VTABLE_SUBSTR : for one vtable, cross-match every original slot body against every slot body of our
vtable (normalized asm similarity). Shows when our virtual order differs from the original (slot i of the original best
matches our slot j != i) -> fix the declaration order in the class header."""
import sys, re, json, bisect, struct, difflib, os
from pathlib import Path
os.environ.pop('VTPAIR', None)
sys.argv = sys.argv[:3] + ['^$']  # bodydiff module setup only (regex matches nothing)
H = Path(__file__).resolve().parent
sub = os.environ['VT']
g = {'__file__': str(H / 'bodydiff_check.py')}; exec(open(H / 'bodydiff_check.py').read().split('rows = []')[0], g)
reg, codes, gb, gbase, ob, obase, names, st, norm = (g[k] for k in 'reg codes gb gbase ob obase names st norm'.split())
vt = {m[1]: int(m[2], 16) for l in open(sys.argv[2], errors='ignore') for m in [re.match(r'\s*000[2-4]:[0-9a-f]{8}\s+(\?\?_7\S+)\s+([0-9a-f]{8})', l)] if m and sub in m[1]}
fstart = st
def body(im, base, a, ends):
    j = bisect.bisect_right(ends, a); e = min(ends[j] if j < len(ends) else a + 0x400, a + 0x1500)
    return norm(im, base, a, e)
for n, ova in vt.items():
    oa = next((int(k, 16) for k, v in reg.items() if v.get('name') == n), None)
    if oa is None: continue
    O, U = [], []
    for k in range(64):
        t = struct.unpack_from('<I', gb, oa - gbase + 4 * k)[0]; u = struct.unpack_from('<I', ob, ova - obase + 4 * k)[0]
        if not (0x401000 <= t < 0x7f0000) or u not in set(fstart): break
        O.append(t); U.append(u)
    print(n[:60], len(O), 'slots')
    ob_ = [body(gb, gbase, t, codes) for t in O]; ub = [body(ob, obase, u, fstart) for u in U]
    for i, b in enumerate(ob_):
        sims = [difflib.SequenceMatcher(None, b, a).ratio() for a in ub]; j = max(range(len(ub)), key=sims.__getitem__)
        if j != i or sims[i] < 0.95:
            print(' slot %2d %08x %-40s self=%.2f best=slot %2d %.2f %s' % (i, O[i], reg.get('%08x' % O[i], {}).get('name', '')[:40], sims[i], j, sims[j], names[U[j]][0][:50]))
