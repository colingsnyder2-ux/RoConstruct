"""Enumerate direct-call groups matching the accepted nine-handler rule.

Accepted rule, inferred from the already runtime-verified patch:
  original target body masked-identical to candidate
  actual target body masked-identical to candidate (when actual is nonzero)
  expected target body masked-identical to candidate
  every call-site caller body masked-identical

Zero-call groups are reported separately: no actual body exists to compare, but
the original and expected bodies are masked-identical and the caller is masked.
"""
import json
from pathlib import Path

H = Path(__file__).resolve().parent
S = H / 'auto' / 'sweep-ir2-20261128'
groups = json.loads((S / 'direct-groups.json').read_text())['groups']
rows = {r['orig']: r for r in json.loads((S / 'report.json').read_text())['rows']}
linked = {r['linked']: r for r in rows.values() if r.get('linked')}

accept = []
zero = []
for g in groups:
    o = rows.get(g['original_target'])
    e = linked.get(g['expected'])
    if not (o and e and o.get('masked_equal') and e.get('masked_equal')):
        continue
    if not all(s['caller_masked_equal'] for s in g['sites']):
        continue
    if g['actual'] == '00000000':
        zero.append(g)
        continue
    a = linked.get(g['actual'])
    if a and a.get('masked_equal'):
        accept.append(g)

print('accepted-rule nonzero groups', len(accept), 'sites', sum(len(g['sites']) for g in accept))
for g in sorted(accept, key=lambda x: -len(x['sites'])):
    o = rows[g['original_target']]
    e = linked[g['expected']]
    a = linked[g['actual']]
    print(' %s -> %s actual=%s sites=%d size=%d masked_bytes orig=%s actual=%s expected=%d' %
          (g['original_target'], g['expected'], g['actual'], len(g['sites']),
           g['target_size'], o.get('masked_bytes'), a.get('masked_bytes'), e.get('masked_bytes')))
    print('   owners:', o.get('owner'), '|', a.get('owner'), '|', e.get('owner'))
    print('   sites:', ', '.join('%s@%s' % (s['linked_site'], s['original_offset']) for s in g['sites']))

print('\nzero groups', len(zero), 'sites', sum(len(g['sites']) for g in zero))
for g in zero:
    o = rows[g['original_target']]
    e = linked[g['expected']]
    print(' %s -> %s sites=%d size=%d masked_bytes orig=%s expected=%d' %
          (g['original_target'], g['expected'], len(g['sites']),
           g['target_size'], o.get('masked_bytes'), e.get('masked_bytes')))
    print('   owners:', o.get('owner'), '|', e.get('owner'))
    print('   sites:', ', '.join('%s@%s' % (s['linked_site'], s['original_offset']) for s in g['sites']))
