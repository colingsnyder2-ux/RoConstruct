"""smoke.py TAG [SECS] : play-solo crossroads on out/one-build/run/TAG.exe (same script as client_repl play solo), polls every 0.5 s
with client_repl.crash_dialog_present(pid) (every window of the pid). Prints SMOKE TAG ok|CRASH t=..|EXIT code, kills the client.
12-07: bd1.exe (quick link, never gated) crashed at 0.62 s for the owner."""
import subprocess, sys, time
from pathlib import Path
R = Path(__file__).resolve().parents[3]; sys.path.insert(0, str(R / 'work/donorfree-route'))
from client_repl import crash_dialog_present
t, secs = sys.argv[1], float(sys.argv[2]) if len(sys.argv) > 2 else 12
run = R / 'out/one-build/run'
s = "local p=game:GetService('Players'):CreateLocalPlayer(0); p:LoadCharacter(); game:GetService('RunService'):Run()"
p = subprocess.Popen([str(run / (t + '.exe')), str(R / 'out/one-build/extracted-zip-maps/map-2006m-crossroads__map.rbxl'), '-script', s], cwd=run)
t0 = time.time(); res = 'ok'
while time.time() - t0 < secs:
    if p.poll() is not None: res = 'EXIT %s t=%.1f' % (p.returncode, time.time() - t0); break
    if crash_dialog_present(p.pid): res = 'CRASH t=%.1f' % (time.time() - t0); break
    time.sleep(0.5)
print('SMOKE', t, res)
if p.poll() is None: p.kill()
