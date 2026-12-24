"""redundant.py OUT.json: client units that add nothing to the link: every function or datum they define is also defined, with identical
content, by a unit that stays. Greedy, so a kept provider is never dropped later. Writes "delete" ops for layout_auto.py.
Also prints units kept only because of a few symbols nobody references."""
import collections, json, struct, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold
D, ref = {}, collections.defaultdict(set)
for u in fold.units():
    c = fold.Coff(fold.OBJ / fold.on(u)); f = c.funcs(); und = {n for n, v, s, k in c.syms.values() if k == 2 and s == 0}
    dr = any(s[0] == '.drectve' and b'alternatename' in c.b[s[2]:s[2] + s[1]] for s in c.secs); init = any(s[0].startswith('.CRT$XC') for s in c.secs)
    D[u] = (f, und, dr, init)
    for n in und: ref[n].add(u)
prov = collections.defaultdict(lambda: collections.defaultdict(set))
for u, (f, *_ ) in D.items():
    for n, (h, sel, sec) in f.items(): prov[n][h].add(u)
gone, near = [], []
size = lambda u: (fold.L / u).stat().st_size
for u in sorted(D, key=size):
    f, und, dr, init = D[u]
    if dr or init or not f: continue
    lone = [n for n, (h, sel, sec) in f.items() if sel <= 1 or not (prov[n][h] - {u})]
    if not lone:
        gone.append(u)
        for n, (h, *_ ) in f.items(): prov[n][h].discard(u)
    else:
        need = [n for n in lone if any(x != u for x in ref[n])]
        near.append((len(need), len(lone), u, need[:2] or lone[:2]))
Path(sys.argv[1]).write_text(json.dumps([{'op': 'delete', 'path': u} for u in gone], indent=1))
print(len(gone), 'redundant:', ' '.join(Path(u).stem for u in gone))
z = [x for x in near if x[0] == 0 and x[1] <= 6]; print(len(z), 'define only extra symbols nobody references, e.g.', [(Path(x[2]).stem, x[1], x[3][:1]) for x in z[:12]])
