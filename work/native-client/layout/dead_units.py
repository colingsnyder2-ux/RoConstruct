"""dead_units.py [SRCGATE_TAG]: classify layout units the srcgate link leaves out (srcgate-exclude.txt).
redundant = every external symbol it defines is also defined by a linked layout unit (or a recipe lib member);
twin = one linked unit has the identical object (tu_signature); unique = defines symbols nothing linked defines.
Writes dead-units.json."""
import json, os, re, sys
from collections import defaultdict
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE))
import coff_compare as cc
tag = sys.argv[1] if len(sys.argv) > 1 else 'n494'
L = ROOT / 'rebuild/2008-06/layout'; OBJ = ROOT / 'out/one-build/srcgate/compile-layout/obj'
ex = [l.strip() for l in open(ROOT / 'work/native-client/link/srcgate-exclude.txt') if l.strip() and not l.startswith('#')]
on = lambda rel: re.sub(r'[^\w.]', '_', rel) + '.obj'
units = sorted(p.relative_to(L).as_posix() for p in L.rglob('*') if p.suffix.lower() in ('.cpp', '.c'))
dead = [u for u in units if any(on(u).startswith(x) for x in ex)]
live = [u for u in units if u not in set(dead)]
mapsyms = set()
for l in open(ROOT / 'out/one-build/srcgate' / tag / 'srcgate.map', errors='ignore'):
    m = re.match(r'\s*000[1-4]:[0-9a-f]{8}\s+(\S+)\s+[0-9a-f]{8}', l)
    if m: mapsyms.add(m[1])
def ext(u):
    p = OBJ / on(u)
    if not p.exists(): return None, None
    o = cc.parse(p)
    return {s['name'] for s in o['symbols'] if s['storage'] == 2 and s['section'] > 0}, o
prov = defaultdict(list); sig = {}
for u in live:
    s, o = ext(u)
    for n in s or (): prov[n].append(u)
out = {}
for u in dead:
    s, o = ext(u)
    if s is None: out[u] = {'kind': 'no-object'}; continue
    miss = sorted(n for n in s if n not in prov and n not in mapsyms)
    cover = defaultdict(int)
    for n in s:
        for v in prov.get(n, ()): cover[v] += 1
    twin = None
    for v, k in sorted(cover.items(), key=lambda x: -x[1])[:3]:
        if k == len(s):
            sv = sig.get(v) or sig.setdefault(v, cc.tu_signature(cc.parse(OBJ / on(v))))
            if sv == cc.tu_signature(o): twin = v; break
    out[u] = {'kind': 'twin' if twin else ('redundant' if not miss else 'unique'), 'twin': twin, 'nsyms': len(s), 'missing': miss[:20], 'nmissing': len(miss),
              'best_cover': max(cover.items(), key=lambda x: x[1])[0] if cover else None}
(HERE / 'dead-units.json').write_text(json.dumps(out, indent=1))
from collections import Counter
print(Counter(v['kind'] for v in out.values()))
