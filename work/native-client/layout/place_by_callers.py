"""place_by_callers.py TAG OUT_OPS.json: for each client/app/unclassified unit, count the folders of the linked units that
reference (as undefined externals) the symbols it defines; propose a move to the folder with >= 60% of the references
(at least 2). Writes layout_auto.py move ops; changes nothing."""
import collections, json, re, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE))
import coff_compare as cc  # noqa: E402
L = ROOT / 'rebuild/2008-06/layout'
tag, outp = sys.argv[1], sys.argv[2]
rsp = (ROOT / 'out/one-build/srcgate' / tag / 'srcgate.rsp').read_text(errors='ignore')
objs = [x.strip('"') for x in re.findall(r'"[^"]+\.obj"|\S+\.obj', rsp)]
on = {re.sub(r'[^\w.]', '_', p.relative_to(L).as_posix()) + '.obj': p.relative_to(L).as_posix() for p in L.rglob('*') if p.suffix.lower() in ('.cpp', '.c')}
defs, refs = collections.defaultdict(set), collections.defaultdict(set)
for o in objs:
    n = Path(o).name
    try:
        for s in cc.parse(Path(o))['symbols']:
            if s['storage'] == 2:
                (defs if s['section'] > 0 else refs)[n].add(s['name'])
    except Exception:
        pass
users = collections.defaultdict(set)
for n, rs in refs.items():
    for s in rs:
        users[s].add(n)
ops = []
for n, ds in defs.items():
    rel = on.get(n)
    if not rel or not rel.startswith(tuple(__import__('os').environ.get('PBC_SRC', 'client/app/unclassified/').split(','))):
        continue
    c = collections.Counter()
    for s in ds:
        for u in users.get(s, ()):
            r = on.get(u)
            if r and u != n and '/unclassified/' not in r and '/templates/' not in r:
                c[str(Path(r).parent.as_posix())] += 1
    if not c:
        continue
    d, k = c.most_common(1)[0]
    if k >= int(__import__('os').environ.get('PBC_MIN', '2')) and k >= float(__import__('os').environ.get('PBC_SHARE', '0.6')) * sum(c.values()) and not (L / d / Path(rel).name).exists():
        ops.append({'op': 'move', 'from': rel, 'to': d + '/' + Path(rel).name})
Path(outp).write_text(json.dumps(ops, indent=1))
print(len(ops), 'moves;', collections.Counter(o['to'].rsplit('/', 1)[0] for o in ops).most_common(8))
