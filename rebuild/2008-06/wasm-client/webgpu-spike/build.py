#!/usr/bin/env python3
"""Build the WebGPU spike. Equivalent one-line em++ command (from repo root):

  $env:EMSDK = "$PWD/tools/emsdk"; $env:EM_CONFIG = "$PWD/tools/emsdk/.emscripten"
  python tools/emsdk/upstream/emscripten/em++.py \
    --use-port=emdawnwebgpu -O2 --shell-file=rebuild/2008-06/wasm-client/webgpu-spike/shell.html \
    rebuild/2008-06/wasm-client/webgpu-spike/main.cpp \
    -o rebuild/2008-06/wasm-client/webgpu-spike/out/index.html

Notes:
- `--use-port=emdawnwebgpu` (Dawn pkg v20260423) replaces removed `-sUSE_WEBGPU`;
  it requires C++ linking (em++.py). The port is already cached under
  tools/emsdk/upstream/emscripten/cache/ports/, so EM_CACHE is intentionally
  NOT overridden (overriding would re-download / miss the cached port).
- Run from repo root:  python rebuild/2008-06/wasm-client/webgpu-spike/build.py
"""
import os
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
# parents: [0]=wasm-client [1]=2008-06 [2]=rebuild [3]=repo root
ROOT = HERE.parents[3]
SDK = ROOT / "tools/emsdk"
OUT = HERE / "out"
OUT.mkdir(parents=True, exist_ok=True)

env = dict(os.environ, EMSDK=str(SDK), EM_CONFIG=str(SDK / ".emscripten"))
cmd = [
    sys.executable, str(SDK / "upstream/emscripten/em++.py"),
    "--use-port=emdawnwebgpu",
    "-O2",
    "--shell-file=" + str(HERE / "shell.html"),
    str(HERE / "main.cpp"),
    "-o", str(OUT / "index.html"),
]
print("+", " ".join(cmd), flush=True)
r = subprocess.run(cmd, env=env, cwd=str(ROOT))
if r.returncode:
    raise SystemExit(r.returncode)
for p in sorted(OUT.iterdir()):
    print(p.name, p.stat().st_size)
print("OK -> serve out/ :  python -m http.server 8765 --directory " + str(OUT))
