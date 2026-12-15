"""Build recovered 2008 Name and test internment across browser workers."""
import os
from pathlib import Path
import subprocess
import sys

root = Path(__file__).resolve().parents[3]
here = Path(__file__).resolve().parent
sdk = root / 'tools/emsdk'
boost = root / 'tools/rbxgs/Client/boost_1_34_1'
output = root / 'work/wasm-client/datamodel-probe/name-browser-smoke.js'
output.parent.mkdir(parents=True, exist_ok=True)
env = dict(os.environ, EMSDK=str(sdk), EM_CONFIG=str(sdk / '.emscripten'),
           EM_CACHE=str(root / 'work/wasm-client/emscripten-cache'),
           WASM_SMOKE_JS=str(output), WASM_SMOKE_PASS='NAME_INTERNING_PASS')
subprocess.run([sys.executable, str(here / 'probe_datamodel.py'), 'FamA_NameDeclare_00553f90.cpp'], check=True)
sources = [root / 'rebuild/2008-06/native-classes/FamA_NameDeclare_00553f90.cpp', here / 'test_name.cpp']
sources += [boost / 'libs/thread/src' / n for n in ('once.cpp', 'mutex.cpp', 'exceptions.cpp')]
subprocess.run([sys.executable, str(sdk / 'upstream/emscripten/em++.py'),
                *map(str, sources), '-I' + str(root / 'rebuild/2008-06/native-headers'),
                '-I' + str(root / 'work/wasm-client/datamodel-probe/boost-overlay'),
                '-I' + str(boost / 'src'), '-std=c++11', '-fexceptions',
                '-DBOOST_HAS_THREADS', '-DBOOST_HAS_PTHREADS', '-pthread',
                '-sPTHREAD_POOL_SIZE=2', '-sPROXY_TO_PTHREAD=1', '-sENVIRONMENT=web,worker',
                '-sSINGLE_FILE=1', '-o', str(output)], env=env, check=True)
subprocess.run(['node', str(here / 'tls_browser_smoke.cjs')], env=env, check=True)
