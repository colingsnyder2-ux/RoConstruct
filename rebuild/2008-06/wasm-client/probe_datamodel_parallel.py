"""Prepare shared headers once, then compile independent Wasm units in parallel."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[3]
HERE = Path(__file__).resolve().parent
OUT = ROOT / 'work/wasm-client/datamodel-probe'
MANIFEST = HERE / 'sources.json'

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--jobs', type=int, default=min(8, os.cpu_count() or 1))
parser.add_argument('--clean', action='store_true')
parser.add_argument('--native-profile', action='store_true',
                    help='apply per-source native flags to manifest sources')
parser.add_argument('--all-native-classes', action='store_true',
                    help='compile every top-level native-classes .cpp with its native-flags profile')
parser.add_argument('sources', nargs='*', help='optional source filenames to compile as one parallel batch')
args = parser.parse_args()
if args.jobs < 1:
    parser.error('--jobs must be positive')

manifest = json.loads(MANIFEST.read_text())
sources = args.sources or [name for key in ('sources', 'recovered_wasm_sources', 'boost_thread_sources', 'boost_signals_sources', 'browser_sources', 'source_reuse_sources', 'client_source_sources')
                           for name in manifest.get(key, [])]
if len(sources) != len(set(sources)):
    raise SystemExit('manifest has duplicate compile filenames')
if args.sources:
    native_classes = ROOT / 'rebuild/2008-06/native-classes'
    unknown = [name for name in sources if not (native_classes / name).is_file()]
    if unknown:
        raise SystemExit('unknown native source(s): ' + ', '.join(unknown))
manifest_names = set() if args.sources else set(sources)  # compiled with their own (non-native) profile
if not args.sources and args.all_native_classes:
    native_classes = ROOT / 'rebuild/2008-06/native-classes'
    existing = set(sources)
    sources.extend(name for name in sorted(path.name for path in native_classes.glob('*.cpp'))
                   if name not in existing)

prepare = subprocess.run([sys.executable, str(HERE / 'probe_datamodel.py'), '--prepare-only'], cwd=ROOT)
if prepare.returncode:
    raise SystemExit(prepare.returncode)

# --native-profile applies only to units beyond the manifest; manifest units keep the flags a normal build uses.
groups = [[n for n in sources if n in manifest_names], [n for n in sources if n not in manifest_names]]
shards = [(g == 1, group[index::args.jobs]) for g, group in enumerate(groups) for index in range(args.jobs)]
shards = [(native, shard) for native, shard in shards if shard]
env = dict(os.environ, WASM_PROBE_SKIP_PREP='1')

def compile_shard(index, native, names):
    command = [sys.executable, str(HERE / 'probe_datamodel.py')]
    if args.clean:
        command.append('--clean')
    if args.native_profile or (native and args.all_native_classes):
        command.append('--native-profile')
    # probe_datamodel.py stops the whole batch with SystemExit when a staged-source patch no longer matches its unit.
    # Record that unit as FAIL and resume after it, so every later unit is still rebuilt (no stale objects linked).
    output, remaining, returncode = '', list(names), 0
    while remaining:
        result = subprocess.run([*command, *remaining], cwd=ROOT, env=env,
                                capture_output=True, text=True)
        output += result.stdout + result.stderr
        done = re.findall(r'^(?:CACHED|PASS|FAIL) ([^:\s]+)', result.stdout, re.M)
        returncode |= result.returncode
        processed = len(done)
        if result.returncode == 0 or processed >= len(remaining) or (done and done[-1] != remaining[processed - 1]):
            break
        aborted = remaining[processed]
        reason = (result.stderr.strip().splitlines() or result.stdout.strip().splitlines() or ['aborted'])[-1]
        output += f'FAIL {aborted}: {reason}\n'
        remaining = remaining[processed + 1:]
    log = OUT / f'parallel-probe-shard-{index + 1:02d}.log'
    log.write_text(output, encoding='utf-8')
    states = re.findall(r'^(?:CACHED|PASS|FAIL) ', output, re.M)
    fails = [line for line in output.splitlines() if line.startswith('FAIL ')]
    return index + 1, len(names), len(states) - len(fails), len(fails), returncode, log, fails

failed = False
with ThreadPoolExecutor(max_workers=args.jobs) as executor:
    futures = [executor.submit(compile_shard, index, native, shard) for index, (native, shard) in enumerate(shards)]
    for future in futures:
        index, count, passed, failures, code, log, fail_lines = future.result()
        print(f'shard {index}: units={count} pass_or_cached={passed} failed={failures}; {log}', flush=True)
        for line in fail_lines:
            print('  ' + line, flush=True)
        failed |= code != 0

raise SystemExit(1 if failed else 0)
