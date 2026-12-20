"""misplaced.py TAG OUT_OPS.json: flag client units whose out-of-line functions belong to a class whose other units all sit in
one different folder (>= 3 units there, none in this unit's folder). Uses srcgate.map providers. Writes layout_auto move ops."""
import collections, json, re, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE))
from autoname_map import parse, NS  # noqa: E402
L = ROOT / 'rebuild/2008-06/layout'
tag, outp = sys.argv[1], sys.argv[2]
on = {re.sub(r'[^\w.]', '_', p.relative_to(L).as_posix()) + '.obj': p.relative_to(L).as_posix() for p in L.rglob('*') if p.suffix.lower() in ('.cpp', '.c')}
cls = collections.defaultdict(collections.Counter)   # unit -> class counts (out-of-line only)
for l in open(ROOT / 'out/one-build/srcgate' / tag / 'srcgate.map', errors='ignore'):
    m = re.match(r'\s*0001:[0-9a-f]{8}\s+(\S+)\s+[0-9a-f]{8}\s+f\s+(\S+\.obj)\s*$', l)
    if m and m[2] in on:
        r = parse(m[1])
        if r and r[0] and r[0][-1] not in NS and r[0][0] not in ('std', 'boost', 'ATL', 'stdext'):
            cls[on[m[2]]]['::'.join(r[0])] += 1
home = collections.defaultdict(collections.Counter)   # class -> folder -> units
for u, c in cls.items():
    if u.startswith('client/'):
        for k in c:
            home[k][str(Path(u).parent.as_posix())] += 1
ops = []
for u, c in cls.items():
    if not u.startswith('client/') or '/unclassified/' in u:
        continue
    k, n = c.most_common(1)[0]
    if n * 2 < sum(c.values()):
        continue
    here = str(Path(u).parent.as_posix())
    other = {d: v for d, v in home[k].items() if d != here}
    if not other or home[k][here] > 1:
        continue
    d, v = max(other.items(), key=lambda x: x[1])
    if v >= 3 and len(other) == 1 and not (L / d / Path(u).name).exists():
        ops.append({'op': 'move', 'from': u, 'to': d + '/' + Path(u).name, 'class': k})
Path(outp).write_text(json.dumps(ops, indent=1))
print(len(ops), 'misplaced'); [print(' ', o['from'], '->', o['to'].rsplit('/', 1)[0], '|', o['class']) for o in ops[:40]]
