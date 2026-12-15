"""Run the live site (banland.dev) with one command and keep it running.

    python rebuild/2008-06/wasm-client/live.py

Starts and supervises three children:
  web     serve.py 8795 work/wasm-client/stable-build      (site, uploads, tix, /mp/<port> proxy, on-demand game servers)
  mp      node mp_server.cjs --map crossroads  (port 8796, MP_BUILD=stable-build: the default multiplayer server)
  tunnel  cloudflared tunnel run banland        (C:/Users/<you>/.cloudflared/config.yml -> 127.0.0.1:8795)
A child that exits is restarted. A child is also restarted when its code or the deployed build changes (serve.py,
mp_server.cjs, script_compat.js, stable-build/roconstruct2008.wasm), so deploying = copying files into stable-build.
On start, stale copies of these same programs still holding 8795/8796 (or other banland tunnels) are stopped.
Ctrl+C stops everything. Logs: work/wasm-client/live-logs/<name>.log
"""
import os
import re
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
DIST = ROOT / 'work/wasm-client/stable-build'
LOGS = ROOT / 'work/wasm-client/live-logs'
CLOUDFLARED = ROOT / 'tools/cloudflared/cloudflared.exe'
NODE = 'node'

CHILDREN = {
    'web': {'cmd': [sys.executable, str(HERE / 'serve.py'), '8795', str(DIST)], 'port': 8795,
            'watch': [HERE / 'serve.py'], 'match': 'serve.py'},
    'mp': {'cmd': [NODE, str(HERE / 'mp_server.cjs'), '--map', 'crossroads'], 'port': 8796,
           'env': {'MP_BUILD': str(DIST)},
           'watch': [HERE / 'mp_server.cjs', HERE / 'script_compat.js', DIST / 'roconstruct2008.wasm'], 'match': 'mp_server.cjs'},
    'tunnel': {'cmd': [str(CLOUDFLARED), 'tunnel', 'run', 'banland'], 'port': None, 'watch': [], 'match': 'tunnel run banland'},
}


def processes():
    """-> [(pid, commandline)] of python/node/cloudflared processes (Windows CIM)."""
    ps = ("Get-CimInstance Win32_Process -Filter \"Name='python.exe' or Name='node.exe' or Name='cloudflared.exe'\" | "
          "ForEach-Object { \"$($_.ProcessId)`t$($_.CommandLine)\" }")
    out = subprocess.run(['powershell', '-NoProfile', '-Command', ps], capture_output=True, text=True).stdout
    return [(int(p), c) for p, _, c in (l.partition('\t') for l in out.splitlines()) if p.strip().isdigit()]


def listeners(port):
    out = subprocess.run(['netstat', '-ano', '-p', 'TCP'], capture_output=True, text=True).stdout
    return {int(m.group(1)) for m in re.finditer(rf'\S+:{port}\s+\S+\s+LISTENING\s+(\d+)', out)}


def clear_stale(me):
    """Stop old copies of our own children only: same program on our port, or another banland tunnel."""
    procs = dict(processes())
    for name, c in CHILDREN.items():
        pids = {p for p, cmd in procs.items() if c['match'] in (cmd or '')}
        if c['port']:
            pids &= listeners(c['port']) | {p for p in pids if c['match'] == 'serve.py' and f" {c['port']} " in f"{procs[p]} "}
        for pid in pids - {me}:
            print(f'[live] stopping stale {name} pid {pid}', flush=True)
            subprocess.run(['taskkill', '/F', '/T', '/PID', str(pid)], capture_output=True)
        if c['port'] and listeners(c['port']):
            print(f"[live] port {c['port']} is held by another program (pids {sorted(listeners(c['port']))}); {name} may fail", flush=True)


def mtimes(c):
    return [p.stat().st_mtime if p.exists() else 0 for p in c['watch']]


def stamp():
    """build.txt = hash of the deployed wasms (WebGL + WebGPU when present):
    index.html loads the engine files with ?v=<it> (one consistent build per
    page). Hashing only the WebGL wasm left the WebGPU ?v= URL unchanged
    across WebGPU-only deploys, so browsers served a stale JS glue against
    the new wasm (dynCall signature mismatch crashes)."""
    import hashlib
    h = hashlib.md5()
    any_ = False
    # Hash JS glue too: Emscripten glue can change across relinks with an
    # identical wasm (nondeterministic library ordering), and an unchanged
    # stamp would serve the stale glue immutably against the new wasm.
    for name in ('roconstruct2008.wasm', 'roconstruct2008_webgpu.wasm',
                 'roconstruct2008.js', 'roconstruct2008_webgpu.js'):
        w = DIST / name
        if w.is_file():
            h.update(w.read_bytes()); any_ = True
    if any_:
        (DIST / 'build.txt').write_text(h.hexdigest()[:12], encoding='ascii')


def start(name, c):
    LOGS.mkdir(parents=True, exist_ok=True)
    log = open(LOGS / f'{name}.log', 'a', encoding='utf-8', errors='replace')
    log.write(f'\n==== start {time.ctime()} ====\n'); log.flush()
    env = {**os.environ, **c.get('env', {})}
    c['proc'] = subprocess.Popen(c['cmd'], cwd=str(ROOT), env=env, stdout=log, stderr=subprocess.STDOUT,
                                 creationflags=getattr(subprocess, 'CREATE_NEW_PROCESS_GROUP', 0))
    c['seen'], c['started'] = mtimes(c), time.time()
    print(f'[live] {name} started (pid {c["proc"].pid})', flush=True)


def stop(name, c):
    p = c.get('proc')
    if p and p.poll() is None:
        subprocess.run(['taskkill', '/F', '/T', '/PID', str(p.pid)], capture_output=True)   # /T: serve.py's game servers too
        p.wait(10)


def main():
    if not CLOUDFLARED.is_file():
        sys.exit(f'cloudflared not found at {CLOUDFLARED}')
    clear_stale(os.getpid())
    stamp()
    for name, c in CHILDREN.items():
        start(name, c)
    try:
        while True:
            time.sleep(2)
            for name, c in CHILDREN.items():
                code = c['proc'].poll()
                if code is not None:
                    wait = 2 if time.time() - c['started'] > 30 else 15   # crash loop: back off
                    print(f'[live] {name} exited ({code}); restarting in {wait}s (log: {LOGS / (name + ".log")})', flush=True)
                    time.sleep(wait)
                    start(name, c)
                elif mtimes(c) != c['seen']:
                    time.sleep(3)   # let a copy finish
                    print(f'[live] {name}: code/build changed, restarting', flush=True)
                    stamp()
                    stop(name, c)
                    start(name, c)
    except KeyboardInterrupt:
        print('[live] stopping', flush=True)
        for name, c in CHILDREN.items():
            stop(name, c)


if __name__ == '__main__':
    main()
