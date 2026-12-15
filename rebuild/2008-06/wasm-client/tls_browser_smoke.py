"""Compile and test the browser TLS adapter in an isolated Edge worker."""
import os
from pathlib import Path
import subprocess
import sys

root = Path(__file__).resolve().parents[3]
here = Path(__file__).resolve().parent
sdk = root / 'tools/emsdk'
output = root / 'work/wasm-client/datamodel-probe/tls-browser-smoke.js'
output.parent.mkdir(parents=True, exist_ok=True)
env = dict(os.environ, EMSDK=str(sdk), EM_CONFIG=str(sdk / '.emscripten'),
           EM_CACHE=str(root / 'work/wasm-client/emscripten-cache'))
subprocess.run([sys.executable, str(sdk / 'upstream/emscripten/em++.py'),
                str(here / 'browser_tls.cpp'), str(here / 'test_tls.cpp'),
                '-pthread', '-sPTHREAD_POOL_SIZE=2', '-sPROXY_TO_PTHREAD=1', '-sENVIRONMENT=web,worker',
                '-sSINGLE_FILE=1', '-o', str(output)], env=env, check=True)
subprocess.run(['node', str(here / 'tls_browser_smoke.cjs')], check=True)
