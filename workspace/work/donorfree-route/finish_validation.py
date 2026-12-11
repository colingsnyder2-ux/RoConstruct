"""Finish the frozen candidate validation once the in-flight IR2 sweep exits.

Runs sequentially because the runtime harnesses share auto/ result paths and the
PrintWindow capture scripts need exclusive client windows:
  1. wait for runtime_sweep_ir2.py and check its completion log
  2. full runtime sweep for IR5, then IR5Z
  3. PrintWindow captures for orig, max2, vt, ir2, ir5, ir5z
  4. camera comparison and consolidated evidence report
"""
import glob
import subprocess
import sys
import time
from pathlib import Path

import psutil

H = Path(__file__).resolve().parent
IR2_LOG_GLOB = str(Path.home() / '.local/share/opencode/shell/*/sh_224068cb5001svw7mJT7TIf4ow.out')


def run(name, args):
    log = H / 'auto' / ('finish-validation-%s.log' % name)
    print('START', name, flush=True)
    with log.open('w', encoding='utf-8') as fh:
        proc = subprocess.run([sys.executable, *args], cwd=H, stdout=fh,
                              stderr=subprocess.STDOUT, text=True)
    print('DONE ', name, 'rc=', proc.returncode, flush=True)
    if proc.returncode:
        print(log.read_text(encoding='utf-8', errors='replace')[-4000:], flush=True)
        raise SystemExit('%s failed' % name)


def wait_for_ir2():
    print('WAIT for IR2 runtime sweep', flush=True)
    while True:
        found = False
        for p in psutil.process_iter(['cmdline']):
            try:
                cmd = ' '.join(p.info['cmdline'] or [])
            except (psutil.AccessDenied, psutil.NoSuchProcess):
                continue
            if 'runtime_sweep_ir2.py' in cmd:
                found = True
                break
        if not found:
            break
        time.sleep(5)
    logs = sorted(glob.glob(IR2_LOG_GLOB))
    assert logs, IR2_LOG_GLOB
    text = Path(logs[-1]).read_text(encoding='utf-8', errors='replace')
    print(text[-1200:], flush=True)
    assert 'ALL RUNTIME SWEEPS COMPLETE' in text, 'IR2 sweep did not complete cleanly'


wait_for_ir2()
run('ir5-runtime', ['runtime_sweep_variant.py', 'sweep-ir5-20261128', 'run/RobloxQTSweepIR5.exe'])
run('ir5z-runtime', ['runtime_sweep_variant.py', 'sweep-ir5z-20261128', 'run/RobloxQTSweepIR5Z.exe'])

CAPTURES = [
    ('orig', 'run/RobloxOrig.exe'),
    ('max2', 'run/RobloxQTSweepMax2.exe'),
    ('vt', 'run/RobloxQTSweepVT.exe'),
    ('ir2', 'run/RobloxQTSweepIR2.exe'),
    ('ir5', 'run/RobloxQTSweepIR5.exe'),
    ('ir5z', 'run/RobloxQTSweepIR5Z.exe'),
]
for label, exe in CAPTURES:
    run('camera-' + label, ['camera_printwindow_capture.py', label, exe])

run('camera-compare', ['camera_compare_printwindow.py'])
run('final-report', ['write_final_report.py'])
print('FINAL VALIDATION COMPLETE', flush=True)
