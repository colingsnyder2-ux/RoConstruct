"""Compare baseline, 33-site sweep, and direct-clone max static audits."""
import json
from pathlib import Path

H = Path(__file__).resolve().parent
paths = {
    'baseline': H / 'auto' / 'linked-audit-20261128',
    'sweep': H / 'auto' / 'sweep-20261128',
    'max': H / 'auto' / 'sweep-max-20261128',
}
out = {}
for label, p in paths.items():
    fa = json.loads((p / 'full-audit.json').read_text())
    ic = json.loads((p / 'import-call-audit.json').read_text())['counts']
    da = json.loads((p / 'import-data-reference-audit.json').read_text())['counts']
    dg = json.loads((p / 'direct-groups.json').read_text())['counts']
    dc = fa['direct_calls']['counts']
    out[label] = {
        'sha256': fa['inputs']['rebuilt']['sha256'],
        'direct_matches': dc['direct_match_candidate'],
        'direct_different': dc['direct_different_candidate'],
        'direct_zero': dc['direct_zero'],
        'direct_groups_different': dg['different'],
        'direct_groups_same_bytes': dg['same_target_bytes'],
        'import_call_same': ic['same_import'],
        'import_call_different': ic.get('different_import', 0),
        'import_data_same': da['same'],
        'import_data_different': da.get('different', 0),
    }
out['max_vs_baseline'] = {k: out['max'][k] - out['baseline'][k]
                          for k in out['max'] if k != 'sha256'}
out['max_vs_sweep'] = {k: out['max'][k] - out['sweep'][k]
                       for k in out['max'] if k != 'sha256'}
path = paths['max'] / 'static-comparison.json'
path.write_text(json.dumps(out, indent=2), encoding='utf-8')
print(json.dumps(out, indent=2))
