"""Compare frozen baseline audit against the isolated whole-sweep candidate."""
import json
from pathlib import Path

H = Path(__file__).resolve().parent
B = H / 'auto' / 'linked-audit-20261128'
S = H / 'auto' / 'sweep-20261128'


def load(p, name):
    return json.loads((p / name).read_text())


def diff_metric(name, b, s, higher_better=True):
    delta = s - b
    good = (delta > 0) if higher_better else (delta < 0)
    return {'baseline': b, 'candidate': s, 'delta': delta,
            'direction': 'improved' if good else ('unchanged' if delta == 0 else 'regressed')}


out = {}
for label, path in (('baseline', B), ('candidate', S)):
    fa = load(path, 'full-audit.json')
    ic = load(path, 'import-call-audit.json')['counts']
    da = load(path, 'import-data-reference-audit.json')['counts']
    dg = load(path, 'direct-groups.json')['counts']
    dc = fa['direct_calls']['counts']
    code = fa['function_groups']['code']
    out[label] = {
        'sha256': fa['inputs']['rebuilt']['sha256'],
        'code_normalized_candidates': code['target_aware'].get('normalized_match', 0),
        'code_catalog': code['catalog']['functions'],
        'direct_total': dc['direct_total'],
        'direct_matches': dc['direct_match_candidate'],
        'direct_different': dc['direct_different_candidate'],
        'direct_zero': dc['direct_zero'],
        'direct_target_groups_different': dg['different'],
        'direct_groups_same_target_bytes': dg['same_target_bytes'],
        'import_call_sites': ic['observed_original_import_sites'],
        'import_call_same': ic['same_import'],
        'import_call_different': ic.get('different_import', 0),
        'import_data_refs': da['observed'],
        'import_data_same': da['same'],
        'import_data_different': da.get('different', 0),
        'import_data_unpaired': da.get('unpaired', 0),
        'imports_present': fa['imports']['present_in_rebuilt'],
        'strings_present': fa['strings']['present_in_rebuilt'],
        'rtti_present': fa['rtti_type_names']['present_in_rebuilt'],
        'resources_same': fa['resources']['same_key_and_bytes'],
    }

b, s = out['baseline'], out['candidate']
out['deltas'] = {
    key: diff_metric(key, b[key], s[key], higher_better=(key not in (
        'direct_different', 'direct_zero', 'direct_target_groups_different',
        'import_call_different', 'import_data_different')))
    for key in b if key not in ('sha256',)
}
path = S / 'static-deltas.json'
path.write_text(json.dumps(out, indent=2), encoding='utf-8')
print(json.dumps(out, indent=2))
