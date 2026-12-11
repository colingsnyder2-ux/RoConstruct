"""Enumerate remaining direct-call differences under the accepted masked-equality rule.

A site qualifies when its caller body is masked-identical and the original target's
mapped candidate body is also masked-identical. This is the rule behind the accepted
nine MFC handler retargets. The original target row must exist in the frozen report.
"""
import json
from pathlib import Path

H = Path(__file__).resolve().parent
S = H / 'auto' / 'sweep-ir2-20261128'
groups = json.loads((S / 'direct-groups.json').read_text())['groups']
rows = {r['orig']: r for r in json.loads((S / 'report.json').read_text())['rows']}
qual = []
for g in groups:
    target = rows.get(g['original_target'])
    if not target or not target.get('masked_equal') or not all(s['caller_masked_equal'] for s in g['sites']):
        continue
    qual.append((g, target))

print('qualifying groups', len(qual), 'sites', sum(len(g['sites']) for g, _ in qual))
for g, t in sorted(qual, key=lambda x: -len(x[0]['sites']))[:80]:
    print('%s %s -> %s actual=%s sites=%d target_size=%d masked_bytes=%s caller_all=%s' %
          (g['original_target'], t.get('owner'), g['expected'], g['actual'], len(g['sites']),
           g['target_size'], t.get('masked_bytes'), all(s['caller_masked_equal'] for s in g['sites'])))
    for s in g['sites']:
        print('   ', s)
