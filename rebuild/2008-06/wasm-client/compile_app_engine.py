"""Mass-compile the 179 real Roblox engine .cpp files in tools/rbxgs/Client/App/
to WebAssembly and archive them into work/wasm-client/datamodel-probe/libAppEngineFallback.a.

Linked AFTER rebuild/2008-06/native-classes/*.o so recovered 2008 native units
always take precedence, while unresolved engine symbols (tools, physics, humanoids,
joints, spatial hash) pull real Roblox C++ implementations from the archive."""
import concurrent.futures
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[3]
HERE = Path(__file__).resolve().parent
SDK = ROOT / 'tools/emsdk'
APP = ROOT / 'tools/rbxgs/Client/App'
PROBE_OUT = ROOT / 'work/wasm-client/datamodel-probe'
OUT_DIR = PROBE_OUT / 'app-engine'
ARCHIVE = PROBE_OUT / 'libAppEngineFallback.a'

ENV = dict(os.environ, EMSDK=str(SDK), EM_CONFIG=str(SDK / '.emscripten'),
           EM_CACHE=str(ROOT / 'work/wasm-client/emscripten-cache'))

NATIVE = PROBE_OUT / 'native-include'
G3D = PROBE_OUT / 'g3d-include'
GL = PROBE_OUT / 'gl-include'

BASE_FLAGS = [
    sys.executable, str(SDK / 'upstream/emscripten/em++.py'),
    '-std=c++11', '-O1', '-ffunction-sections', '-fdata-sections',
    '-fexceptions', '-fms-extensions', '-D__forceinline=inline',
    '-DNDEBUG', '-DNO_SSE', '-DBOOST_HAS_THREADS', '-DBOOST_HAS_PTHREADS',
    '-DHOST_ENDIAN_IS_LITTLE', '-DLITTLE_ENDIAN', '-ferror-limit=10',
    '-include', 'cstdlib', '-include', 'cmath',
    '-include', str(HERE / 'browser_types.h'),
    '-include', str(PROBE_OUT / 'browser-include' / 'gl4es_routing.h'),
    *('-I' + str(p) for p in (
        NATIVE / 'kernel-stages', NATIVE / 'engine-world', NATIVE, G3D, GL,
        NATIVE / 'datamodel-2008', NATIVE / 'uievent-native',
        ROOT / 'rebuild/2008-06/wasm-castle/compat',
        ROOT / 'tools/rbxgs/Client/Rendering/AppDraw/include',
        ROOT / 'tools/rbxgs/Client/Rendering/RenderLib/include',
        ROOT / 'tools/rbxgs/Client/RbxView',
        ROOT / 'tools/rbxgs/Client/RbxView/include',
        ROOT / 'tools/rbxgs/Client/RbxViewBase',
        ROOT / 'tools/rbxgs/Client/RbxGraphics/include',
        ROOT / 'tools/rbxgs/Client/App/include',
        ROOT / 'tools/rbxgs/Client/App/lua-5.1.1/src',
        ROOT / 'tools/rbxgs/Client/Network/raknet30/Source',
        ROOT / 'tools/rbxgs/Client/Rendering/SDL-1.2.6/include',
        ROOT / 'tools/libs/ogre-1.4.5/ogrenew/OgreMain/include',
        PROBE_OUT / 'boost-overlay',
        ROOT / 'tools/rbxgs/Client/boost_1_34_1/src',
        PROBE_OUT / 'browser-include',
        HERE / 'browser-mfc',
    )),
]


def compile_one(src: Path):
    rel = src.relative_to(ROOT / 'tools/rbxgs/Client').as_posix()
    stem = rel.replace('/', '__').rsplit('.', 1)[0]
    obj = OUT_DIR / (stem + '.o')
    log = OUT_DIR / (stem + '.log')
    if obj.is_file() and obj.stat().st_mtime >= src.stat().st_mtime:
        return rel, True, True
    cmd = [*BASE_FLAGS, '-c', str(src), '-o', str(obj)]
    r = subprocess.run(cmd, env=ENV, capture_output=True, text=True, errors='replace')
    log.write_text(r.stdout + r.stderr, encoding='utf-8')
    if r.returncode != 0 and obj.is_file():
        obj.unlink()
    return rel, r.returncode == 0, False


def main() -> int:
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    cpps = [p for p in sorted(APP.rglob('*.cpp'))
            if not p.name.startswith('roc_') and 'lua-5.1' not in p.parts]
    for extra_dir in (
        ROOT / 'tools/rbxgs/Client/RbxView',
        ROOT / 'tools/rbxgs/Client/Rendering/AppDraw',
        ROOT / 'tools/rbxgs/Client/Rendering/RenderLib',
    ):
        if extra_dir.is_dir():
            cpps.extend(p for p in sorted(extra_dir.rglob('*.cpp')) if not p.name.startswith('roc_'))
    jobs = min(12, os.cpu_count() or 4)
    print(f'Mass-compiling {len(cpps)} Roblox App engine .cpp files ({jobs} workers)...', flush=True)
    passed, failed, cached = [], [], 0
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as ex:
        for rel, ok, was_cached in ex.map(compile_one, cpps):
            if ok:
                passed.append(rel)
                if was_cached:
                    cached += 1
            else:
                failed.append(rel)
    objs = sorted(OUT_DIR.glob('*.o'))
    if ARCHIVE.is_file():
        ARCHIVE.unlink()
    if objs:
        ar = subprocess.run([str(SDK / 'upstream/bin/llvm-ar.exe'), 'rcs', str(ARCHIVE),
                             *(str(o) for o in objs)], capture_output=True, text=True)
        if ar.returncode != 0:
            print('llvm-ar failed:', ar.stderr[:400])
            return ar.returncode
    print(f'App engine mass-compile: {len(passed)}/{len(cpps)} PASS ({cached} cached), {len(failed)} failed -> {ARCHIVE.name} ({len(objs)} members)', flush=True)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
