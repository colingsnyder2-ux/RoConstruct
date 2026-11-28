"""Run the standard runtime sweeps against an isolated candidate.

Usage: python runtime_sweep_variant.py sweep-ir3-20261128 run/RobloxQTSweepIR3.exe
"""
import shutil
import subprocess
import sys
from pathlib import Path

H = Path(__file__).resolve().parent
if len(sys.argv) != 3:
    raise SystemExit('usage: runtime_sweep_variant.py FOLDER EXE')
folder, exe = sys.argv[1], sys.argv[2]
S = H / 'auto' / folder
assert S.is_dir(), S


def run(name, args, result_file=None):
    log = S / (name + '.log')
    print('START', name, flush=True)
    proc = subprocess.run([sys.executable, *args], cwd=H, capture_output=True, text=True)
    log.write_text(proc.stdout + ('\nSTDERR\n' + proc.stderr if proc.stderr else ''), encoding='utf-8')
    print('DONE ', name, 'rc=', proc.returncode, flush=True)
    if proc.returncode:
        print((proc.stdout + proc.stderr)[-2000:], flush=True)
        raise SystemExit('%s failed' % name)
    if result_file:
        shutil.copy2(H / result_file, S / Path(result_file).name)
    return proc.stdout


run('featladder', ['featladder.py', exe, '--json', 'auto/%s/featladder.json' % folder])
run('insertsweep', ['insertsweep.py', exe, '--orig', 'run/RobloxOrig.exe'], 'auto/insertsweep.json')
run('propsweep', ['propsweep.py', exe], 'auto/propsweep.json')
run('sweep-cases', ['sweep_case_exe.py', exe], 'auto/sweep_report.json')
run('scorecard', ['codex_feature_scorecard.py', exe, '--skip-api'])
run('api-parity', ['api_parity_scorecard.py', '--exe', exe], 'auto/api_parity_scorecard.json')
print('ALL RUNTIME SWEEPS COMPLETE', flush=True)
