"""Finish IR6 validation after the shared runtime/camera pipeline exits.

The runtime harnesses and PrintWindow capture scripts share auto/ outputs and
client windows, so IR6 must wait until finish_validation.py (IR2/IR5/IR5Z and
their captures) and its own static audit have exited. Then it runs the same
full gates for IR6 and regenerates the acceptance/report artifacts.
"""
import subprocess
import sys
import time
from pathlib import Path

import psutil

H = Path(__file__).resolve().parent
WAIT_FOR = (
    'runtime_sweep_ir2.py',
    'finish_validation.py',
    'static_sweep_variant.py sweep-ir6-20261128',
)


def read(path):
    data = path.read_bytes()
    for enc in ('utf-8-sig', 'utf-16', 'utf-8'):
        try:
            return data.decode(enc)
        except UnicodeDecodeError:
            continue
    return data.decode('utf-8', errors='replace')


def wait_for_shared_gates():
    print('WAIT for shared runtime/camera/static gates', flush=True)
    while True:
        active = []
        for p in psutil.process_iter(['cmdline']):
            try:
                cmd = ' '.join(p.info['cmdline'] or [])
            except (psutil.AccessDenied, psutil.NoSuchProcess):
                continue
            if any(token in cmd for token in WAIT_FOR):
                active.append(cmd)
        if not active:
            print('SHARED GATES CLEAR', flush=True)
            return
        time.sleep(5)


def run(name, args):
    log = H / 'auto' / ('finish-validation-ir6-%s.log' % name)
    print('START', name, flush=True)
    with log.open('w', encoding='utf-8') as fh:
        proc = subprocess.run([sys.executable, *args], cwd=H, stdout=fh,
                              stderr=subprocess.STDOUT, text=True)
    print('DONE ', name, 'rc=', proc.returncode, flush=True)
    if proc.returncode:
        print(read(log)[-4000:], flush=True)
        raise SystemExit('%s failed' % name)


wait_for_shared_gates()

report_log = H / 'auto' / 'finish-validation-final-report.log'
assert report_log.exists() and 'FINAL_EVIDENCE_REPORT.md' in read(report_log), 'prior validation did not finish cleanly'
for folder in ('sweep-ir5-20261128', 'sweep-ir5z-20261128'):
    S = H / 'auto' / folder
    assert (S / 'scorecard.log').exists(), '%s not runtime-verified' % folder
    assert (S / 'full-audit.json').exists(), '%s static audit missing' % folder

run('static-comparison', ['compare_ir4_static.py'])
run('literal-stats', ['literal_body_stats.py'])
run('runtime', ['runtime_sweep_variant.py', 'sweep-ir6-20261128', 'run/RobloxQTSweepIR6.exe'])
run('camera', ['camera_printwindow_capture.py', 'ir6', 'run/RobloxQTSweepIR6.exe'])
run('camera-compare', ['camera_compare_printwindow.py'])
run('final-report', ['write_final_report.py'])
run('acceptance', ['acceptance_summary.py'])
print('IR6 VALIDATION COMPLETE', flush=True)
