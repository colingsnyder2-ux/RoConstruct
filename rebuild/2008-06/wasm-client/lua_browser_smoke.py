"""Build the project's Lua 5.1.4 C++ module and execute scripts in Edge Wasm."""
import os
from pathlib import Path
import subprocess
import sys
from prepare_lua import prepare

root = Path(__file__).resolve().parents[3]
here = Path(__file__).resolve().parent
sdk = root / 'tools/emsdk'
lua = root / 'work/wasm-client/lua-source'
prepare(root, lua)
output = root / 'work/wasm-client/datamodel-probe/lua-browser-smoke.js'
output.parent.mkdir(parents=True, exist_ok=True)
env = dict(os.environ, EMSDK=str(sdk), EM_CONFIG=str(sdk / '.emscripten'),
           EM_CACHE=str(root / 'work/wasm-client/emscripten-cache'),
           WASM_SMOKE_JS=str(output), WASM_SMOKE_PASS='LUA_514_EXECUTION_PASS')
sources = sorted(p for p in lua.glob('*.c') if p.name not in ('lua.c', 'luac.c', 'print.c'))
subprocess.run([sys.executable, str(sdk / 'upstream/emscripten/em++.py'),
                '-x', 'c++', *map(str, sources), str(here / 'test_lua.cpp'),
                '-I' + str(lua), '-I' + str(root / 'tools/rbxgs/Client/boost_1_34_1/src'),
                '-std=c++11', '-fexceptions', '-sENVIRONMENT=web,worker',
                '-sSINGLE_FILE=1', '-o', str(output)], env=env, check=True)
subprocess.run(['node', str(here / 'tls_browser_smoke.cjs')], env=env, check=True)
