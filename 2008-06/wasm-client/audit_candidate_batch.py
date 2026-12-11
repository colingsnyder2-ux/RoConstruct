"""Compile ranked recovered candidates together and report batch link effects."""
import json
import re
import sys
import argparse
from pathlib import Path

import fast_close

ROOT = fast_close.ROOT
WASM = fast_close.WASM
MANIFEST = fast_close.MANIFEST
OUT = ROOT / 'work/wasm-client/datamodel-probe'


def symbols(pattern, text):
    return {match.group(1).strip() for match in re.finditer(pattern, text)}


def unclassified_link_errors(text):
    errors = []
    for line in text.splitlines():
        if 'wasm-ld: error:' in line and not re.search(r'(?:undefined|duplicate) symbol:', line):
            errors.append(line.strip())
    return sorted(set(errors))


def link_log(arguments):
    result = fast_close.run([fast_close.PY, str(WASM / 'link_datamodel.py'), *arguments])
    if not re.search(r'^(?:PASS|FAIL) DataModel link:', result.stdout, re.M):
        raise SystemExit('Candidate link did not reach linker:\n' + result.stdout + result.stderr)
    return (OUT / 'link.log').read_text(errors='replace')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('jobs', nargs='?', type=int,
                        default=min(8, max(1, (fast_close.os.cpu_count() or 2) - 1)))
    parser.add_argument('--source-limit', type=int, default=40,
                        help='number of text-ranked source candidates to probe')
    parser.add_argument('--exclude', action='append', default=[],
                        help='compile candidate, but omit it from batch link')
    args = parser.parse_args()
    jobs = args.jobs
    excluded = set(args.exclude)
    baseline_undefined, baseline_duplicates = fast_close.link(skip_probe=True)
    baseline_log = (OUT / 'link.log').read_text(errors='replace')
    original_manifest = MANIFEST.read_bytes()
    manifest = json.loads(original_manifest)
    existing = {name for key, names in manifest.items() if key.endswith('_sources') for name in names}
    candidates = list(dict.fromkeys(fast_close.outside_candidates() + fast_close.source_candidates(args.source_limit)))
    candidates = [name for name in candidates
                  if name not in existing and (fast_close.NATIVE / name).is_file()]
    print(f'baseline undefined={baseline_undefined} duplicate={baseline_duplicates}')
    print(f'compile candidates={len(candidates)} jobs={jobs}')

    failed = fast_close.compile_candidates(candidates, jobs)
    compiled = [name for name in candidates if name not in failed
                and (OUT / (Path(name).stem + '.o')).is_file()]
    selected = [name for name in compiled if name not in excluded]
    trial_log = ''
    diagnostic_log = ''
    try:
        manifest['sources'].extend(selected)
        fast_close.save(manifest)
        trial_log = link_log(['--skip-probe'])
        (OUT / 'candidate-batch-link.log').write_text(trial_log, encoding='utf-8')
        diagnostic_log = link_log(['--skip-probe', '--allow-multiple-definition'])
        (OUT / 'candidate-batch-allow-multiple.log').write_text(diagnostic_log, encoding='utf-8')
    finally:
        MANIFEST.write_bytes(original_manifest)

    # Restore the authoritative strict-link log and verify manifest remained usable.
    final_undefined, final_duplicates = fast_close.link(skip_probe=True)
    unresolved = symbols(r'undefined symbol: (.+)', diagnostic_log)
    duplicates = symbols(r'duplicate symbol: (.+)', trial_log)
    baseline_symbols = symbols(r'undefined symbol: (.+)', baseline_log)
    summary = {
        'baseline_undefined': baseline_undefined,
        'baseline_duplicates': baseline_duplicates,
        'candidates': candidates,
        'compiled': compiled,
        'excluded_from_link': sorted(excluded),
        'linked_candidates': selected,
        'compile_failed': sorted(failed),
        'batch_undefined': len(unresolved),
        'batch_duplicates': len(duplicates),
        'batch_resolved_baseline': sorted(baseline_symbols - unresolved),
        'batch_new_undefined': sorted(unresolved - baseline_symbols),
        'batch_duplicate_symbols': sorted(duplicates),
        'batch_unclassified_link_errors': unclassified_link_errors(trial_log),
        'diagnostic_unclassified_link_errors': unclassified_link_errors(diagnostic_log),
        'restored_undefined': final_undefined,
        'restored_duplicates': final_duplicates,
    }
    (OUT / 'candidate-batch-summary.json').write_text(json.dumps(summary, indent=2) + '\n')
    print(f'batch compiled={len(compiled)} compile_failed={len(failed)}')
    print(f'batch diagnostic undefined={len(unresolved)} duplicate={len(duplicates)}')
    print(f'batch resolved baseline={len(baseline_symbols - unresolved)} new undefined={len(unresolved - baseline_symbols)}')
    if summary['batch_unclassified_link_errors'] or summary['diagnostic_unclassified_link_errors']:
        print('unclassified linker errors:', summary['batch_unclassified_link_errors'],
              summary['diagnostic_unclassified_link_errors'])
    print(f'restored strict link undefined={final_undefined} duplicate={final_duplicates}')
    print(f'details: {OUT / "candidate-batch-summary.json"}')


if __name__ == '__main__':
    main()
