"""Compare all direct-call groups against the accepted nine-handler patch rule."""
import json
from pathlib import Path

H = Path(__file__).resolve().parent

for label in ('linked-audit-20261128', 'sweep-ir2-20261128'):
    S = H / 'auto' / label
    groups = json.loads((S / 'direct-groups.json').read_text())['groups']
    rows = {r['orig']: r for r in json.loads((S / 'report.json').read_text())['rows']}
    print('\n===', label, 'groups', len(groups), '===')

    for target in ('00401680', '0055f940', '0061fb20'):
        g = next((x for x in groups if x['original_target'] == target), None)
        if g:
            row = rows.get(target, {})
            print(' group', target, 'expected', g['expected'], 'actual', g['actual'],
                  'sites', len(g['sites']), 'all_callers_masked',
                  all(s['caller_masked_equal'] for s in g['sites']),
                  'target_row_masked', row.get('masked_equal'),
                  'target_masked_bytes', row.get('masked_bytes'),
                  'exact_target_bytes', g['actual_bytes_match_expected'])

    counts = {}
    for g in groups:
        row = rows.get(g['original_target'], {})
        key = (bool(row.get('masked_equal')),
               all(s['caller_masked_equal'] for s in g['sites']),
               g['actual'] == '00000000',
               bool(g['actual_bytes_match_expected']))
        counts[key] = counts.get(key, 0) + 1
    for key, n in sorted(counts.items(), key=lambda kv: -kv[1]):
        print(' masked=%s callers=%s zero=%s exact=%s -> %d groups' % (*key, n))
