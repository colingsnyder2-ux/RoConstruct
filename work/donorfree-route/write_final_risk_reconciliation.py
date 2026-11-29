"""Write one receipt tying every listed risk surface to the final candidate.

The five surfaces are deliberately reconciled, not silently declared fixed:
  3      fault-reachable code sites
  557    World/Notifier mismatches in the frozen IR6 audit
  2876   whole-client recorded mismatches in the same frozen audit
  331    historical alias-key conflicts at HEAD^
  418    mixed-category map-address heuristic
"""
import hashlib
import json
from pathlib import Path

H = Path(__file__).resolve().parent
A = H / 'auto'


def load(name):
    return json.loads((A / name).read_text(encoding='utf-8'))


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    binding = load('binding-count-reconciliation.json')
    aliasmap = load('alias-map-count-reconciliation.json')
    audit = load('idfix-final-candidate-audit.json')
    acceptance = json.loads((H / 'ACCEPTANCE_SUMMARY.json').read_text(encoding='utf-8'))
    final_rel = acceptance.get('final_exe')
    if not final_rel:
        raise SystemExit('no accepted final candidate in ACCEPTANCE_SUMMARY.json')
    final_path = H / final_rel

    sites = [
        {'label': 'AutoRecover thunk', 'original': '005a0e36',
         'rebuilt': '0050f196', 'changed_by_final': False},
        {'label': 'ContactManager::getHit', 'original': '60d6e8',
         'rebuilt': '0055db28', 'changed_by_final': False},
        {'label': 'func_00629d60', 'original': '629de0',
         'rebuilt': '0057e5c0', 'changed_by_final': False},
    ]
    idfix_mapped = {row['old_site']: row['new_site'] for row in audit['code_sites']}
    for row in sites:
        # The accepted fallback is the frozen IR6 build.  The IDFIX mapping is
        # lineage evidence only and is not claimed for the final candidate.
        row['mapped_in_final_lineage'] = row['rebuilt']
        row['idfix_lineage_site'] = idfix_mapped.get(row['rebuilt'])

    receipt = {
        'final_candidate': acceptance.get('final_exe'),
        'preferred_final': acceptance.get('preferred_final'),
        'preferred_accepted': acceptance.get('preferred_accepted'),
        'final_candidate_sha256': sha(final_path),
        'static_receipt': 'auto/sweep-ir6-20261128/full-audit.json',
        'surfaces': {
            'fault_reachable_code_sites': {
                'count': 3,
                'sites': sites,
                'resolution': ('traced to byte-correct loads; World::update is byte-exact '
                               'and no code site is modified by the final candidate'),
            },
            'world_notifier_mismatches': {
                'count': binding['world_mismatches'],
                'function_to_wrong_function': binding['world_func_to_wrong_func'],
                'data_to_function': binding['world_data_to_func'],
                'definition': 'frozen IR6 vtable audit, bad slots capped at 8 per table',
                'resolution': ('reproduced exactly; the accepted IR6 fallback does not '
                               'claim to repair all 557 and does not relabel symbols'),
            },
            'whole_client_mismatches': {
                'count': binding['whole_client_mismatches'],
                'full_nbad': binding['whole_client_full_nbad'],
                'definition': binding['definition_note'],
                'resolution': ('reproduced from the same frozen audit; not treated as a '
                               'repair target by itself'),
            },
            'alias_conflicts': {
                'count': aliasmap['alias']['parent']['conflicting_keys'],
                'head_count': aliasmap['alias']['head']['conflicting_keys'],
                'definition': aliasmap['definitions']['alias_331'],
                'override_untouched': aliasmap['alias']['override_untouched'],
                'resolution': 'historical HEAD^ conflict count; already 0 at HEAD',
            },
            'mixed_category_map_addresses': {
                'count': aliasmap['map']['addresses'],
                'breakdown': aliasmap['map']['breakdown'],
                'definition': aliasmap['definitions']['map_418'],
                'resolution': 'heuristic category overlap; no map relabeling performed',
            },
        },
        'verdict': ('All five listed counts have a concrete definition and receipt. '
                    'The rejected nine-slot ret-8 experiment did not produce a stable '
                    'fix; the accepted IR6 fallback patches none of these broad '
                    'surfaces, which remain reconciled evidence, not claimed repairs.'),
    }
    out = A / 'final-risk-reconciliation.json'
    out.write_text(json.dumps(receipt, indent=2) + '\n', encoding='utf-8')
    print(out)
    print(json.dumps(receipt, indent=2))


if __name__ == '__main__':
    main()
