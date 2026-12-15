"""Compile and browser-test the synchronous 2008 insertion prompt adapter."""
import os
from pathlib import Path
import subprocess
import sys

root = Path(__file__).resolve().parents[3]
here = Path(__file__).resolve().parent
sdk = root / 'tools/emsdk'
output = root / 'work/wasm-client/datamodel-probe/dialog-smoke.js'
output.parent.mkdir(parents=True, exist_ok=True)
env = dict(os.environ, EMSDK=str(sdk), EM_CONFIG=str(sdk / '.emscripten'),
           EM_CACHE=str(root / 'work/wasm-client/emscripten-cache'))
subprocess.run([sys.executable, str(sdk / 'upstream/emscripten/em++.py'),
                str(here / 'browser_dialog.cpp'), str(here / 'dialog_smoke.cpp'),
                '--no-entry', '-sSINGLE_FILE=1', '-o', str(output)], env=env, check=True)
subprocess.run(['node', str(here / 'dialog_smoke.cjs')], check=True)
