"""One-command repair loop: supply_missing.py -> build_browser_client.py --fast -> test_browser_client.cjs.

Stops when the gate prints BROWSER_CLIENT_VERIFY_PASS, when supply_missing.py finds no new supplier unit, or after
--rounds. One summary line per step with its time. Takes work/wasm-client/build.lock only around the link.
The --fast link is -O1; run build_browser_client.py without --fast for a build handed to users.
Usage: python fastloop.py [--rounds N] [--no-supply]
"""
import argparse
import re
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
LOCK = ROOT / 'work/wasm-client/build.lock'


def step(name, cmd, timeout=None):
    t0 = time.time()
    try:
        r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, errors='replace', timeout=timeout)
        out = r.stdout + r.stderr
    except subprocess.TimeoutExpired as e:
        out = (e.stdout or b'').decode(errors='replace') if isinstance(e.stdout, bytes) else (e.stdout or '')
        out += '\nTIMEOUT'
    return out, time.time() - t0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--rounds', type=int, default=4)
    ap.add_argument('--no-supply', action='store_true')
    args = ap.parse_args()
    for i in range(1, args.rounds + 1):
        added = 0
        if not args.no_supply:
            out, dt = step('supply', [sys.executable, '-u', str(HERE / 'supply_missing.py')])
            m = re.search(r'^added (\d+) units', out, re.M)
            added = int(m.group(1)) if m else 0
            units = re.search(r'^supplier units: (.*)$', out, re.M)
            print(f'[{i}] supply {dt:.0f}s: +{added} {units.group(1) if units else ""}', flush=True)
        try:
            LOCK.mkdir()
        except FileExistsError:
            raise SystemExit(f'{LOCK} is held by another build; not linking')
        try:
            out, dt = step('link', [sys.executable, str(HERE / 'build_browser_client.py'), '--fast'])
        finally:
            LOCK.rmdir()
        times = ' '.join(re.findall(r'\[time\] (.*)', out))
        res = re.search(r'^(PASS browser client build.*|FAIL.*)$', out, re.M)
        print(f'[{i}] link {dt:.0f}s ({times}): {res.group(1)[:160] if res else out[-300:]}', flush=True)
        if not res or res.group(1).startswith('FAIL'):
            return 1
        out, dt = step('gate', ['node', str(HERE / 'test_browser_client.cjs')], timeout=240)
        gate = re.search(r'BROWSER_CLIENT_VERIFY_PASS|pageerror: .*|console\.error: .*', out)
        print(f'[{i}] gate {dt:.0f}s: {gate.group(0)[:200] if gate else out[-300:]}', flush=True)
        if gate and gate.group(0) == 'BROWSER_CLIENT_VERIFY_PASS':
            return 0
        if not args.no_supply and added == 0:
            print('no new supplier units; stopping', flush=True)
            return 1
    return 1


if __name__ == '__main__':
    sys.exit(main())
