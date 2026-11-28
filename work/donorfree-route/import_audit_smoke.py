import subprocess, time
from pathlib import Path
root=Path(__file__).resolve().parent
p=subprocess.Popen([str(root/'run'/'RobloxQTImportAudit.exe')],cwd=str(root/'run'),stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
try:
 time.sleep(15)
 result=p.poll()
 print('startup: '+('alive after 15 seconds' if result is None else 'exited '+str(result)),flush=True)
 if result is not None: raise SystemExit(1)
finally:
 if p.poll() is None:
  p.terminate();p.wait(timeout=10)
