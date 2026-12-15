#!/usr/bin/env python3
"""T5 step 1: prepare the WebGPU engine link inputs.

  * compile glwgpu.cpp + t5_gl4es_shim.cpp for the browser toolchain
    (emdawnwebgpu port, -msimd128 to match the engine objects)
  * recompile BrowserGL4ESSupport.cpp with -DGLW_WEBGPU using the exact
    OGRE_FLAGS of build_gl4es_ogre.py, and replace that object in a COPY of
    libOgreGLVanilla.a (the original archive is untouched)

Outputs into T5OUT (default: %TEMP%/opencode/t5):
  glwgpu.o, t5_gl4es_shim.o, libOgreGLVanilla_webgpu.a
"""
import os, subprocess, sys, shutil
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(HERE.parent))     # rebuild/2008-06/wasm-client
import build_gl4es_ogre as b             # flags/env only; no builds run on import

OUT = Path(os.environ.get("T5OUT", Path(os.environ.get("TEMP", "/tmp")) / "opencode/t5"))
OUT.mkdir(parents=True, exist_ok=True)
SDK = ROOT / "tools/emsdk"
ENV = dict(os.environ, EMSDK=str(SDK), EM_CONFIG=str(SDK / ".emscripten"))
EMXX = SDK / "upstream/emscripten/em++.py"


def run(cmd, env=ENV):
    r = subprocess.run(cmd, env=env, text=True, capture_output=True)
    if r.returncode:
        print("FAILED:", " ".join(str(c) for c in cmd[:6]), "...")
        print(r.stdout[-3000:]); print(r.stderr[-6000:])
        raise SystemExit(r.returncode)
    return r


# 1. translator + shim (plain GL subset TUs: no gl4es GL header, no MANGLE)
plain = [sys.executable, str(EMXX), "--use-port=emdawnwebgpu", "-O2", "-msimd128",
         "-std=c++17", "-I" + str(HERE)]
run(plain + ["-c", str(HERE / "glwgpu.cpp"), "-o", str(OUT / "glwgpu.o")])
run(plain + ["-c", str(HERE / "t5_gl4es_shim.cpp"), "-o", str(OUT / "t5_gl4es_shim.o")])

# 2. BrowserGL4ESSupport with the WebGPU backend switch (same OGRE_FLAGS).
# The object MUST carry the archive's member name or `ar r` adds a second copy
# and the stale WebGL object keeps winning for symbols like initialize_gl4es.
src = b.HERE / "BrowserGL4ESSupport.cpp"
obj = OUT / (src.parent.name + "_" + src.stem + ".o")
flags = b.OGRE_FLAGS + ["-DGLW_WEBGPU", "-I" + str(HERE)]
run([sys.executable, str(b.EMXX), *flags, "-c", str(src), "-o", str(obj)], env=b.env)

# 3. patched copy of the Ogre GL archive (original untouched)
lib = OUT / "libOgreGLVanilla_webgpu.a"
shutil.copyfile(b.OUT / "libOgreGLVanilla.a", lib)
run([sys.executable, str(b.EMAR), "r", str(lib), str(obj)], env=b.env)
print("OK", *[f"{p.name} {p.stat().st_size}" for p in (OUT / "glwgpu.o", OUT / "t5_gl4es_shim.o", lib)], sep="\n  ")
