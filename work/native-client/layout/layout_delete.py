"""layout_delete.py REL [REL ...] [--dry]: delete layout units (paths relative to rebuild/2008-06/layout) and their
evidence.json key, srcgate-order.txt line, exact srcgate-exclude.txt line and srcgate-pch.txt name."""
import json, re, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
L = ROOT / 'rebuild/2008-06/layout'; LK = ROOT / 'work/native-client/link'
dry = '--dry' in sys.argv
rels = [a for a in sys.argv[1:] if a != '--dry']
ev = json.loads((L / 'evidence.json').read_text(encoding='utf-8'))
lists = {n: (LK / n).read_text().splitlines() for n in ('srcgate-order.txt', 'srcgate-exclude.txt', 'srcgate-pch.txt')}
n = 0
for r in rels:
    p = L / r
    if not p.exists():
        print('missing', r); continue
    o = re.sub(r'[^\w.]', '_', r) + '.obj'
    ev.pop('rebuild/2008-06/layout/' + r, None)
    lists['srcgate-order.txt'] = [x for x in lists['srcgate-order.txt'] if x != o]
    lists['srcgate-exclude.txt'] = [x for x in lists['srcgate-exclude.txt'] if x not in (o, o[:-3])]
    lists['srcgate-pch.txt'] = [x for x in lists['srcgate-pch.txt'] if x != p.name]
    n += 1
    if not dry:
        p.unlink()
if not dry:
    (L / 'evidence.json').write_text(json.dumps(ev, indent=1), encoding='utf-8', newline='\r\n')
    for k, ls in lists.items():
        (LK / k).write_text('\n'.join(ls) + '\n')
print(n, 'deleted' + (' (dry)' if dry else ''))
