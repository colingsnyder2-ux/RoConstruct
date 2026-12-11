"""Create the recovered 2008 DataModel inside Edge Wasm.

Builds a module from the same objects as the strict link probe plus a browser
entry point (DataModelSmokeEntry.cpp), loads it as a single-file module and waits
for the entry to report whether DataModel::createDataModel(false) returned a
model.
"""
import json
import os
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[3]
HERE = Path(__file__).resolve().parent
OUT = ROOT / 'work/wasm-client/datamodel-probe'
SDK = ROOT / 'tools/emsdk'

subprocess.run([sys.executable, str(HERE / 'probe_datamodel.py'), 'DataModelSmokeEntry.cpp'], check=True)
manifest = json.loads((HERE / 'sources.json').read_text())
objects = [(OUT / (Path(name).stem + '.o')).as_posix()
           for key in ('sources', 'recovered_wasm_sources', 'boost_thread_sources', 'boost_signals_sources', 'browser_sources', 'source_reuse_sources', 'smoke_sources')
           for name in manifest[key]]
objects += [(OUT / 'lua-objects' / (Path(name).stem + '.o')).as_posix()
            for name in manifest['lua_sources']]
output = OUT / 'datamodel-browser.js'
response = OUT / 'datamodel-browser.rsp'
link_args = [*objects, '-fexceptions', '-sMODULARIZE=1', '-sEXPORT_NAME=createDataModelModule',
             '-sSINGLE_FILE=1', '-sENVIRONMENT=web,worker', '-sEXIT_RUNTIME=0',
             '-sALLOW_MEMORY_GROWTH=1', '-Wl,--gc-sections', '-Wl,--error-limit=0',
             '-o', output.as_posix()]
response.write_text('\n'.join(link_args) + '\n', encoding='utf-8')
env = dict(os.environ, EMSDK=str(SDK), EM_CONFIG=str(SDK / '.emscripten'),
           EM_CACHE=str(ROOT / 'work/wasm-client/emscripten-cache'),
           WASM_SMOKE_JS=str(output), WASM_SMOKE_PASS='DATAMODEL_CREATE_PASS')
linked = subprocess.run([sys.executable, str(SDK / 'upstream/emscripten/em++.py'),
                         '@' + response.relative_to(ROOT).as_posix()], env=env, cwd=str(ROOT),
                        capture_output=True, text=True, errors='replace')
link_log = OUT / 'datamodel-browser-link.log'
link_log.write_text(linked.stdout + linked.stderr, encoding='utf-8')
if linked.returncode:
    text = link_log.read_text(errors='replace')
    undefined = set(re.findall(r'undefined symbol: (.+)', text))
    duplicates = len(re.findall(r'duplicate symbol:', text))
    raise SystemExit(f'DataModel browser link failed: {len(undefined)} undefined, '
                     f'{duplicates} duplicates; see {link_log}')
subprocess.run(['node', str(HERE / 'datamodel_smoke.cjs')], env=env, check=True)
