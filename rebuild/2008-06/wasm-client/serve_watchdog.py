"""External watchdog for the Banland web server AND game servers.

Targets (restarted detached with their original command lines on failure):
  web8795    serve.py                       http://127.0.0.1:8795/
  game8796   mp_server.cjs crossroads       http://127.0.0.1:8796/players
  game18796  mp_server.cjs crossroads       http://127.0.0.1:18796/players
  game8900   mp_server.cjs longest-obby     http://127.0.0.1:8900/players

Each target is probed every ``interval`` s; after ``failures`` consecutive
failures the listener on its port is killed and the process relaunched.
serve.py-spawned pool servers (8900-8915) are restarted by serve.py itself
on the next join; this watchdog covers the web origin and the standalone
game servers whose absence leaves the default page stuck on loading.
Run:  python serve_watchdog.py
Stop: kill the pid in work/serve-watchdog.pid.
"""
import json
import os
import shutil
import subprocess
import sys
import time
import urllib.request
from datetime import datetime
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
DIST = ROOT / 'work/wasm-client/stable-build'
INTERVAL = 15
FAILURES = 2
LOG = ROOT / 'work/serve-watchdog.log'
PIDFILE = ROOT / 'work/serve-watchdog.pid'
NODE = shutil.which('node') or 'node'

TARGETS = [
    dict(name='web8795', port=8795, health='http://127.0.0.1:8795/', expect=None,
         cmd=[sys.executable, str(HERE / 'serve.py'), '8795', str(DIST)]),
    dict(name='game8796', port=8796, health='http://127.0.0.1:8796/players', expect='"place"',
         cmd=[NODE, str(HERE / 'mp_server.cjs'), '--map', 'crossroads', '--port', '8796',
              '--game-port', '53640', '--debug-pos']),
    dict(name='game18796', port=18796, health='http://127.0.0.1:18796/players', expect='"place"',
         cmd=[NODE, str(HERE / 'mp_server.cjs'), '--map', 'crossroads', '--port', '18796',
              '--game-port', '53640', '--debug-pos']),
    dict(name='game8900', port=8900, health='http://127.0.0.1:8900/players', expect='"place"',
         cmd=[NODE, str(HERE / 'mp_server.cjs'), '--map', 'games/2009/asimo3089_-_The_Longest_Obby.rbxl',
              '--port', '8900']),
]


def log(msg):
    line = f"[{datetime.now().isoformat(timespec='seconds')}] {msg}"
    print(line, flush=True)
    try:
        LOG.parent.mkdir(parents=True, exist_ok=True)
        with LOG.open('a', encoding='utf-8') as f:
            f.write(line + '\n')
    except Exception:
        pass


def healthy(t):
    try:
        with urllib.request.urlopen(t['health'], timeout=5) as r:
            if r.status != 200:
                return False
            if t['expect']:
                return t['expect'] in r.read().decode('utf-8', 'replace')
            return True
    except Exception:
        return False


def port_pids(port):
    try:
        out = subprocess.run(
            ['powershell', '-NoProfile', '-Command',
             f"(Get-NetTCPConnection -LocalPort {port} -State Listen -ErrorAction SilentlyContinue).OwningProcess | Sort-Object -Unique"],
            capture_output=True, text=True, timeout=20)
        return [int(x) for x in out.stdout.split() if x.strip().isdigit()]
    except Exception:
        return []


def restart(t):
    for pid in port_pids(t['port']):
        log(f"{t['name']}: killing pid {pid} on port {t['port']}")
        subprocess.run(['taskkill', '/F', '/PID', str(pid)], capture_output=True)
    time.sleep(1)
    LOG.parent.mkdir(parents=True, exist_ok=True)
    log_file = LOG.parent / f"{t['name']}-stdout.log"
    out = open(log_file, 'ab')
    flags = subprocess.DETACHED_PROCESS | subprocess.CREATE_NEW_PROCESS_GROUP
    # mp_server.cjs loads its engine from MP_BUILD (default: work/wasm-client/browser-build, an old engine);
    # game servers must run the engine web8795 serves (12-13: mp drops traced to this mismatch).
    env = dict(os.environ, MP_BUILD=str(DIST)) if any('mp_server' in c for c in t['cmd']) else None
    p = subprocess.Popen(t['cmd'], cwd=str(ROOT), stdout=out, stderr=subprocess.STDOUT, env=env,
                         stdin=subprocess.DEVNULL, creationflags=flags, close_fds=True)
    log(f"{t['name']}: restarted pid={p.pid} cmd={' '.join(t['cmd'])}")
    return p.pid


def main():
    PIDFILE.parent.mkdir(parents=True, exist_ok=True)
    PIDFILE.write_text(str(os.getpid()))
    log(f'watchdog v2 start pid={os.getpid()} targets={[t["name"] for t in TARGETS]}')
    fails = {t['name']: 0 for t in TARGETS}
    while True:
        for t in TARGETS:
            if healthy(t):
                if fails[t['name']]:
                    log(f"{t['name']}: recovered after {fails[t['name']]} failed check(s)")
                fails[t['name']] = 0
            else:
                fails[t['name']] += 1
                log(f"{t['name']}: health check failed ({fails[t['name']]}/{FAILURES}) {t['health']}")
                if fails[t['name']] >= FAILURES:
                    try:
                        restart(t)
                    except Exception as e:
                        log(f"{t['name']}: restart failed: {e}")
                    fails[t['name']] = 0
                    time.sleep(3)
        time.sleep(INTERVAL)


if __name__ == '__main__':
    main()
