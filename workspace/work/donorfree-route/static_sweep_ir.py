"""Run all static audits for the isolated import-repair candidate."""
import subprocess
import sys
from pathlib import Path

H = Path(__file__).resolve().parent
S = H / 'auto' / 'sweep-ir-20261128'

for name in ('full_audit.py', 'audit_import_calls.py', 'audit_import_data_refs.py', 'group_direct_calls.py'):
    print('START', name, flush=True)
    proc = subprocess.run([sys.executable, name], cwd=S, capture_output=True, text=True)
    (S / (name + '.log')).write_text(proc.stdout + proc.stderr, encoding='utf-8')
    print('DONE ', name, 'rc=', proc.returncode, flush=True)
    if proc.returncode:
        print((proc.stdout + proc.stderr)[-2000:], flush=True)
        raise SystemExit(name + ' failed')

print('START vtable_audit_candidate.py', flush=True)
proc = subprocess.run([sys.executable, 'vtable_audit_candidate.py',
                       'run/RobloxQTSweepIR.exe', 'linkexp/qt.map',
                       'auto/sweep-ir-20261128/vtable-audit.json'],
                      cwd=H, capture_output=True, text=True)
(S / 'vtable-audit.log').write_text(proc.stdout + proc.stderr, encoding='utf-8')
print('DONE  vtable_audit_candidate.py rc=', proc.returncode, flush=True)
print(proc.stdout[-2000:], flush=True)
if proc.returncode:
    print(proc.stderr[-2000:], flush=True)
    raise SystemExit('vtable audit failed')

print('START render_dashboard.py', flush=True)
proc = subprocess.run([sys.executable, 'render_dashboard.py'], cwd=S, capture_output=True, text=True)
(S / 'render-dashboard.log').write_text(proc.stdout + proc.stderr, encoding='utf-8')
print('DONE  render_dashboard.py rc=', proc.returncode, flush=True)
if proc.returncode:
    print((proc.stdout + proc.stderr)[-2000:], flush=True)
    raise SystemExit('dashboard failed')
print('STATIC AUDITS COMPLETE', flush=True)
