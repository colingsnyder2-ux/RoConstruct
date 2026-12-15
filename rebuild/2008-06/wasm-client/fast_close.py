"""Automated strict-link candidate closure with per-source rollback.

Rank candidates both by compiled objects that already define missing symbols
and by recovered source text that mentions missing symbols. Probe candidates
one at a time, keep only strict-link improvements with no duplicates, and
revert other manifest edits. Recovered source files are never edited.
"""
import json
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

import find_definers

ROOT = Path(__file__).resolve().parents[3]
WASM = ROOT / 'rebuild/2008-06/wasm-client'
NATIVE = ROOT / 'rebuild/2008-06/native-classes'
MANIFEST = WASM / 'sources.json'
OUT = ROOT / 'work/wasm-client/datamodel-probe'
LINKLOG = ROOT / 'work/wasm-client/datamodel-probe/link.log'
PY = sys.executable


def run(cmd):
    return subprocess.run(cmd, capture_output=True, text=True, errors='replace', cwd=str(ROOT))


def counts():
    t = LINKLOG.read_text(errors='replace')
    u = {m.group(1).strip() for m in re.finditer(r'undefined symbol: (.+)', t)}
    d = {m.group(1).strip() for m in re.finditer(r'duplicate symbol: (.+)', t)}
    return len(u), len(d)


def link(skip_probe=False):
    args = [PY, str(WASM / 'link_datamodel.py')]
    if skip_probe:
        args.append('--skip-probe')
    result = run(args)
    match = re.search(r'^(PASS|FAIL) DataModel link:', result.stdout, re.M)
    if not match:
        raise SystemExit('DataModel link did not reach linker:\n' + result.stdout + result.stderr)
    if match.group(1) != 'PASS':
        log = LINKLOG.read_text(errors='replace')
        linker_errors = re.findall(r'^wasm-ld: error:.*$', log, re.M)
        symbol_errors = [line for line in linker_errors
                         if 'undefined symbol:' in line or 'duplicate symbol:' in line]
        if not symbol_errors or len(symbol_errors) != len(linker_errors):
            raise SystemExit('DataModel link failed outside symbol resolution; refusing to score:\n' +
                             log[-4000:])
    return counts()


def load():
    return json.loads(MANIFEST.read_text())


def save(m):
    MANIFEST.write_text(json.dumps(m, indent=2) + '\n')


def outside_candidates():
    r = run([PY, str(WASM / 'find_definers.py'), '--all'])
    out = r.stdout + r.stderr
    names = []
    for line in out.splitlines():
        m = re.match(r'\s+\d+\s+(\S+\.o)\b', line)
        if m:
            names.append(m.group(1)[:-2] + '.cpp')
    return names


def source_candidates(limit=40):
    r = run([PY, str(WASM / 'find_source_definers.py'), '--top', str(limit)])
    names = []
    for line in (r.stdout + r.stderr).splitlines():
        if line.startswith('all candidate units'):
            break
        match = re.match(r'\s*\d+\s+(\S+\.cpp)\b', line)
        if match:
            names.append(match.group(1))
    return names


def compile_candidates(names, jobs):
    prep = run([PY, str(WASM / 'probe_datamodel.py'), '--prepare-only'])
    if prep.returncode:
        raise SystemExit(prep.stdout + prep.stderr)
    env = dict(os.environ, WASM_PROBE_SKIP_PREP='1')
    failed = []
    with ThreadPoolExecutor(max_workers=jobs) as pool:
        futures = {pool.submit(subprocess.run,
            [PY, str(WASM / 'probe_datamodel.py'), name], cwd=str(ROOT), env=env,
            capture_output=True, text=True, errors='replace'): name for name in names}
        for future in as_completed(futures):
            name = futures[future]
            result = future.result()
            if result.returncode:
                failed.append(name)
                print(f'  COMPILE FAIL {name}', flush=True)
            else:
                print(f'  COMPILED {name}', flush=True)
    return set(failed)


def providers_with_hits(names, missing, symbols_by_object):
    return [name for name in names if symbols_by_object.get(Path(name).stem, set()) & missing]


def viable_candidate_names(names):
    return [name for name in names if not name.startswith(('_tmp_', 'test_'))]


def main():
    jobs = min(8, max(1, (os.cpu_count() or 2) - 1))
    fast = '--fast' in sys.argv
    candidate_limit = 350 if fast else 40
    if fast:
        sys.argv.remove('--fast')
    if '--candidate-limit' in sys.argv:
        index = sys.argv.index('--candidate-limit')
        candidate_limit = int(sys.argv[index + 1])
        del sys.argv[index:index + 2]
    if '--jobs' in sys.argv:
        index = sys.argv.index('--jobs')
        jobs = int(sys.argv[index + 1])
        del sys.argv[index:index + 2]
        if jobs < 1:
            raise SystemExit('--jobs must be at least 1')
    base_u, base_d = link(skip_probe=fast)
    print(f'baseline undefined={base_u} duplicate={base_d}', flush=True)
    m0 = load()
    in_manifest = {name for key, names in m0.items() if key.endswith('_sources') for name in names}
    cands = viable_candidate_names(list(dict.fromkeys(
        outside_candidates() + source_candidates(candidate_limit))))
    cands = [n for n in cands
             if n not in in_manifest and (NATIVE / n).is_file()]
    print(f'ranked recovered-source candidates: {len(cands)}', flush=True)
    failed = compile_candidates(cands, jobs)
    trial_names = [name for name in cands if name not in failed]
    if fast:
        objects = [OUT / (Path(name).stem + '.o') for name in trial_names]
        symbols = find_definers.defined_symbols_by_object(find_definers.find_nm(), objects)
        trial_names = providers_with_hits(trial_names, find_definers.undefined_symbols(), symbols)
        print(f'compiled candidates defining current missing symbols: {len(trial_names)}', flush=True)
    kept = 0
    for name in trial_names:
        m = load()
        if name in m['sources']:
            continue
        m['sources'].append(name)
        save(m)
        u, d = link(skip_probe=True)
        if d == 0 and u < base_u:
            base_u = u
            kept += 1
            print(f'  KEEP {name}: undefined={u} dup={d}', flush=True)
        else:
            # revert only this addition
            m = load()
            m['sources'] = [s for s in m['sources'] if s != name]
            save(m)
            link(skip_probe=True)  # restore log
            print(f'  revert {name}: would-be undefined={u} dup={d}', flush=True)
    final_u, final_d = link(skip_probe=fast)
    print(f'full strict relink undefined={final_u} duplicate={final_d}', flush=True)
    base_u, base_d = final_u, final_d
    print(f'done kept={kept} final undefined={base_u} duplicate={base_d}', flush=True)


if __name__ == '__main__':
    main()
