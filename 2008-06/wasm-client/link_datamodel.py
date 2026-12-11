"""Rebuild and strictly link the recovered DataModel creation path to Wasm."""
import json
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[3]
HERE = Path(__file__).resolve().parent
OUT = ROOT / 'work/wasm-client/datamodel-probe'
SDK = ROOT / 'tools/emsdk'

arguments = sys.argv[1:]
skip_probe = '--skip-probe' in arguments
exploratory = '--exploratory' in arguments
allow_multiple = '--allow-multiple-definition' in arguments or exploratory
allow_undefined = exploratory
all_native_classes = '--all-native-classes' in arguments
clean_tree = '--clean-tree' in arguments
native_profile = '--native-profile' in arguments
allow_compile_failures = '--allow-compile-failures' in arguments or clean_tree
if clean_tree:
    all_native_classes = True
jobs = None
if '--jobs' in arguments:
    index = arguments.index('--jobs')
    try:
        jobs = int(arguments[index + 1])
    except (IndexError, ValueError):
        raise SystemExit('--jobs requires a positive integer')
    if jobs < 1:
        raise SystemExit('--jobs requires a positive integer')
    del arguments[index:index + 2]
arguments = [arg for arg in arguments if arg != '--skip-probe']
arguments = [arg for arg in arguments if arg != '--allow-multiple-definition']
arguments = [arg for arg in arguments if arg != '--exploratory']
arguments = [arg for arg in arguments if arg not in ('--all-native-classes', '--clean-tree', '--allow-compile-failures')]
arguments = [arg for arg in arguments if arg != '--native-profile']
if allow_compile_failures and not all_native_classes:
    raise SystemExit('--allow-compile-failures requires --all-native-classes')
if all_native_classes and jobs is None:
    jobs = min(8, os.cpu_count() or 1)
if arguments not in ([], ['--clean']):
    raise SystemExit('Usage: link_datamodel.py [--clean] [--skip-probe] [--jobs N] [--native-profile] [--all-native-classes] [--clean-tree] [--allow-compile-failures] [--allow-multiple-definition] [--exploratory]')
tag = '-clean-tree' if clean_tree else ('-all-native' if all_native_classes else '')
output = OUT / ('datamodel-link' + tag + ('-exploratory.js' if exploratory else '.js'))
output.unlink(missing_ok=True)
output.with_suffix('.wasm').unlink(missing_ok=True)
if not skip_probe:
    probe = 'probe_datamodel.py' if jobs is None else 'probe_datamodel_parallel.py'
    probe_args = arguments if jobs is None else ['--jobs', str(jobs), *arguments]
    if native_profile and not all_native_classes:
        probe_args.append('--native-profile')
    if all_native_classes:
        probe_args.append('--all-native-classes')
    result = subprocess.run([sys.executable, str(HERE / probe), *probe_args], check=False)
    if result.returncode and not allow_compile_failures:
        raise SystemExit(result.returncode)
    subprocess.run([sys.executable, str(HERE / 'probe_lua_runtime.py'), *arguments], check=True)
manifest = json.loads((HERE / 'sources.json').read_text())
sources = manifest['sources'] + manifest.get('recovered_wasm_sources', []) + manifest['boost_thread_sources'] + manifest['boost_signals_sources'] + manifest['browser_sources'] + manifest.get('source_reuse_sources', []) + manifest.get('client_source_sources', [])
if all_native_classes:
    import re
    native_classes = ROOT / 'rebuild/2008-06/native-classes'
    skip_prefixes = ('AutoRecover_', 'NetRecover_', 'StaticInit', '_tmp_') if clean_tree else ()
    def is_fragment(name):
        return clean_tree and (name.startswith(skip_prefixes) or bool(re.match(r'^X\d+_', name)))
    if clean_tree:
        # Browser replacements come first so they override Win32/Linux native bodies under --allow-multiple-definition.
        browser_first = list(manifest['browser_sources'])
        rest = [s for s in sources if s not in browser_first and not is_fragment(s)]
        sources = browser_first + rest
    sources = list(dict.fromkeys(sources + sorted(
        path.name for path in native_classes.glob('*.cpp')
        if not is_fragment(path.name))))
objects = [(OUT / (Path(name).stem + '.o')).resolve().as_posix() for name in sources]
objects += [(OUT / 'lua-objects' / (Path(name).stem + '.o')).resolve().as_posix()
            for name in manifest.get('lua_sources', [])]
if allow_compile_failures:
    missing = [name for name in objects if not Path(name).is_file()]
    objects = [name for name in objects if Path(name).is_file()]
    print(f'Partial strict link: skipping {len(missing)} source objects without Wasm output')
output_arg = output.relative_to(ROOT).as_posix()
env = dict(os.environ, EMSDK=str(SDK), EM_CONFIG=str(SDK / '.emscripten'),
           EM_CACHE=str(ROOT / 'work/wasm-client/emscripten-cache'))
link_args = [*objects, '-fexceptions', '--no-entry', '-Wl,--gc-sections',
             '-Wl,--export=_ZN3RBX9DataModel15createDataModelEb', '-Wl,--error-limit=0',
             '-sERROR_ON_UNDEFINED_SYMBOLS=' + ('0' if allow_undefined else '1'), '-o', output_arg]
if allow_multiple:
    link_args.insert(link_args.index('-o'), '-Wl,--allow-multiple-definition')
if exploratory:
    link_args.insert(link_args.index('-o'), '-Wl,--allow-undefined')
    link_args.insert(link_args.index('-o'), '-sALLOW_MEMORY_GROWTH=1')
    link_args.insert(link_args.index('-o'), '--profiling-funcs')
response = OUT / ('link-inputs' + tag + '.rsp')
response.write_text('\n'.join(link_args) + '\n', encoding='utf-8')
command = [sys.executable, str(SDK / 'upstream/emscripten/em++.py'),
           '@' + response.relative_to(ROOT).as_posix()]
result = subprocess.run(command, env=env, capture_output=True, text=True, cwd=str(ROOT))
log = OUT / ('link' + tag + ('-exploratory.log' if exploratory else '.log'))
log.write_text(result.stdout + result.stderr, encoding='utf-8')
print(('FAIL' if result.returncode else 'PASS') + (' exploratory' if exploratory else '') +
      ' DataModel link: ' + str(log))
raise SystemExit(result.returncode)
