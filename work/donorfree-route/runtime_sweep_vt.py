"""Run the standard runtime sweeps against the isolated vtable candidate."""
import shutil
import subprocess
import sys
from pathlib import Path

H = Path(__file__).resolve().parent
S = H / 'auto' / 'sweep-vt-20261128'
EXE = 'run/RobloxQTSweepVT.exe'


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


run('featladder', [ 'featladder.py', EXE, '--json', 'auto/sweep-vt-20261128/featladder.json' ])
run('insertsweep', [ 'insertsweep.py', EXE, '--orig', 'run/RobloxOrig.exe' ], 'auto/insertsweep.json')
run('propsweep', [ 'propsweep.py', EXE ], 'auto/propsweep.json')
run('sweep-cases', [ 'sweep_case_exe.py', EXE ], 'auto/sweep_report.json')
run('scorecard', [ 'codex_feature_scorecard.py', EXE, '--skip-api' ])
run('api-parity', [ 'api_parity_scorecard.py', '--exe', EXE ], 'auto/api_parity_scorecard.json')
print('ALL RUNTIME SWEEPS COMPLETE', flush=True)
