"""fold_family.py OUT.json: units of one name family (same leading words, e.g. ViewRbxGfx*, RenderBaseMesh*) in one folder that have no
file of their own in the 2007 PDB; each is paired with the largest of its family. Input for fold.py try."""
import collections, json, re, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold
known = {Path(o.replace('\\', '/')).stem.casefold() for o, _, _ in json.loads(fold.PDBMODS.read_text())} | {Path(x.replace('\\', '/')).stem.casefold() for x in json.loads((fold.HERE / 'pdb2007-sources.json').read_text())}
STOP = {'Std', 'Boost', 'Factory', 'Class', 'Enum', 'Name', 'Value', 'Static', 'Init', 'Get', 'Data', 'Rbx', 'Native', 'Unidentified', 'Linker', 'CRoblox', 'Roblox'}
words = lambda s: re.findall(r'[A-Z]+(?=[A-Z][a-z])|[A-Z]?[a-z0-9]+|[A-Z]+', re.sub(r'^C(?=[A-Z][a-z])', '', s))
D = collections.defaultdict(list)
for u in fold.units():
    st = Path(u).stem
    if st.casefold() in known or '/g3d/' in u or 'raknet' in u or '__' in st: continue
    w = words(st)
    if len(w) >= 2: D[u.rsplit('/', 1)[0], w[0] + w[1]].append(u)
    if len(w) >= 3: D[u.rsplit('/', 1)[0], w[0] + w[1] + w[2]].append(u)
import glob
bad = {(f, v[0]) for g in sys.argv[2:] for q in glob.glob(g) for f, v in json.load(open(q)).items()}
rows, used = [], set(); size = lambda u: (fold.L / u).stat().st_size
for (d, k), us in sorted(D.items(), key=lambda x: (-len(words(x[0][1])), -len(x[1]))):
    us = [u for u in us if u not in used]
    if len(us) < 2 or any(k.startswith(s) and len(k) < len(s) + 5 for s in STOP): continue
    left = list(us)
    for h in sorted(us, key=size, reverse=True):      # members the largest one cannot take are offered to the next
        if h not in left: continue
        m = [u for u in left if u != h and (u, h) not in bad and (h, u) not in bad]
        if m: rows += [{'from': u, 'class': '', 'n': 0, 'homes': [[h, 'family ' + k]]} for u in m]; left = [u for u in left if u not in m and u != h]
    used |= set(us) - set(left)
Path(sys.argv[1]).write_text(json.dumps(rows)); print(len(rows), '; '.join('%s > %s' % (Path(r['from']).stem, Path(r['homes'][0][0]).stem) for r in rows))
