"""Compile/link native one-build source roster as Wasm diagnostics; never promote automatically."""
import concurrent.futures
import json
import os
import re
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
WASM = Path(__file__).resolve().parent
NATIVE = ROOT / 'rebuild/2008-06/native-classes'
ROSTER = WASM / 'native-class-roster-current.json'
MANIFEST = WASM / 'sources.json'
OUT = ROOT / 'work/wasm-client/datamodel-probe/native-roster-audit'
PY = sys.executable


def run(args, env=None):
    return subprocess.run(args, cwd=ROOT, env=env, capture_output=True,
                          text=True, errors='replace')


def symbols(path):
    text = Path(path).read_text(errors='replace')
    if 'DataModel link did not reach linker:' in text or (
            'em++: error:' in text and 'wasm-ld:' not in text):
        raise RuntimeError('wasm-ld did not run; see ' + str(path))
    undefined = set(re.findall(r'undefined symbol: (.+)', text))
    duplicates = set(re.findall(r'duplicate symbol: (.+)', text))
    return undefined, duplicates


def main():
    jobs = min(8, max(1, (os.cpu_count() or 2) - 1))
    batch_size = 48
    link_only = '--link-only' in sys.argv
    if '--jobs' in sys.argv:
        i = sys.argv.index('--jobs')
        jobs = int(sys.argv[i + 1])
    if '--batch-size' in sys.argv:
        i = sys.argv.index('--batch-size')
        batch_size = int(sys.argv[i + 1])
    if jobs < 1 or batch_size < 1:
        raise SystemExit('--jobs and --batch-size must be positive')

    manifest_bytes = MANIFEST.read_bytes()
    manifest = json.loads(manifest_bytes)
    selected = set(manifest['sources'])
    roster_data = json.loads(ROSTER.read_text())
    roster = list(dict.fromkeys(roster_data['sources']))
    candidates = [name for name in roster
                  if name not in selected and (NATIVE / name).is_file()]
    missing = [name for name in roster if not (NATIVE / name).is_file()]
    OUT.mkdir(parents=True, exist_ok=True)
    prep = run([PY, str(WASM / 'probe_datamodel.py'), '--prepare-only'])
    if prep.returncode:
        raise SystemExit(prep.stdout + prep.stderr)
    env = dict(os.environ, WASM_PROBE_SKIP_PREP='1')
    compile_results = {}
    profile_groups = {}
    for name in candidates:
        source_text = (NATIVE / name).read_text(encoding='utf-8-sig', errors='replace')
        match = re.search(r'^// native-flags: (.*)$', source_text, re.M)
        flags = [token.strip('"') for token in shlex.split(match.group(1), posix=False)] if match else []
        includes = []
        i = 0
        while i < len(flags):
            if flags[i] == '/I' and i + 1 < len(flags):
                i += 1
                includes.append(flags[i])
            elif flags[i].startswith('/I'):
                includes.append(flags[i])
            i += 1
        profile_groups.setdefault(tuple(includes), []).append(name)
    compile_batches = []
    for names in profile_groups.values():
        compile_batches.extend(names[i:i + 24] for i in range(0, len(names), 24))
    print(f'native roster={len(roster)} unique; candidates={len(candidates)}; '
          f'missing from native-classes={len(missing)}; profile groups={len(profile_groups)}; '
          f'compile batches={len(compile_batches)}; jobs={jobs}', flush=True)

    def compile_batch(names):
        result = run([PY, str(WASM / 'probe_datamodel.py'), '--native-profile', *names], env)
        text = result.stdout + result.stderr
        batch_results = {}
        for name in names:
            match = re.search(r'^(?:PASS|CACHED|FAIL) ' + re.escape(name) + r'(?::|$)', text, re.M)
            batch_results[name] = bool(match and not match.group(0).startswith('FAIL '))
        return batch_results, result.returncode, text.strip()

    if link_only:
        previous = json.loads((OUT / 'summary.json').read_text())
        failed = set(previous['compile_failed'])
        compile_results = {name: name not in failed for name in candidates}
        print(f'reusing prior compile results: {sum(compile_results.values())}/'
              f'{len(candidates)}', flush=True)
    else:
        with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
            futures = [pool.submit(compile_batch, names) for names in compile_batches]
            for future in concurrent.futures.as_completed(futures):
                results, code, output = future.result()
                compile_results.update(results)
                for name in results:
                    print(('PASS ' if results[name] else 'FAIL ') + name, flush=True)

    baseline = run([PY, str(WASM / 'link_datamodel.py'), '--skip-probe'])
    base_log = ROOT / 'work/wasm-client/datamodel-probe/link.log'
    shutil.copy2(base_log, OUT / 'baseline-link.log')
    baseline_undefined, baseline_duplicates = symbols(base_log)
    passing = [name for name in candidates if compile_results.get(name)]
    batches = []
    try:
        for index in range(0, len(passing), batch_size):
            names = passing[index:index + batch_size]
            trial = json.loads(manifest_bytes)
            trial['sources'].extend(names)
            MANIFEST.write_text(json.dumps(trial, indent=2) + '\n')
            batch_id = index // batch_size + 1
            strict_result = run([PY, str(WASM / 'link_datamodel.py'), '--skip-probe'])
            strict_log = OUT / f'batch-{batch_id:03d}-strict-link.log'
            shutil.copy2(base_log, strict_log)
            _, duplicates = symbols(strict_log)
            # Let wasm-ld continue past provider collisions to expose undefineds.
            result = run([PY, str(WASM / 'link_datamodel.py'), '--skip-probe',
                          '--allow-multiple-definition'])
            log = OUT / f'batch-{batch_id:03d}-link.log'
            shutil.copy2(base_log, log)
            undefined, _ = symbols(log)
            batches.append({
                'sources': names,
                'exit': result.returncode,
                'undefined': len(undefined),
                'duplicates': len(duplicates),
                'resolved_baseline': len(baseline_undefined - undefined),
                'new_undefined': len(undefined - baseline_undefined),
                'new_duplicate_symbols': sorted(duplicates - baseline_duplicates),
                'diagnostics': str(log.relative_to(ROOT)),
                'strict_diagnostics': str(strict_log.relative_to(ROOT)),
            })
            print(f"LINK batch {len(batches)}: undefined={len(undefined)} "
                  f"duplicates={len(duplicates)} "
                  f"resolved={batches[-1]['resolved_baseline']} "
                  f"new={batches[-1]['new_undefined']}", flush=True)
    finally:
        MANIFEST.write_bytes(manifest_bytes)

    final = run([PY, str(WASM / 'link_datamodel.py'), '--skip-probe'])
    final_undefined, final_duplicates = symbols(base_log)
    summary = {
        'roster_entries': len(roster),
        'roster_unique': len(set(roster)),
        'candidates': len(candidates),
        'missing_from_native_classes': missing,
        'compiled': sum(compile_results.values()),
        'compile_failed': [n for n, ok in compile_results.items() if not ok],
        'batch_size': batch_size,
        'baseline_undefined': len(baseline_undefined),
        'baseline_duplicates': len(baseline_duplicates),
        'batches': batches,
        'restored_link_exit': final.returncode,
        'restored_undefined': len(final_undefined),
        'restored_duplicates': len(final_duplicates),
    }
    (OUT / 'summary.json').write_text(json.dumps(summary, indent=2) + '\n')
    print(f"done compiled={summary['compiled']}/{len(candidates)}; "
          f"restored undefined={summary['restored_undefined']} "
          f"duplicates={summary['restored_duplicates']}; summary={OUT / 'summary.json'}",
          flush=True)
    return 0 if final.returncode and not (final_undefined != baseline_undefined or final_duplicates != baseline_duplicates) else final.returncode


if __name__ == '__main__':
    raise SystemExit(main())
