"""Native sync: re-probe every linked native unit whose source or headers changed, then relink and gate.

One command for goal item 12. The build_cache keys each object on the full include-dependency content hash
(build_cache.valid), so re-probing is cheap: unchanged units report CACHED and only changed ones recompile.
A browser staging patch whose anchor text drifted makes probe_datamodel.py abort that unit as FAIL (never silently
links a stale object). This wrapper:
  1. re-probes the linked units (manifest units + linked native-classes units) in parallel,
  2. relinks the browser client,
  3. runs the browser verify gate,
and prints which units recompiled and any drift/compile FAILs. Nothing here recompiles on its own; it drives the
existing scripts and reads their output.

Usage: python rebuild/2008-06/wasm-client/native_sync.py [--jobs N] [--no-gate]
Exit non-zero if any unit failed, the link failed, or the gate did not pass.
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = Path(__file__).resolve().parents[3]
LOCK = ROOT / 'work/wasm-client/build.lock'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--no-gate', action='store_true', help='skip the browser verify gate')
    args = parser.parse_args()

    try:
        LOCK.mkdir(parents=True)
    except FileExistsError:
        raise SystemExit(f'build lock held ({LOCK}); another build is running. Retry when it clears.')

    try:
        # 1. Re-probe the linked set only: manifest units (their normal flags) and the native-classes units the link
        #    takes from native_link_extras.json (their native-flags profile). Unlinked scratch/trial units are skipped.
        import json
        extras = json.loads((HERE / 'native_link_extras.json').read_text(encoding='utf-8'))['units']
        native_dir = ROOT / 'rebuild/2008-06/native-classes'
        native = sorted({name for name in extras if (native_dir / name).is_file()})
        linked = native
        logs = ROOT / 'work/wasm-client/datamodel-probe'
        recompiled, fails = [], []
        for extra in ([], ['--native-profile', *native]):
            for old in logs.glob('parallel-probe-shard-*.log'):
                old.unlink()
            probe = subprocess.run([sys.executable, str(HERE / 'probe_datamodel_parallel.py'), '--jobs', str(args.jobs), *extra],
                                   cwd=ROOT, capture_output=True, text=True)
            for log in sorted(logs.glob('parallel-probe-shard-*.log')):
                text = log.read_text(encoding='utf-8', errors='replace')
                recompiled += re.findall(r'^PASS ([^:\s]+)', text, re.M)
                fails += re.findall(r'^FAIL ([^:\s]+)(?=:)', text, re.M)

        print(f'\n=== native-sync: {len(linked)} linked native units, {len(recompiled)} unit(s) recompiled, {len(fails)} failed ===')
        for name in recompiled:
            print('  recompiled ' + name)
        for name in fails:
            print('  FAILED     ' + name + '  (compile error or drifted staging patch; see its .log)')
        if fails:
            raise SystemExit('native re-probe reported failures; not linking. Fix the FAILED unit(s) above.')

        # 2. Relink (build_browser_client also re-probes browser units; it does not take the lock itself).
        link = subprocess.run([sys.executable, str(HERE / 'build_browser_client.py')], cwd=ROOT, capture_output=True, text=True)
        sys.stdout.write(''.join(link.stdout.splitlines(True)[-3:]))
        if link.returncode:
            sys.stderr.write(link.stderr[-3000:])
            raise SystemExit('link failed; see build_browser_client output above.')
        skipped = re.search(r'\((\d+) uncompiled native units skipped\)', link.stdout)
        if skipped and int(skipped.group(1)):
            raise SystemExit(f'{skipped.group(1)} linked unit(s) have no object; the link dropped them. Re-run after fixing.')
    finally:
        LOCK.rmdir()

    # 3. Verify gate (outside the lock: it only reads the served build).
    if args.no_gate:
        print('native-sync: skipped verify gate (--no-gate).')
        return
    gate = subprocess.run(['node', str(HERE / 'test_browser_client.cjs')], cwd=ROOT, capture_output=True, text=True)
    tail = (gate.stdout + gate.stderr).splitlines()[-3:]
    print('\n'.join(tail))
    if 'BROWSER_CLIENT_VERIFY_PASS' not in gate.stdout:
        raise SystemExit('verify gate did NOT pass.')
    print('native-sync: OK (re-probed, relinked, gate passed).')


if __name__ == '__main__':
    main()
