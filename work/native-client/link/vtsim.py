"""vtsim.py [GATE] : stand-in finder through vtables. For every vtpair.py row (original slot target vs our slot target, names
differ), compare normalized bodies (bodydiff norm). Low similarity on a short original = our slot runs a different
function (a /alternatename stand-in to a base default, a wrong analog): 12-06 ScriptMouseCommand onMouseHover -> MouseCommand
default (original 00643090: mouse->update). Output rounds/vtsim.tsv sorted by similarity: sim, orig addr, orig size,
registry name, vtable, slot, our name. Run vtpair.py on the same exe first."""
import sys, os, bisect, difflib
from pathlib import Path
H = Path(__file__).resolve().parent; R = H.parents[2]
gate = sys.argv[1] if len(sys.argv) > 1 else open(H / 'canonical.gate').read().split()[1]
exe, mp = str(R / 'out/one-build/run' / (gate + '.exe')), str(R / 'out/one-build/run' / (gate + '.map'))
os.environ.pop('VTPAIR', None); sys.argv = [sys.argv[0], exe, mp, '^$']
g = {'__file__': str(H / 'bodydiff_check.py')}; exec(open(H / 'bodydiff_check.py').read().split('rows = []')[0], g)
codes, gb, gbase, ob, obase, names, st, norm = (g[k] for k in 'codes gb gbase ob obase names st norm'.split())
by = {}
for a, ns in names.items():
    for n in ns: by.setdefault(n, a)
def body(im, base, a, ends):
    j = bisect.bisect_right(ends, a); e = min(ends[j] if j < len(ends) else a + 0x400, a + 0x1500)
    return norm(im, base, a, e), e - a
out, seen = [], set()
for l in open(H / 'rounds/vtpair.tsv'):
    oa, gn, vt, k, on = l.rstrip('\n').split('\t')
    if oa in seen or on not in by: continue
    seen.add(oa)
    try:
        b, sz = body(gb, gbase, int(oa, 16), codes); a, _ = body(ob, obase, by[on], st)
    except Exception: continue
    out.append((round(difflib.SequenceMatcher(None, a, b).ratio(), 2), oa, sz, gn[:60], vt[:50], k, on[:90]))
out.sort()
with open(H / 'rounds/vtsim.tsv', 'w') as f:
    for r in out: f.write('\t'.join(map(str, r)) + '\n')
print(len(out), 'slot pairs;', sum(r[0] < 0.5 for r in out), 'below 0.5 -> rounds/vtsim.tsv')
