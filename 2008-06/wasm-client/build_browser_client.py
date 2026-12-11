"""One-command build for the 2008 Roblox WebAssembly browser client.

Automatically links all compiled recovered native-classes/*.cpp (excluding
isolated matching fragments) with browser subsystem replacements first, so
updates to the native C++ client flow into Wasm without editing file lists.

Usage:
  python rebuild/2008-06/wasm-client/build_browser_client.py            # fast relink + browser compat recompile
  python rebuild/2008-06/wasm-client/build_browser_client.py --rebuild  # DISABLED 2026-12-08 (broke the engine link)
"""
import argparse
import json
import time
import hashlib
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[3]
HERE = Path(__file__).resolve().parent
PROBE_OUT = ROOT / 'work/wasm-client/datamodel-probe'
DIST = Path(os.environ['ROC_DIST']) if os.environ.get('ROC_DIST') else ROOT / 'work/wasm-client/browser-build'   # ROC_DIST: build into a private copy
ORIGINAL_CONTENT = Path.home() / 'OneDrive/Desktop/June 22 (0.3.809.0)/content'


def stage_content():
    """The 0.3.809.0 install's own content folder (fonts\\safechat.xml, HUD textures, sounds, sky) with the
    packaged p6 Content files laid over it, mounted at /content as the client's content directory."""
    staged = ROOT / 'work/wasm-client/content-stage'
    shutil.rmtree(staged, ignore_errors=True)
    if ORIGINAL_CONTENT.is_dir():
        shutil.copytree(ORIGINAL_CONTENT, staged)
    shutil.copytree(ROOT / 'rebuild/2008-06/out/p6/Content', staged, dirs_exist_ok=True)
    return staged
SDK = ROOT / 'tools/emsdk'

FRAGMENT_PREFIXES = ('AutoRecover_', 'NetRecover_', 'StaticInit', '_tmp_')
FRAGMENT_RE = re.compile(r'^X\d+_')

DEFAULT_MAPS = [
    ('balance.rbxl', 'Balance (2008)', 'clients/extracted-zip-maps/map-2008e-balance__map.rbxl'),
    ('sfoth1.rbxl', 'Sword Fight on the Heights (2008)', 'clients/extracted-zip-maps/map-2008e-sword-fight-on-the-heights-original__map.rbxl'),
    ('happy-home.rbxl', 'Happy Home in Robloxia (2008)', 'clients/extracted-zip-maps/map-2008m-happy-home-in-robloxia__map.rbxl'),
    ('crossroads.rbxl', 'Crossroads (2008)', 'clients/extracted-zip-maps/map-2008m-crossroads__map.rbxl'),
]


def is_fragment(name: str) -> bool:
    return name.startswith(FRAGMENT_PREFIXES) or bool(FRAGMENT_RE.match(name))


def main() -> int:
    parser = argparse.ArgumentParser(description='Build 2008 Roblox WebAssembly browser client.')
    parser.add_argument('--rebuild', action='store_true',
                        help='DISABLED (2026-12-08): recompiling every native-classes unit broke the engine link.')
    parser.add_argument('--jobs', type=int, default=min(12, os.cpu_count() or 4),
                        help='Parallel compile workers for --rebuild.')
    parser.add_argument('--prepare', action='store_true',
                        help='Regenerate browser compat headers before compiling.')
    parser.add_argument('--fast', action='store_true',
                        help='Iteration link: -O1 (skips the slow -O2 wasm-opt passes). Use the default -O2 for builds '
                             'handed to users.')
    parser.add_argument('--strict', action='store_true',
                        help='Fail link on any undefined symbol (default uses Wasm exploratory /FORCE stubs).')
    args = parser.parse_args()

    manifest = json.loads((HERE / 'sources.json').read_text(encoding='utf-8'))
    env = dict(os.environ, EMSDK=str(SDK), EM_CONFIG=str(SDK / '.emscripten'),
               EM_CACHE=str(ROOT / 'work/wasm-client/emscripten-cache'))

    if args.rebuild:
        # Disabled by the owner (2026-12-08): a --rebuild recompiled every native-classes unit after the dedup cuts and
        # replaced the working .o files, so the engine linked with 57 missing functions and aborted at boot. Rebuild a
        # single unit by hand instead; a plain build (optionally --fast) only recompiles the browser sources.
        print('build_browser_client.py: --rebuild is disabled (it broke the engine on 2026-12-08); run without it.', file=sys.stderr)
        return 2
        subprocess.run([sys.executable, str(HERE / 'probe_datamodel_parallel.py'),
                        '--all-native-classes', '--jobs', str(args.jobs)], check=False)
        subprocess.run([sys.executable, str(HERE / 'compile_app_engine.py')], check=False)
        subprocess.run([sys.executable, str(HERE / 'probe_lua_runtime.py')], check=True)
    elif args.prepare or not (PROBE_OUT / 'native-include').is_dir():
        subprocess.run([sys.executable, str(HERE / 'probe_datamodel.py'), '--prepare-only'], check=True)

    # Always ensure browser subsystem units + BrowserClientEntry + BrowserOgreRenderer are up to date.
    probe_env = dict(env, WASM_PROBE_SKIP_PREP='1')
    browser_units = list(manifest['browser_sources']) + ['BrowserClientEntry.cpp', 'BrowserOgreRenderer.cpp']
    t0 = time.time()
    r = subprocess.run([sys.executable, str(HERE / 'probe_datamodel.py'), *browser_units],
                       env=probe_env, check=False)
    print(f'[time] browser units {time.time() - t0:.1f}s', flush=True)
    if r.returncode:
        raise SystemExit(r.returncode)
    if r.returncode:
        raise SystemExit(r.returncode)

    # Assemble object list: browser replacements FIRST so they override Win32/Linux bodies.
    # Native units beyond sources.json are linked only when listed (native_link_extras.json): globbing every object
    # in the probe directory linked whatever happened to be compiled, including placeholders and stale objects.
    extras = json.loads((HERE / 'native_link_extras.json').read_text(encoding='utf-8'))['units']
    all_nc = [name for name in extras if not is_fragment(name)]
    base_rest = (manifest.get('recovered_wasm_sources', [])
                 + manifest['boost_thread_sources']
                 + manifest['boost_signals_sources']
                 + manifest.get('source_reuse_sources', [])
                 + manifest.get('client_source_sources', [])
                 + [s for s in manifest['sources'] if not is_fragment(s)])
    ordered = list(dict.fromkeys(['BrowserClientEntry.cpp', 'BrowserOgreRenderer.cpp',
                                  'AutoRecover_00501c30.cpp', 'ViewNewBrickCacheRecovery2008.cpp',
                                  # Selection::onEvent(AncestorChanged) 005682e0: matches the original instruction for instruction
                                  'AutoRecover_005682e0.cpp',
                                  *manifest['browser_sources'], *base_rest, *all_nc]))

    # Skip native-classes/*.o stems that are already built with exact Ogre 1.4.5 ABI in libRbxOgre.a.
    ogre_rbx_stems = {
        'OgreRbxEntity', 'OgreRbxSceneManager', 'OgreRbxSceneManagerSkybox2008', 'OgreRbxSky',
        'OgreRbxSubMesh', 'AppUnit67C_2008SubEntity', 'OgreRbxNodeSceneNode', 'OgreRbxNodeTwoDManager',
        'OgreGeometryBuilder2008', 'OgreGeometryCreate2008', 'OgreGeometryIndexed2008',
        'OgreAutoCylinderTransform', 'OgreGeometryContext2008', 'OgreGeometryVertexProvider2008',
        'OgreRbxEntityAppend2008', 'OgreRbxEntitySetMesh2008', 'OgreSubMeshNames2008',
        'OgreTwoDVertexBuffer2008', 'G3DLightingParameters', 'OgreRbxEntityCamera2008',
        'L2_WorldStep_005e9fd0', 'Q3_Step005e9fd0',
    }
    objects = []
    skipped = 0
    for name in ordered:
        stem = Path(name).stem
        if stem in ogre_rbx_stems or stem.startswith(('Lua54', 'Lua511', 'LuaRoblox', 'V2_lua_', 'W5_luapush')):
            continue
        obj = (PROBE_OUT / (stem + '.o')).resolve()
        if obj.is_file():
            objects.append(obj.as_posix())
        else:
            skipped += 1
    for lua_src in manifest.get('lua_sources', []):
        obj = (PROBE_OUT / 'lua-objects' / (Path(lua_src).stem + '.o')).resolve()
        if obj.is_file():
            objects.append(obj.as_posix())
    app_fallback = (PROBE_OUT / 'libAppEngineFallback.a').resolve()
    if app_fallback.is_file():
        objects.append(app_fallback.as_posix())

    # Real Ogre 1.4.5 + RenderSystem_GL + BrowserGLSupport + 2008 RBX Ogre objects/archives.
    ogre_build = ROOT / 'work/wasm-castle/build'
    ogre_objs = ogre_build / 'objects'
    for name in ('OgreFont.o', 'OgreRoot.o', 'OgreTimer.o', 'OgreErrorDialog.o',
                 'BrowserPlatform.o', 'BrowserImageCodec.o', 'TextureShadePixel2008.o',
                 'OgreVisualEngine.o', 'G3DBinaryInput.o'):
        p = (ogre_objs / name).resolve()
        if p.is_file():
            objects.append(p.as_posix())
    # OgreMath.o (Math::UnitRandom) and OgreRbxSky.o (star intensity) divide rand() by RAND_MAX. Rebuild them with
    # their recorded castle commands plus MsvcCrtRand.h so they see the MSVC CRT range the browser rand() returns;
    # linked ahead of the archives, so the archive copies stay unpulled.
    rand_dir = ROOT / 'work/wasm-client/msvc-rand'
    rand_dir.mkdir(parents=True, exist_ok=True)
    for receipt, source_name in (('core-compile.json', 'OgreMath.cpp'), ('rbx-compile.json', 'OgreRbxSky.cpp')):
        entry = next(r for r in json.loads((ogre_build / receipt).read_text()) if r['source'].endswith(source_name))
        command = list(entry['command'])
        out = rand_dir / (Path(source_name).stem + '.o')
        command[command.index('-o') + 1] = str(out)
        command[2:2] = ['-include', str(HERE / 'MsvcCrtRand.h')]
        if not out.is_file() or out.stat().st_mtime < (HERE / 'MsvcCrtRand.h').stat().st_mtime:
            env = dict(os.environ, EMSDK=str(ROOT / 'tools/emsdk'), EM_CONFIG=str(ROOT / 'tools/emsdk/.emscripten'))
            subprocess.run(command, env=env, check=True)
        objects.append(out.as_posix())
    for lib in ('libRbxOgre.a', 'libOgreMainCore.a'):
        p = (ogre_build / lib).resolve()
        if p.is_file():
            objects.append(p.as_posix())
    # Unmodified Ogre 1.4.5 GL RenderSystem on gl4es (build_gl4es_ogre.py), replacing the
    # castle's patched libOgreGL.a + Emscripten LEGACY_GL_EMULATION.
    gl4es_out = ROOT / 'work/wasm-client/gl4es-ogre'
    if not (gl4es_out / 'libOgreParticleFX.a').is_file():
        subprocess.run([sys.executable, str(HERE / 'build_gl4es_ogre.py')], check=True)
    for lib in ('libOgreGLVanilla.a', 'libOgreParticleFX.a', 'libgl4es.a'):
        objects.append((gl4es_out / lib).resolve().as_posix())

    DIST.mkdir(parents=True, exist_ok=True)
    out_js = DIST / 'roconstruct2008.js'
    rsp = DIST / 'link-browser-client.rsp'
    ogre_assets = ROOT / 'work/wasm-castle/assets'

    res_stage = ROOT / 'work/wasm-client/res-stage'
    if not (res_stage / 'menus.txt').is_file():
        subprocess.run([sys.executable, str(HERE / 'extract_2008_res.py')], check=True)

    subprocess.run([sys.executable, str(HERE / 'stage_avatar_assets.py')], check=True)
    avatar_stage = ROOT / 'work/wasm-client/avatar-stage'

    link_args = [
        *objects,
        '-fexceptions',
        '--no-entry',
        '-Wl,--gc-sections',
        '-Wl,--allow-multiple-definition',
        '-Wl,--error-limit=0',
        '-sMODULARIZE=1',
        '-sEXPORT_NAME=createRoConstruct2008',
        '-sENVIRONMENT=web,node',
        '-sUSE_FREETYPE=1',
        '-sFULL_ES2=1',
        '-sMAX_WEBGL_VERSION=2',
        '-sGL_ENABLE_GET_PROC_ADDRESS=1',
        '-sFORCE_FILESYSTEM=1',
        '-sALLOW_MEMORY_GROWTH=1',
        '-sINITIAL_MEMORY=134217728',
        '-sSTACK_SIZE=4194304',
        '--preload-file', ogre_assets.relative_to(ROOT).as_posix() + '@/assets',
        '--preload-file', stage_content().relative_to(ROOT).as_posix() + '@/content',
        # Linked tool scripts (rbxasset://../../../shareddata/scripts/<assetid>.lua): /content/../../.. is / in the FS.
        # Only assets roblox.com still serves publicly are here (1014476); the rest of the Crossroads set are private.
        '--preload-file', (HERE / 'shareddata').relative_to(ROOT).as_posix() + '@/shareddata',
        # Curated Novetus hats/shirts/pants for the avatar panel (stage_avatar_assets.py), loaded by the 2008 engine from
        # rbxasset://../../../shareddata/charcustom/... through Player.CharacterAppearance.
        *(['--preload-file', avatar_stage.relative_to(ROOT).as_posix() + '@/shareddata/charcustom'] if avatar_stage.is_dir() else []),
        '-sEXPORTED_FUNCTIONS=_malloc,_free,_rbx_init,_rbx_load_rbxl,_rbx_exec_script,_rbx_step,_rbx_render,_rbx_input_key,_rbx_input_mouse,_rbx_input_pointer_left,_rbx_get_last_error',
        '-sEXPORTED_RUNTIME_METHODS=HEAP32,HEAPF32,HEAPU8,UTF8ToString,stringToUTF8,lengthBytesUTF8,FS',
        '-O1' if args.fast else '-O3',   # wasm-opt -O3: link 49 s, wasm 14.2 -> 9.4 MB, ~10% faster frames under 4x throttle
        '--profiling-funcs',
        # Archive member trace in link.log: supply_missing.py reads which libAppEngineFallback.a members got pulled.
        '-Wl,--trace',
        '-o', out_js.relative_to(ROOT).as_posix(),
    ]
    if not args.strict:
        link_args.insert(link_args.index('-o'), '-Wl,--allow-undefined')
        link_args.insert(link_args.index('-o'), '-sERROR_ON_UNDEFINED_SYMBOLS=0')
    else:
        link_args.insert(link_args.index('-o'), '-sERROR_ON_UNDEFINED_SYMBOLS=1')

    rsp.write_text('\n'.join(link_args) + '\n', encoding='utf-8')
    print(f'Linking {len(objects)} Wasm objects ({skipped} uncompiled native units skipped)...', flush=True)
    t0 = time.time()
    linked = subprocess.run([sys.executable, str(SDK / 'upstream/emscripten/em++.py'),
                             '@' + rsp.relative_to(ROOT).as_posix()],
                            env=env, cwd=str(ROOT), capture_output=True, text=True, errors='replace')
    print(f'[time] link {time.time() - t0:.1f}s', flush=True)
    log_path = DIST / 'link.log'
    log_path.write_text(linked.stdout + linked.stderr, encoding='utf-8')
    if linked.returncode:
        print(f'FAIL browser client link (see {log_path})', flush=True)
        for line in (linked.stdout + linked.stderr).splitlines()[:25]:
            print(' ', line)
        return linked.returncode

    # build.txt: the stamp index.html loads every engine/page file with (?v=<it>); live.py writes the same on deploy.
    (DIST / 'build.txt').write_text(hashlib.md5((DIST / 'roconstruct2008.wasm').read_bytes()).hexdigest()[:12], encoding='ascii')
    # Stage index.html + real Codejock XTP 11.2.2 Wasm toolbar + 2008 .rbxl maps.
    if (avatar_stage / 'avatar_catalog.json').is_file():
        shutil.copy2(avatar_stage / 'avatar_catalog.json', DIST / 'avatar_catalog.json')
    index_src = HERE / 'index.html'
    if index_src.is_file():
        shutil.copy2(index_src, DIST / 'index.html')
    if (HERE / 'script_compat.js').is_file():   # Lua source compat shared by index.html and mp_server.cjs
        shutil.copy2(HERE / 'script_compat.js', DIST / 'script_compat.js')
    if (HERE / 'host_worker.js').is_file():   # browser self-hosting: the game server Worker (Settings > Help host games)
        shutil.copy2(HERE / 'host_worker.js', DIST / 'host_worker.js')
    if (HERE / 'postfx.js').is_file():   # page-level post-process effects (Settings > Experimental graphics)
        shutil.copy2(HERE / 'postfx.js', DIST / 'postfx.js')
    if (HERE / 'audio_fx.js').is_file():   # page-level audio compressor (Settings > Audio compression)
        shutil.copy2(HERE / 'audio_fx.js', DIST / 'audio_fx.js')
    if (HERE / 'avatar3d.js').is_file():   # WebGL character viewer for the avatar modal + render_avatar_thumbs.cjs
        shutil.copy2(HERE / 'avatar3d.js', DIST / 'avatar3d.js')
    if (HERE / 'studio').is_dir():   # Studio edit-mode chrome (studio/studio.js, menu.json, toolbar PNGs from Roblox.exe)
        shutil.copytree(HERE / 'studio', DIST / 'studio', dirs_exist_ok=True, ignore=shutil.ignore_patterns('__pycache__', '*.py'))
    codejock_src = ROOT / 'work/codejock-wasm/site'
    if codejock_src.is_dir():
        codejock_dst = DIST / 'codejock'
        codejock_dst.mkdir(exist_ok=True)
        for name in ('index.html', 'index.js', 'index.wasm'):
            f = codejock_src / name
            if f.is_file():
                shutil.copy2(f, codejock_dst / name)
    maps_dir = DIST / 'maps'
    maps_dir.mkdir(exist_ok=True)
    staged_maps = []
    legacy_maps = bool(os.environ.get('ROC_LEGACY_MAPS'))   # old hand-picked + REPL maps; default is the games library (games.json)
    for dst_name, label, rel_src in (DEFAULT_MAPS if legacy_maps else []):
        src = ROOT / rel_src
        if src.is_file():
            dst = maps_dir / dst_name
            if not dst.is_file() or dst.stat().st_size != src.stat().st_size:
                shutil.copy2(src, dst)
            staged_maps.append({'file': 'maps/' + dst_name, 'label': label, 'bytes': src.stat().st_size})
    # Every other local map the native client REPL finds (work/donorfree-route/repl_maps.py). Names are normalized and
    # duplicates dropped: same content, or same title (the copy closest to June 2008 wins; built-in maps always win).
    sys.path.insert(0, str(ROOT / 'work/donorfree-route'))
    import repl_maps
    small = {'a', 'an', 'and', 'at', 'by', 'for', 'in', 'of', 'on', 'or', 'the', 'to', 'vs'}

    def nice(title):
        words = []
        for w in re.sub(r'[-_\s]+', ' ', title).strip().split(' '):
            if w.lower() == 's' and words:   # "santa-s-winter" slug -> "Santa's Winter"
                words[-1] += "'s"
                continue
            bare = w.lower().rstrip('.!?,')
            if words and bare in small:
                w = w.lower()
            elif not (w[:1].isupper() or any(ch.isdigit() for ch in w)):
                w = w[:1].upper() + w[1:]
            words.append(w)
        return re.sub(r'\bv(\d+) (\d+)(?: (\d+))?\b', lambda m: 'v' + '.'.join(g for g in m.groups() if g), ' '.join(words))

    def key(title):
        return re.sub(r'[^a-z0-9]', '', title.lower())

    def era_distance(era):   # June 2008 = 2008M; E/M/L = early/mid/late
        m = re.match(r'(\d{4})([EML]?)', era)
        return abs(int(m.group(1)) + {'E': 0.0, 'M': 0.4, 'L': 0.8, '': 0.4}[m.group(2)] - 2008.4) if m else 99

    seen = {hashlib.sha256((maps_dir / m['file'][5:]).read_bytes()).digest() for m in staged_maps}
    titles = {key(re.sub(r'\s*\(\d{4}\)$', '', m['label'])) for m in staged_maps}
    found = []
    for src in (repl_maps.discover(ROOT / 'out/one-build/run') if legacy_maps else []):
        data = src.read_bytes()
        if data.startswith(b'<roblox!'):   # binary format is post-2013; convert with place_to_2008.py first
            continue
        stem = re.sub(r'__map$', '', src.stem)
        m = re.match(r'^(?:map-)?(\d{4}[eml]?)[- ]+(.*)$', stem, re.I)
        era, title = (m.group(1).upper(), nice(m.group(2))) if m else ('', nice(stem))
        found.append((era_distance(era), title, era, data))
    for _, title, era, data in sorted(found, key=lambda f: (f[0], f[1])):
        digest = hashlib.sha256(data).digest()
        if digest in seen or key(title) in titles:
            continue
        seen.add(digest)
        titles.add(key(title))
        slug = re.sub(r'[^a-z0-9]+', '-', title.lower()).strip('-') + '.rbxl'
        dst = maps_dir / slug
        if not dst.is_file() or dst.stat().st_size != len(data):
            dst.write_bytes(data)
        staged_maps.append({'file': 'maps/' + slug, 'label': f'{title} ({era})' if era else title, 'bytes': len(data)})
    (DIST / 'maps.json').write_text(json.dumps(staged_maps, indent=2), encoding='utf-8')
    import stage_games
    stage_games.stage(DIST)
    subprocess.run([sys.executable, str(HERE / 'stage_place_assets.py'), str(DIST)], check=True)   # assets/<id> fetched on demand
    subprocess.run([sys.executable, str(HERE / 'stage_avatar_assets.py'), str(DIST)], check=True)   # full avatar catalog + avatar/ files + thumbs

    wasm_size = out_js.with_suffix('.wasm').stat().st_size
    undefined = sorted(set(re.findall(r'warning: undefined symbol: (\S+)', linked.stdout + linked.stderr)))
    (ROOT / 'work/wasm-client/link-undefined.txt').write_text('\n'.join(undefined) + '\n', encoding='utf-8')
    warns = len(undefined)
    print(f'PASS browser client build: {out_js} ({wasm_size / (1024 * 1024):.2f} MB wasm, {warns} uncalled stub warnings, {len(staged_maps)} maps)')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
