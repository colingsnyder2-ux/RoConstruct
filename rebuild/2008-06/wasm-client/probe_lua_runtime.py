"""Compile the prepared Lua 5.1 runtime objects used by the DataModel link."""
import json
import os
from pathlib import Path
import subprocess
import sys

import build_cache
from prepare_lua import prepare

ROOT = Path(__file__).resolve().parents[3]
WASM = Path(__file__).resolve().parent
OUT = ROOT / 'work/wasm-client/datamodel-probe/lua-objects'
LUA = ROOT / 'work/wasm-client/lua-source'
BOOST = ROOT / 'tools/rbxgs/Client/boost_1_34_1/src'
SDK = ROOT / 'tools/emsdk'
manifest = json.loads((WASM / 'sources.json').read_text())
clean = '--clean' in sys.argv[1:]
prepare(ROOT, LUA)
OUT.mkdir(parents=True, exist_ok=True)
env = dict(os.environ, EMSDK=str(SDK), EM_CONFIG=str(SDK / '.emscripten'),
           EM_CACHE=str(ROOT / 'work/wasm-client/emscripten-cache'))
compiler = SDK / 'upstream/emscripten/em++.py'
toolchain = build_cache.fingerprint([SDK / 'upstream/bin/clang++.exe', compiler, SDK / '.emscripten'])
include_tree = build_cache.include_tree([LUA, BOOST])
failed = False

for name in manifest.get('lua_sources', []):
    source = LUA / name
    obj = OUT / (Path(name).stem + '.o')
    depfile = OUT / (Path(name).stem + '.d')
    receipt = OUT / (Path(name).stem + '.cache.json')
    command = [sys.executable, str(compiler), '-x', 'c++', '-std=c++11', '-O1',
               '-fexceptions', '-I' + str(LUA), '-I' + str(BOOST),
               # lmathlib math_random divides rand() by RAND_MAX; the browser rand() is the MSVC CRT one (15 bit, MsvcCrtRand.h).
               # Without this math.random() returned ~1e-5 and script-made Color3.new(math.random(), ...) was black.
               '-include', str(WASM / 'MsvcCrtRand.h')]
    cache_command = {'arguments': command + ['-c', str(source)],
                     'toolchain': toolchain, 'include_tree': include_tree}
    if not clean and build_cache.valid(receipt, cache_command, obj):
        print('CACHED ' + name, flush=True)
        continue
    result = subprocess.run(command + ['-MD', '-MF', str(depfile), '-MT', 'target',
                                        '-c', str(source), '-o', str(obj)],
                             env=env, capture_output=True, text=True, errors='replace')
    (OUT / (Path(name).stem + '.log')).write_text(result.stdout + result.stderr)
    if result.returncode:
        failed = True
        print('FAIL ' + name, flush=True)
    else:
        build_cache.record(receipt, cache_command, obj, depfile)
        print('PASS ' + name, flush=True)

raise SystemExit(1 if failed else 0)
