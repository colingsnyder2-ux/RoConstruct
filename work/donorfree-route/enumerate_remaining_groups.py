"""Enumerate residual direct-call groups by the available evidence."""
import json
import sys
from pathlib import Path

H = Path(__file__).resolve().parent
folder = sys.argv[1] if len(sys.argv) > 1 else 'sweep-ir4z-20261128'
S = H / 'auto' / folder
groups = json.loads((S / 'direct-groups.json').read_text())['groups']
rows = {r['orig']: r for r in json.loads((S / 'report.json').read_text())['rows']}
linked = {r['linked']: r for r in rows.values() if r.get('linked')}

buckets = {
    'masked_o_e_caller_a_different': [],
    'masked_o_e_caller_no_actual': [],
    'masked_o_e_a_caller_not_masked': [],
    'other': [],
}
for g in groups:
    o = rows.get(g['original_target'])
    e = linked.get(g['expected'])
    a = linked.get(g['actual'])
    caller = all(s['caller_masked_equal'] for s in g['sites'])
    om = bool(o and o.get('masked_equal'))
    em = bool(e and e.get('masked_equal'))
    am = bool(a and a.get('masked_equal'))
    row = (len(g['sites']), g['original_target'], g['expected'], g['actual'], g['target_size'],
           o.get('masked_bytes') if o else None, e.get('masked_bytes') if e else None,
           a.get('masked_bytes') if a else None,
           o.get('owner') if o else None, a.get('owner') if a else None,
           e.get('owner') if e else None)
    if caller and om and em and g['actual'] != '00000000' and not am:
        buckets['masked_o_e_caller_a_different'].append(row)
    elif caller and om and em and g['actual'] == '00000000':
        buckets['masked_o_e_caller_no_actual'].append(row)
    elif caller and om and em and am:
        buckets['masked_o_e_a_caller_not_masked'].append(row)
    else:
        buckets['other'].append(row)

for name, rows_out in buckets.items():
    print('\n%s: %d groups, %d sites' % (name, len(rows_out), sum(r[0] for r in rows_out)))
    for r in sorted(rows_out, reverse=True)[:30]:
        print('  sites=%d orig=%s expected=%s actual=%s size=%d masked(o/e/a)=%s/%s/%s' %
              (r[0], r[1], r[2], r[3], r[4], r[5], r[6], r[7]))
        print('    owners: %s | %s | %s' % (r[8], r[9], r[10]))
