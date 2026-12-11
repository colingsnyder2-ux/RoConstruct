"""Compile the browser TLS adapter and test separate Wasm worker values in Node."""
import os
from pathlib import Path
import subprocess
import sys

root = Path(__file__).resolve().parents[3]
here = Path(__file__).resolve().parent
sdk = root / 'tools/emsdk'
output = root / 'work/wasm-client/datamodel-probe/test-tls-threaded.js'
output.parent.mkdir(parents=True, exist_ok=True)
env = dict(os.environ, EMSDK=str(sdk), EM_CONFIG=str(sdk / '.emscripten'),
           EM_CACHE=str(root / 'work/wasm-client/emscripten-cache'))
subprocess.run([sys.executable, str(sdk / 'upstream/emscripten/em++.py'),
                str(here / 'browser_tls.cpp'), str(here / 'test_tls.cpp'),
                '-pthread', '-sPTHREAD_POOL_SIZE=1', '-sENVIRONMENT=node',
                '-sSINGLE_FILE=1', '-o', str(output)], env=env, check=True)
subprocess.run(['node', str(output)], check=True)
print('Wasm TLS worker isolation: PASS')
