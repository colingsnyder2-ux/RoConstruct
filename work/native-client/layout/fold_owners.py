"""fold_owners.py OUT_PREFIX [FAIL_GLOB...]: pair every unit that is not a 2007 PDB file with each unit owning functions of the same
fully qualified class (not just the first), best first: shares a non-common header, then most functions. Pairs already in a fail.json
are skipped. Writes OUT_PREFIX1.json, 2, 3 (one home per unit each), input for fold.py try."""
import collections, glob, json, re, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold
known = {Path(o.replace('\\', '/')).stem.casefold() for o, _, _ in json.loads(fold.PDBMODS.read_text())} | {Path(x.replace('\\', '/')).stem.casefold() for x in json.loads((fold.HERE / 'pdb2007-sources.json').read_text())}
bad = {(f, v[0]) for g in sys.argv[2:] for q in glob.glob(g) for f, v in json.loads(Path(q).read_text()).items()}
own = collections.defaultdict(collections.Counter); cls = {}; inc = {}; freq = collections.Counter()
for u in fold.units():
    s = [fold.simple(n) for n, v in fold.ofuncs(u)[0].items() if v[1] <= 1 and v[2].startswith('.text')]; c = collections.Counter(x.rsplit('::', 1)[0] for x in s if x and '::' in x); cls[u] = c
    for k, n in c.items(): own[k][u] = n
    inc[u] = {fold.key(l) for l in (fold.L / u).read_text(encoding='latin-1').split('\n') if fold.INC.match(l)}; freq.update(inc[u])
NS = {'RBX', 'G3D', 'Ogre', 'boost', 'std', 'RBX::Reflection', 'RBX::HUMAN', 'RBX::Network', 'RBX::ViewNew', 'RBX::RenderBase', 'RBX::Lua', 'RBX::Math', 'RakNet'}
rows = [[], [], []]; size = lambda u: (fold.L / u).stat().st_size
for u, c in cls.items():
    if not c or Path(u).stem.casefold() in known or 'raknet' in u: continue
    k, n = c.most_common(1)[0]
    if n * 2 < sum(c.values()) or k in NS: continue      # free functions of a namespace say nothing about the file
    hs = [h for h in own[k] if h != u and (u, h) not in bad and (Path(h).stem.casefold() in known or (own[k][h], size(h)) > (n, size(u))) and own[k][h] * 3 >= sum(cls[h].values())]
    hs.sort(key=lambda h: (-any(freq[i] < 25 for i in inc[u] & inc[h]), -own[k][h]))
    for i, h in enumerate(hs[:3]): rows[i].append({'from': u, 'class': k, 'n': n, 'homes': [[h, 'owns ' + k]]})
for i, r in enumerate(rows): Path(sys.argv[1] + '%d.json' % (i + 1)).write_text(json.dumps(r))
print([len(r) for r in rows]); print('; '.join('%s > %s' % (Path(x['from']).stem, '/'.join(Path(x['homes'][0][0]).parts[-2:])[:-4]) for x in rows[0]))
