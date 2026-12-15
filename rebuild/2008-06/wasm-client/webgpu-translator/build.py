#!/usr/bin/env python3
"""Build the T1 translator gate. Equivalent one-line em++ command (repo root):

  $env:EMSDK = "$PWD/tools/emsdk"; $env:EM_CONFIG = "$PWD/tools/emsdk/.emscripten"
  python tools/emsdk/upstream/emscripten/em++.py --use-port=emdawnwebgpu -O2 \
    --shell-file=rebuild/2008-06/wasm-client/webgpu-translator/shell.html \
    rebuild/2008-06/wasm-client/webgpu-translator/main.cpp \
    rebuild/2008-06/wasm-client/webgpu-translator/glwgpu.cpp \
    -o rebuild/2008-06/wasm-client/webgpu-translator/out/index.html

Run: python rebuild/2008-06/wasm-client/webgpu-translator/build.py
"""
import os, subprocess, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
SDK = ROOT / "tools/emsdk"
OUT = HERE / "out"; OUT.mkdir(parents=True, exist_ok=True)
env = dict(os.environ, EMSDK=str(SDK), EM_CONFIG=str(SDK / ".emscripten"))
MODE = sys.argv[1] if len(sys.argv) > 1 else "t1"
if MODE == "t2":
    OUT = HERE / "out2"; OUT.mkdir(parents=True, exist_ok=True)
    MAIN = "t2main.cpp"
elif MODE == "t3":
    OUT = HERE / "out3"; OUT.mkdir(parents=True, exist_ok=True)
    MAIN = "t3main.cpp"
else:
    MAIN = "main.cpp"
cmd = [sys.executable, str(SDK / "upstream/emscripten/em++.py"),
       "--use-port=emdawnwebgpu", "-O2",
       "--shell-file=" + str(HERE / "shell.html"),
       str(HERE / MAIN), str(HERE / "glwgpu.cpp"),
       "-o", str(OUT / "index.html")]
if MODE == "t3":
    # glReadPixels must be synchronous; in a browser the map callback can only
    # run if we yield to the event loop, which needs Asyncify (emscripten_sleep).
    cmd[4:4] = ["-sASYNCIFY", "-DGLW_READBACK_YIELD=1"]
print("+", " ".join(cmd), flush=True)
r = subprocess.run(cmd, env=env, cwd=str(ROOT))
if r.returncode: raise SystemExit(r.returncode)
for p in sorted(OUT.iterdir()): print(p.name, p.stat().st_size)
print("OK -> serve out/ :  python -m http.server 8765 --directory " + str(OUT))
