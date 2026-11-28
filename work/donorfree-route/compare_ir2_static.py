"""Compare all static audit snapshots including the final candidate."""
import json
from pathlib import Path

H = Path(__file__).resolve().parent
paths = {
    'baseline': H / 'auto' / 'linked-audit-20261128',
    'sweep': H / 'auto' / 'sweep-20261128',
    'max_safe': H / 'auto' / 'sweep-max2-20261128',
    'vt': H / 'auto' / 'sweep-vt-20261128',
    'ir': H / 'auto' / 'sweep-ir-20261128',
    'ir2': H / 'auto' / 'sweep-ir2-20261128',
}
out = {}
for label, p in paths.items():
    fa = json.loads((p / 'full-audit.json').read_text())
    ic = json.loads((p / 'import-call-audit.json').read_text())['counts']
    da = json.loads((p / 'import-data-reference-audit.json').read_text())['counts']
    dg = json.loads((p / 'direct-groups.json').read_text())['counts']
    vt = json.loads((p / 'vtable-audit.json').read_text())['slots']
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
        'vtable_slots_matching': vt['matching_expected'],
        'vtable_slots_different': vt['different_expected'],
        'vtable_slots_unknown': vt['unknown_expected'],
    }
out['ir2_vs_ir'] = {k: out['ir2'][k] - out['ir'][k] for k in out['ir2'] if k != 'sha256'}
path = paths['ir2'] / 'static-comparison.json'
path.write_text(json.dumps(out, indent=2), encoding='utf-8')
print(json.dumps({k: v for k, v in out.items()
                  if k in ('baseline', 'sweep', 'max_safe', 'vt', 'ir', 'ir2', 'ir2_vs_ir')}, indent=2))
