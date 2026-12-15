"""Compile the current 2008 DataModel source with Castle's browser headers."""
import os
import re
import json
from pathlib import Path
import shutil
import subprocess
import sys
import shlex
import hashlib
import build_cache
from browser_source_compat import stage_browser_source

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'rebuild/2008-06/wasm-castle'))
import port_patches

OUT = ROOT / 'work/wasm-client/datamodel-probe'
BROWSER_INCLUDE = OUT / 'browser-include'
BROWSER_MFC = Path(__file__).resolve().parent / 'browser-mfc'
NATIVE_HEADERS = ROOT / 'rebuild/2008-06/native-headers'
BODY_PROFILE = OUT / 'body-profile'
PART_EMBEDDED_HEADERS = ROOT / 'rebuild/2008-06/native-headers/part-embedded'
BODY_PROFILE_UNITS = ('BodyMovers.cpp', 'PartInstanceProperties.cpp', 'HumanoidCamera.cpp',
                      'PartInstanceCoordinate.cpp', 'PrimitiveLifetime.cpp', 'PrimitiveState.cpp',
                      'RocketControl.cpp', 'HumanoidStateFloor.cpp', 'HumanoidStateFloorVelocity.cpp',
                      'HumanoidStates2.cpp', 'HumanoidStates3.cpp')

def remove_function(source, signature, filename):
    if source.count(signature) != 1:
        raise SystemExit(filename + ' function changed; review browser compatibility patch: ' + signature)
    start = source.rfind('\n', 0, source.index(signature)) + 1
    brace = source.find('{', source.index(signature))
    if brace < 0:
        raise SystemExit(filename + ' function body missing: ' + signature)
    depth = 0
    for end in range(brace, len(source)):
        if source[end] == '{':
            depth += 1
        elif source[end] == '}':
            depth -= 1
            if depth == 0:
                end += 1
                if end < len(source) and source[end] == '\n':
                    end += 1
                return source[:start] + source[end:]
    raise SystemExit(filename + ' function body unclosed: ' + signature)

def remap_native_header_includes(text):
    pattern = re.compile(r'(#\s*include\s*["<])\.\.[/\\]native-headers[/\\]([^">]+)([">])')
    root = NATIVE_HEADERS.resolve()

    def replace(match):
        relative = Path(match.group(2).replace('\\', '/'))
        target = (root / relative).resolve()
        if target.is_file() and target.is_relative_to(root):
            return match.group(1) + relative.as_posix() + match.group(3)
        return match.group(0)

    return pattern.sub(replace, text)

OUT.mkdir(parents=True, exist_ok=True)
native, g3d, gl = (OUT / name for name in ('native-include', 'g3d-include', 'gl-include'))
if os.environ.get('WASM_PROBE_SKIP_PREP') != '1':
    boost_overlay = OUT / 'boost-overlay/boost/algorithm/string/detail'
    boost_overlay.mkdir(parents=True, exist_ok=True)
    formatter = ROOT / 'tools/rbxgs/Client/boost_1_34_1/src/boost/algorithm/string/detail/formatter.hpp'
    text = formatter.read_text()
    if 'm_Format(begin(Format), end(Format))' not in text or 'RangeT(begin(Replace), end(Replace))' not in text:
        raise SystemExit('Boost formatter changed; review browser compatibility patch')
    (boost_overlay / 'formatter.hpp').write_text(text.replace('begin(Format), end(Format)',
        'boost::begin(Format), boost::end(Format)').replace('begin(Replace), end(Replace)',
        'boost::begin(Replace), boost::end(Replace)'))
    find_format = formatter.parents[1] / 'find_format.hpp'
    text = find_format.read_text()
    if 'Finder(begin(Input), end(Input))' not in text:
        raise SystemExit('Boost find_format changed; review browser compatibility patch')
    (boost_overlay.parent / 'find_format.hpp').write_text(text.replace('Finder(begin(Input), end(Input))',
        'Finder(boost::begin(Input), boost::end(Input))'))
    xtime = ROOT / 'tools/rbxgs/Client/boost_1_34_1/src/boost/thread/xtime.hpp'
    text = xtime.read_text()
    if text.count('namespace boost {') != 1:
        raise SystemExit('Boost xtime changed; review browser compatibility patch')
    xtime_overlay = OUT / 'boost-overlay/boost/thread/xtime.hpp'
    xtime_overlay.parent.mkdir(parents=True, exist_ok=True)
    xtime_overlay.write_text(text.replace('namespace boost {', '#ifdef TIME_UTC\n#undef TIME_UTC\n#endif\nnamespace boost {'))
    container_fwd = ROOT / 'tools/rbxgs/Client/boost_1_34_1/src/boost/functional/detail/container_fwd.hpp'
    text = container_fwd.read_text()
    old = '#if (defined(__GLIBCXX__) && defined(_GLIBCXX_DEBUG)) \\\n'
    if text.count(old) != 1:
        raise SystemExit('Boost container_fwd branch changed; review libc++ browser overlay')
    overlay = OUT / 'boost-overlay/boost/functional/detail/container_fwd.hpp'
    overlay.parent.mkdir(parents=True, exist_ok=True)
    overlay.write_text(text.replace(old, old + '    || defined(__EMSCRIPTEN__) \\\n'))
    for name in ('find_format_all.hpp', 'replace_storage.hpp'):
        text = (formatter.parent / name).read_text()
        text, count = re.subn(r'(?<![\w.:>])(begin|end)\(', r'boost::\1(', text)
        if not count:
            raise SystemExit('Boost ' + name + ' changed; review browser compatibility patch')
        (boost_overlay / name).write_text(text)
    # to_lower / trim: unqualified begin/end is ambiguous with libc++ std::begin under C++11 ADL.
    for header in sorted(formatter.parents[1].glob('*.hpp')):
        if header.name == 'find_format.hpp':
            continue
        text, count = re.subn(r'(?<![\w.:>])(begin|end)\(', r'::boost::\1(', header.read_text())
        if count:
            (boost_overlay.parent / header.name).write_text(text)
    # Recreate generated include trees so compatibility edits never accumulate across runs.
    for path in (native, g3d, gl):
        shutil.rmtree(path, ignore_errors=True)
    BROWSER_INCLUDE.mkdir(parents=True, exist_ok=True)
    (BROWSER_INCLUDE / 'process.h').write_text('#pragma once\n')
    (BROWSER_INCLUDE / 'new.h').write_text('#pragma once\n#include <new>\n')
    (BROWSER_INCLUDE / 'intrin.h').write_text('#pragma once\nextern "C" void _ReadWriteBarrier();\n')
    port_patches.native_headers(ROOT, native)
    ml = native / 'util/MarshaledListener.h'
    if ml.is_file():
        ml_text = ml.read_text(encoding='utf-8', errors='replace')
        ml_text = ml_text.replace('for (std::vector<EventData*>::iterator it = pending.begin(); it != pending.end(); ++it)',
                                  'for (auto it = this->pending.begin(); it != this->pending.end(); ++it)')
        ml.write_text(ml_text, encoding='utf-8')
    # MSVC accepted casts to temporaries as non-const output references; Clang
    # requires the original float lvalues. Keep the vendor source unchanged.
    raknet_roots = {
        ROOT / 'tools/rbxgs/Client/Network/raknet30/Source': OUT / 'raknet-overlay/rbxgs',
        ROOT / 'tools/openrbx/Client/Network/raknet30/Source': OUT / 'raknet-overlay/openrbx',
    }
    for raknet, overlay in raknet_roots.items():
        text = (raknet / 'BitStream.h').read_text()
        for old, new in [('ReadCompressed((float)cy)', 'ReadCompressed(cy)'),
                         ('ReadCompressed((float)cz)', 'ReadCompressed(cz)')]:
            if text.count(old) != 1:
                raise SystemExit('RakNet BitStream changed; review browser compatibility patch: ' + str(raknet))
            text = text.replace(old, new)
        overlay.mkdir(parents=True, exist_ok=True)
        (overlay / 'BitStream.h').write_text(text)
        if 'rbxgs' in str(overlay):
            (native / 'BitStream.h').write_text(text)
    # Castle's header preparation suppresses every char typedef, not just ABI
    # assertion arrays. Restore ordinary aliases in the generated browser copy.
    for path in native.rglob('*.h'):
        text = path.read_text(encoding='utf-8', errors='replace')
        text = re.sub(r'#ifndef __EMSCRIPTEN__\n(typedef char\s+[^;\[\]]+;)\n#endif', r'\1', text)
        # A wrapped MSVC size assertion that ends a macro body (tool/SurfaceTools.h RBX_SURFACE_TOOL) puts the
        # #ifndef inside the macro. Drop that wasm32-invalid assertion line instead, so the macro ends cleanly.
        text = re.sub(r'(\\\n)#ifndef __EMSCRIPTEN__\ntypedef char [^\n]*\[sizeof[^\n]*\n#endif\n', r'\1\n', text)
        path.write_text(text, encoding='utf-8')
    port_patches.g3d_headers(ROOT, g3d)
    # MSVC binds the temporary getMyRect() to GuiDrawImage::render2d(..., Rect&, ...); clang cannot. A const
    # overload copies the rect and calls the real body, so the definition and lvalue callers stay unchanged.
    gui_draw = native / 'gui/GuiDraw.h'
    text = gui_draw.read_text(encoding='utf-8', errors='replace')
    decl = '\t\tvoid render2d(Adorn* adorn, bool enabled, Rect& rect, Widget::WidgetState state);\n'
    if 'Rect copy = rect;' not in text:
        if text.count(decl) != 1:
            raise SystemExit('gui/GuiDraw.h GuiDrawImage::render2d changed; review browser overlay')
        gui_draw.write_text(text.replace(decl, decl +
            '\t\tvoid render2d(Adorn* adorn, bool enabled, const Rect& rect, Widget::WidgetState state)\n'
            '\t\t{ Rect copy = rect; render2d(adorn, enabled, copy, state); }\n'), encoding='utf-8')
    # The 2008 client's direct GL calls (G3D, RenderLib RenderScene/Material, AdornG3D) shared the
    # driver context with rggl.dll. Route them to the same gl4es context Ogre's GL RenderSystem uses,
    # exactly as gl4es's own GL/gl.h does on Emscripten (gl4es_glXxx, not raw WebGL glXxx).
    gl4es_include = ROOT / 'work/wasm-client/deps/gl4es/include'
    g3d_gl = g3d / 'GL/gl.h'
    if g3d_gl.is_file() and gl4es_include.is_dir():
        BROWSER_INCLUDE.mkdir(parents=True, exist_ok=True)
        (BROWSER_INCLUDE / 'gl4es_routing.h').write_text(
            # gl_mangle.h maps every glXxx to gl4es_glXxx (MANGLE, as gl4es's own headers do on Emscripten).
            # Force-included before any gl.h/glew.h, so their prototypes are declared under the routed names.
            '#ifndef RBX_GL4ES_ROUTING_H\n#define RBX_GL4ES_ROUTING_H\n#define MANGLE(x) gl4es_gl##x\n#include "'
            + (gl4es_include / 'GL/gl_mangle.h').as_posix() + '"\n#endif\n', encoding='utf-8')
        text = g3d_gl.read_text(encoding='utf-8', errors='replace')
        prefix = '#ifdef __EMSCRIPTEN__\n#include "gl4es_routing.h"\n#endif\n'
        if not text.startswith(prefix):
            text = re.sub(r'^#ifdef __EMSCRIPTEN__\n#define MANGLE.*?#endif\n', '', text, flags=re.S)
            g3d_gl.write_text(prefix + text, encoding='utf-8')
    glcalls = g3d / 'GLG3D/glcalls.h'
    if glcalls.is_file():
        glcalls_text = glcalls.read_text(encoding='utf-8', errors='replace')
        glcalls_text = glcalls_text.replace(
            '#elif defined(G3D_LINUX)\n\n    typedef GLXContext GLContext;',
            '#elif defined(__EMSCRIPTEN__)\n\n    typedef void* GLContext;\n    inline GLContext glGetCurrentContext() { return 0; }\n\n#elif defined(G3D_LINUX)\n\n    typedef GLXContext GLContext;',
            1,
        )
        glcalls_text = glcalls_text.replace(
            '    #elif defined(G3D_LINUX)\n\t    return (void *)glXGetProcAddressARB((const GLubyte*)name);',
            '    #elif defined(__EMSCRIPTEN__)\n\t    return NULL;\n    #elif defined(G3D_LINUX)\n\t    return (void *)glXGetProcAddressARB((const GLubyte*)name);',
            1,
        )
        glcalls.write_text(glcalls_text, encoding='utf-8')
    subprocess.run([sys.executable, str(Path(__file__).with_name('compat_headers.py')),
                    str(native)], check=True)
    shutil.copytree(ROOT / 'tools/libs/ogre-1.4.5/ogrenew/RenderSystems/GL/include', gl, dirs_exist_ok=True)
    shutil.copytree(ROOT / 'tools/libs/ogre-1.4.5/ogrenew/PlugIns/ParticleFX/include', gl, dirs_exist_ok=True)
    port_patches.gl_headers(gl)
    body_headers = {
        'v8world/IPipelined.h': '#include "v8kernel/IPipelined2008.h"',
        'v8world/Edge.h': '#include "AppUnit658/Edge.h"',
        'v8world/Contact.h': '#include "v8world/Contact2008.h"',
        'v8world/Joint.h': '#include "v8world/Joints2008.h"',
        'v8world/RigidJoint.h': '#include "v8world/Joints2008.h"',
        'v8kernel/Pair.h': '#include "v8world/GeoPair2008.h"',
    }
    for name, include in body_headers.items():
        profile_header = BODY_PROFILE / name
        profile_header.parent.mkdir(parents=True, exist_ok=True)
        profile_header.write_text('#pragma once\n' + include + '\n')
    primitive_profile = BODY_PROFILE / 'v8world/Primitive.h'
    primitive_profile.unlink(missing_ok=True)
if '--prepare-only' in sys.argv[1:]:
    raise SystemExit(0)
sdk = ROOT / 'tools/emsdk'
env = dict(os.environ, EMSDK=str(sdk), EM_CONFIG=str(sdk / '.emscripten'),
           EM_CACHE=str(ROOT / 'work/wasm-client/emscripten-cache'))
command = [sys.executable, str(sdk / 'upstream/emscripten/em++.py'), '-std=c++11', '-O1',
           '-ffunction-sections', '-fdata-sections',
           '-fexceptions', '-fms-extensions', '-D__forceinline=inline', '-DNDEBUG', '-DNO_SSE',
           '-DBOOST_HAS_THREADS', '-DBOOST_HAS_PTHREADS', '-DHOST_ENDIAN_IS_LITTLE', '-DLITTLE_ENDIAN', '-ferror-limit=30',
           '-include', 'cstdlib', '-include', 'cmath', '-include', str(Path(__file__).with_name('browser_types.h')), '-include', str(BROWSER_INCLUDE / 'gl4es_routing.h'),
           *('-I' + str(path) for path in (native / 'kernel-stages', native / 'engine-world', native, g3d, gl,
               native / 'datamodel-2008',
               native / 'uievent-native',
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
               OUT / 'boost-overlay',
               ROOT / 'tools/rbxgs/Client/boost_1_34_1/src',
               BROWSER_INCLUDE,
               Path(__file__).with_name('browser-mfc')))]
failed = False
manifest = json.loads(Path(__file__).with_name('sources.json').read_text())
arguments = sys.argv[1:]
clean = '--clean' in arguments
native_profile = '--native-profile' in arguments
arguments = [arg for arg in arguments if arg not in ('--clean', '--native-profile')]
toolchain = [str(sdk / 'upstream/bin/clang++.exe'), str(sdk / 'upstream/emscripten/em++.py'),
             str(sdk / 'upstream/emscripten/emcc.py'), str(sdk / '.emscripten')]
toolchain_hashes = build_cache.fingerprint(map(Path, toolchain))
include_tree = build_cache.include_tree([Path(arg[2:]) for arg in command if arg.startswith('-I')])
profile_tree_cache = {}

def _source_profile_native(source):
    match = re.search(r'^// native-flags: (.*)$', source.read_text(encoding='utf-8-sig'), re.M)
    if not match:
        return [], []
    tokens = [token.strip('"') for token in shlex.split(match.group(1), posix=False)]
    include_dirs, extra = [], []
    native_headers = ROOT / 'rebuild/2008-06/native-headers'
    native_libs = ROOT / 'tools/libs'

    def include_path(value):
        value = value.replace('{headers}', str(native_headers)).replace('{libs}', str(native_libs))
        path = Path(value)
        if not path.is_absolute():
            path = native_headers / path
        return path.resolve()

    i = 0
    while i < len(tokens):
        token = tokens[i]
        if token == '/I' and i + 1 < len(tokens):
            i += 1
            path = include_path(tokens[i])
            if path == native_headers:
                path = native
            elif path.is_relative_to(native_headers):
                path = native / path.relative_to(native_headers)
            g3d_roots = (ROOT / 'tools/rbxgs/Client/Rendering/g3d/include',
                         ROOT / 'tools/libs/g3d-6.09/source/include')
            if path in g3d_roots:
                path = g3d
            if source.name == 'FamA_CreatableDeleter_00405e30.cpp' and path.name == '_scratch_famA':
                i += 1
                continue
            if path.is_dir() and path not in include_dirs:
                include_dirs.append(path)
        elif token.startswith('/I') and len(token) > 2:
            path = include_path(token[2:])
            if path == native_headers:
                path = native
            elif path.is_relative_to(native_headers):
                path = native / path.relative_to(native_headers)
            g3d_roots = (ROOT / 'tools/rbxgs/Client/Rendering/g3d/include',
                         ROOT / 'tools/libs/g3d-6.09/source/include')
            if path in g3d_roots:
                path = g3d
            if source.name == 'FamA_CreatableDeleter_00405e30.cpp' and path.name == '_scratch_famA':
                i += 1
                continue
            if path.is_dir() and path not in include_dirs:
                include_dirs.append(path)
        elif token.startswith('/D') and len(token) > 2:
            extra.append('-D' + token[2:])
        elif token.startswith('/U') and len(token) > 2:
            extra.append('-U' + token[2:])
        elif token.startswith('/FI') and len(token) > 3:
            path = include_path(token[3:])
            if path.is_file():
                extra.extend(['-include', str(path)])
        i += 1
    source_text = source.read_text(errors='replace')
    native_header = any(name in source_text for name in ('../native-headers/RakPeer.h',
                                                           '../native-headers/ReliabilityLayer.h',
                                                           '../native-headers/BitStream.h'))
    if native_header:
        raknet_root = ROOT / 'tools/rbxgs/Client/Network/raknet30/Source'
    else:
        raknet_root = next((path for path in include_dirs
                            if path.name.lower() == 'source' and (path / 'BitStream.h').is_file()), None)
    if raknet_root is not None:
        overlay_name = 'openrbx' if 'openrbx' in str(raknet_root).lower() else 'rbxgs'
        extra.extend(['-include', str(OUT / 'raknet-overlay' / overlay_name / 'BitStream.h')])
    if source.name == 'DataModelStep.cpp':
        include_dirs.insert(0, native / '_scratch_wsstep')
    variant_dir = {
        'SignalDescImplTemplates2008.cpp': native / 'signal-any-direct',
        'GenericSlotWrapperDtor.cpp': native / '_scratch_signal',
    }.get(source.name)
    if variant_dir in include_dirs:
        include_dirs.remove(variant_dir)
    if '#include <process.h>' in source_text:
        include_dirs.insert(0, BROWSER_INCLUDE)
        extra.extend(['-include', str(Path(__file__).resolve().parent / 'RakPeerThreadsBrowserCompat.h')])
    if source.name == 'RakPeerLifetime.cpp' and 'CloseHandle(' in source_text:
        extra.extend(['-include', str(Path(__file__).resolve().parent / 'RakPeerThreadsBrowserCompat.h')])
    return include_dirs, extra

# Real desktop-GL extension enum values (glext.h) that G3D's glg3d sources use and the gl4es/GLES headers omit.
G3D_GL_EXT_UNITS = {'G3DTexture.cpp', 'G3DShader.cpp'}

def source_profile(source):
    include_dirs, extra = _source_profile_native(source)
    if source.name in G3D_GL_EXT_UNITS:
        extra = extra + ['-include', str(Path(__file__).with_name('G3DGLExtConstants.h'))]
    return include_dirs, extra
for name in arguments or manifest['sources'] + manifest.get('recovered_wasm_sources', []) + manifest['boost_thread_sources'] + manifest['boost_signals_sources'] + manifest['browser_sources'] + manifest.get('source_reuse_sources', []) + manifest.get('client_source_sources', []):
    base = ROOT / 'rebuild/2008-06/native-classes'
    if name in manifest.get('recovered_wasm_sources', []):
        base = Path(__file__).resolve().parent / 'recovered'
    elif name in manifest.get('source_reuse_sources', []):
        base = Path(__file__).resolve().parent / 'reused'
    elif name in manifest.get('client_source_sources', []):
        base = ROOT / 'tools/rbxgs/Client/App'
    elif name in manifest['boost_thread_sources']:
        base = ROOT / 'tools/rbxgs/Client/boost_1_34_1/libs/thread/src'
    elif name in manifest['boost_signals_sources']:
        base = ROOT / 'tools/rbxgs/Client/boost_1_34_1/libs/signals/src'
    elif name in manifest['browser_sources']:
        base = Path(__file__).resolve().parent
    elif name in manifest.get('smoke_sources', []):
        base = Path(__file__).resolve().parent
    source = base / name
    if (source != base and base not in source.parents) or not source.is_file():
        raise SystemExit('Expected a source filename: ' + name)
    # WASM_NATIVE_SOURCE_OVERRIDE=<dir>: compile <dir>/<name> instead of native-classes/<name> (same flags/profile).
    # Used to link pre-dedup copies of native units whose definitions were cut for the Windows layout link.
    override_dir = os.environ.get('WASM_NATIVE_SOURCE_OVERRIDE')
    if override_dir and base == ROOT / 'rebuild/2008-06/native-classes' and (Path(override_dir) / name).is_file():
        source = Path(override_dir) / name
    if name == 'RakPeerLifecycle2008.cpp':
        text = source.read_text()
        old_header = '#include "../native-headers/RakPeer.h"'
        old = 'unsigned __stdcall UpdateNetworkLoop(LPVOID arguments);'
        new = ('#ifdef _WIN32\n' + old + '\n#else\n'
               'void* UpdateNetworkLoop(void* arguments);\n#endif')
        if text.count(old_header) != 1 or text.count(old) != 1:
            raise SystemExit(name + ' thread entry declaration changed; review browser compatibility patch')
        text = text.replace(old_header, '#include "RakPeer.h"')
        # wasm has no threads: instead of UpdateNetworkLoop's thread, register the peer so the frame loop
        # (BrowserNetworkCompat rbx_mp_pump) drives the same RakPeer::RunUpdateCycle; Shutdown then has no thread to join.
        thread_old = '\t\t\t\terror = pthread_create( &processPacketsThreadHandle, &attr, &UpdateNetworkLoop, this );\n'
        thread_new = ('#ifdef __EMSCRIPTEN__\n\t\t\t\tisMainLoopThreadActive = true;\n'
                      '\t\t\t\trbx_mp_register_peer(this, [](RakPeer* peer) { peer->RunUpdateCycle(); });\n'
                      '\t\t\t\terror = 0;\n#else\n' + thread_old + '#endif\n')
        join_old = '\twhile ( isMainLoopThreadActive )\n'
        join_new = ('#ifdef __EMSCRIPTEN__\n\tendThreads = true;\n\tisMainLoopThreadActive = false;\n'
                    '\trbx_mp_unregister_peer(this);\n#endif\n' + join_old)
        if text.count(thread_old) != 1 or text.count(join_old) != 1:
            raise SystemExit(name + ' thread start/join changed; review browser compatibility patch')
        text = text.replace(thread_old, thread_new).replace(join_old, join_new)
        text = text.replace('#include "RakPeer.h"', '#include "RakPeer.h"\n#ifdef __EMSCRIPTEN__\n'
                            'void rbx_mp_register_peer(RakPeer* peer, void (*update)(RakPeer*));\n'
                            'void rbx_mp_unregister_peer(RakPeer* peer);\n#endif', 1)
        source = OUT / name
        source.write_text(text.replace(old, new))
    elif name in ('SimJobStage2008.cpp', 'SimJobStage2008Ctor.cpp'):
        text = source.read_text()
        old = '#include "v8world/SimJobStage2008.h"'
        if text.count(old) != 1:
            raise SystemExit(name + ' SimJobStage include changed; review browser compatibility patch')
        text = text.replace(old, '#include "v8world/MechanismTracker.h"\n' + old)
        if name == 'SimJobStage2008Ctor.cpp':
            removed = [line for line in text.splitlines(keepends=True) if line.startswith('template class std::')]
            if len(removed) != 4:
                raise SystemExit(name + ' MSVC list instantiations changed; review browser compatibility patch')
            text = ''.join(line for line in text.splitlines(keepends=True) if line not in removed)
        source = OUT / name
        source.write_text(text)
    elif name in ('AutoRecover_0053f340.cpp', 'AutoRecover_004e5c70.cpp',
                  'AutoRecover_004e7630.cpp', 'StaticInitX5.cpp',
                  'AutoRecover_004e9890.cpp', 'AutoRecover_00547610.cpp',
                  'AutoRecover_005526e0.cpp', 'AutoRecover_00552720.cpp',
                  'AutoRecover_00548cb0.cpp',
                  'AutoRecover_0053fe10.cpp', 'AutoRecover_00552a60.cpp',
                  'AutoRecover_00552bb0.cpp',
                  'AutoRecover_0054a9f0.cpp', 'AutoRecover_00551f30.cpp',
                  'AutoRecover_00552160.cpp',
                  'AutoRecover_00588240.cpp',
                  'AutoRecover_00540a80.cpp', 'AutoRecover_00552f10.cpp',
                  'AutoRecover_00547f60.cpp',
                  'AutoRecover_0049ecf0.cpp',
                  'AutoRecover_00540eb0.cpp', 'AutoRecover_00544780.cpp',
                  'AutoRecover_005e2030.cpp', 'AutoRecover_005e2420.cpp',
                  'AutoRecover_005e22c0.cpp',
                  'AutoRecover_0054b520.cpp',
                  'AutoRecover_005500a0.cpp',
                  'AutoRecover_00540630.cpp', 'AutoRecover_00541360.cpp',
                  'AutoRecover_004fd960.cpp',
                  'AutoRecover_00449060.cpp',
                  'AutoRecover_004490c0.cpp',
                  'AutoRecover_0049d450.cpp',
                  'AutoRecover_0049d480.cpp',
                  'AutoRecover_00598710.cpp',
                  'AutoRecover_00540560.cpp',
                  'AutoRecover_00450860.cpp',
                  'AutoRecover_007f6450.cpp',
                  'AutoRecover_00540d60.cpp',
                  'AutoRecover_00543100.cpp',
                  'AutoRecover_00543670.cpp',
                  'AutoRecover_0045ecc0.cpp',
                  'AutoRecover_0061f050.cpp',
                  'AutoRecover_0063c430.cpp',
                  'AutoRecover_005d31b0.cpp',
                  'AutoRecover_004edeb0.cpp',
                  'AutoRecover_004ee250.cpp',
                  'AutoRecover_004ef650.cpp',
                  'AutoRecover_006798b0.cpp',
                  'AutoRecover_00596f90.cpp', 'AutoRecover_005965c0.cpp',
                  'AutoRecover_0042b400.cpp', 'AutoRecover_00540440.cpp',
                  'AutoRecover_005571b0.cpp',
                  'AutoRecover_0062b5c0.cpp',
                  'AutoRecover_0048d0a0.cpp',
                  'AutoRecover_0053f580.cpp',
                  'AutoRecover_00547440.cpp',
                  'AutoRecover_00552830.cpp',
                  'AutoRecover_00667ec0.cpp',
                  'AutoRecover_00540b10.cpp',
                  'AutoRecover_00542e10.cpp', 'AutoRecover_00540830.cpp',
                  'AutoRecover_00543670.cpp', 'AutoRecover_00549050.cpp',
                  'AutoRecover_00551400.cpp', 'AutoRecover_00544780.cpp',
                  'AutoRecover_0048e170.cpp', 'AutoRecover_004d81c0.cpp',
                  'AutoRecover_00552160.cpp', 'AutoRecover_0069fc5a.cpp',
                  'AutoRecover_00547610.cpp', 'AutoRecover_004af270.cpp',
                  'AutoRecover_005e1d30.cpp', 'AutoRecover_005e1d40.cpp',
                  'AutoRecover_004aa9a0.cpp', 'AutoRecover_004d9610.cpp',
                  'AutoRecover_00541140.cpp', 'AutoRecover_00553380.cpp',
                  'NetworkID.cpp', 'AppUnit57C_2008Script.cpp', 'ClassStaticsHumanoid2008.cpp', 'AppUnit5B4SoundReflection.cpp', 'PhysicsService.cpp',
                  'EnumDescriptorRegistry.cpp', 'Lighting2008.cpp', 'SimJob2008.cpp',
                  'ReplicatorBases.cpp', 'NetworkPhysicsSenders2008.cpp',
                  'AppUnit424_2008ScriptContextTemplates.cpp', 'AppUnit418_2008Creators.cpp',
                  'AppUnit5BC_2008Visit.cpp', 'ScriptApp2008SoundType.cpp', 'NetworkSettings.cpp',
                  'BlockBlockContactStep.cpp', 'RenderSceneNew2008.cpp', 'RenderSceneBase2008.cpp',
                  'AdornRbxGfx.cpp', 'AdornRbxGfxCtor.cpp', 'AdornRbxGfx2d.cpp', 'AdornRbxGfx3.cpp',
                  'AdornRbxGfxShapes.cpp', 'MegaTextureProxyResolve2008.cpp', 'RenderMaterialNew.cpp',
                  'TextureProxyResolve2008.cpp', 'ViewNewMaterialFactorySurfaces.cpp',
                  'ViewNewFileMesh.cpp', 'ViewNewPartMaterial.cpp', 'ViewNewSurfaceMaterial2008.cpp',
                  'ViewRbxGfxLighting2008.cpp', 'ViewRbxGfxSkybox2008.cpp',
                  'AppUnit550AggregateChunk.cpp', 'RenderBaseMeshAccessors.cpp', 'ViewNewPartMesh2008.cpp',
                  'ViewNewPartUpdateMesh.cpp', 'V2_bevelPlain.cpp', 'RenderBaseMeshLevelLifetime2008.cpp',
                  'ClumpStageRecovery_0064cf10.cpp', 'ClumpStage2008.cpp', 'AppUnit668TreeStage2.cpp', 'SnapWeldCtors.cpp', 'Kernel2008.cpp', 'WorkspaceStep005a2580.cpp', 'AppUnit5E4PrimitiveParts.cpp', 'AppUnit5E4Primitive.cpp', 'SleepStage2008.cpp', 'AppUnit5E8_2008World.cpp', 'OgreVRbxFont.cpp', 'AdornRbxGfxBounds_0066fe30.cpp', 'AdornRbxGfxCylX_006726a0.cpp', 'ViewNewBrickMeshCtor.cpp') or any(
                      line.startswith('template class std::') and 'std::_' in line for line in source.read_text(errors='replace').splitlines()) or any(
                      symbol in source.read_text() for symbol in ('fn_00563090', 'fn_005630e0', 'fn_0056c590', 'fn_0056c650', 'fn_0041ad40', 'fn_0041b0f0', 'fn_00409f60', 'fn_004125d0', 'fn_00446110', 'fn_00481520', 'fn_004d7db0', 'fn_004d8320', 'fn_004dc6a0', 'fn_00502a70', 'fn_00540e20', 'fn_00541180', 'fn_005428f0', 'fn_00543610', 'fn_00550900', 'fn_00540f50', 'fn_0054e320', 'fn_00555350', 'fn_00568d40', 'fn_00596470')):
        source = stage_browser_source(name, source, OUT)
    if name in ('PartTools.cpp', 'HumanoidStates3.cpp', 'CMainFrameCommands.cpp','AppUnit614BoxSelect.cpp', 'AppUnit660_2008GroupDragTool.cpp', 'AppUnit660_2008PartDragTool.cpp', 'AutoJoint.cpp', 'AutoJointFrames.cpp', 'Humanoid2008Parts.cpp', 'ViewNewFileMesh.cpp', 'AppUnit560DebugProfile.cpp', 'FileSystem.cpp', 'CachedFileCheck.cpp', 'TextureProxyRender.cpp', 'ContentProviderSub00562730.cpp', 'UnifiedWidgetRecovery_00573570.cpp', 'Fn_004e2c80.cpp', 'Fn_004e3720.cpp', 'Guid.cpp', 'GuidItem.cpp', 'GuidRegistryConstructor.cpp', 'GuidRegistryInitialize.cpp', 'BrickColorProviders.cpp', 'BrickColorMapPopulation.cpp', 'ContactUnit2008Manager.cpp', 'AppUnit588_2008ChangeHistory.cpp', 'HumanoidStates3.cpp', 'AppUnit5A8_2008ScriptContext.cpp', 'LuaBridge2008Atomic.cpp', 'LuaBridge2008Instance.cpp', 'LuaBridge2008Signal.cpp', 'LuaBridge2008Yield.cpp', 'ScriptContextLifetime.cpp', 'ScriptContextServiceFind.cpp', 'ScriptContextRecovery_005aefa0.cpp', 'SerializerV2Load.cpp', 'ArchiveBinder.cpp') or name in ('DataModelInitialize.cpp', 'WorkspaceUpdate.cpp', 'DataModelStep.cpp', 'WorkspaceStep005a2580.cpp', 'Q3_RaiseHeartbeat.cpp', 'InstanceLifetime.cpp', 'DataModelLock.cpp', 'VerbContainer.cpp', 'VerbContainerLookup.cpp', 'Camera.cpp', 'AppUnit564_2008Type.cpp', 'NetworkPlayers.cpp', 'Humanoid2008.cpp', 'PartInstanceLifetime.cpp', 'WorkspaceServiceFind.cpp', 'WorldLifetime.cpp', 'AppUnit588_2008RootInstance.cpp', 'JointStage2008.cpp', 'Leaves2008StandardOut.cpp', 'AppUnit570_2008Reflection.cpp', 'ServiceLookup.cpp', 'AppUnit54C_2008RunService.cpp', 'Hopper.cpp', 'LocalBackpack2008.cpp', 'NetworkClientServer2008Client.cpp', 'NetworkClientServer2008Server.cpp', 'AppUnit57C_2008ModelInstance.cpp', 'ContactUnit2008PVInstance.cpp', 'InstanceSerialization.cpp', 'InstanceBaseCallbacks.cpp', 'AppUnit558_2008Instance.cpp', 'XmlNameValuePair.cpp', 'FactoryProductCreators2008.cpp', 'FactoryProductCreators2008Backpack.cpp', 'FactoryProductCreators2008Html.cpp', 'FactoryProductCreators2008Names.cpp', 'FactoryProductCreators2008Sound.cpp', 'Native_CreatorsDecalTextureMessage.cpp', 'GeneratedInit_Creators.cpp', 'StringConverterBasic.cpp', 'StringConverterTemplates2008.cpp', 'TypedPropertySpecializations2008.cpp', 'RefPropDescriptorGetRefValue.cpp', 'MetadataContainersLifetime.cpp', 'DragPrimitiveBounds.cpp', 'NetworkPlayer.cpp', 'UnifiedWidgetLayout.cpp', 'FamA_TreeSignals.cpp', 'FamA_NameLookup_00554290.cpp', 'PartInstanceCoordinate.cpp', 'BodyMovers.cpp', 'PartInstanceProperties.cpp', 'HumanoidCamera.cpp', 'ContactUnit2008Contact.cpp', 'WorldTicklePrimitive.cpp', 'PrimitiveState.cpp', 'PrimitiveLifetime.cpp', 'NativeWorkspaceClassNames.cpp', 'NativeClassNames.cpp', 'NameConstants2008.cpp', 'NameConstants2008B.cpp', 'NativeLinkClassNames.cpp', 'RocketControl.cpp', 'InstanceTreeSignals2008.cpp', 'Explosion.cpp', 'AppUnit628Explosion.cpp', 'AppUnit594_2008Decal.cpp', 'AppUnit634_2008Value.cpp', 'ValueDouble2008.cpp', 'Feature.cpp', 'SpawnLocation.cpp', 'FlagStand.cpp', 'GameSettings.cpp', 'SpecialShape.cpp', 'TimerService.cpp', 'DebrisService.cpp', 'Q3_FindController.cpp', 'SurfacePropDescriptor.cpp', 'Clump.cpp', 'AppUnit5E8_2008World.cpp', 'L2_Tiny_Forwarders.cpp', 'HitTestShapes.cpp', 'AutoRecover_00490a60.cpp', 'AutoRecover_004ee3b0.cpp', 'AutoRecover_004ee750.cpp', 'AutoRecover_004eedb0.cpp', 'AutoRecover_004ef150.cpp', 'AutoRecover_004ef7b0.cpp', 'AutoRecover_004db220.cpp', 'AutoRecover_004ee530.cpp', 'AutoRecover_004ef2b0.cpp', 'AutoRecover_0056c170.cpp', 'StopgapLuaPush2008.cpp', 'SerializerRoot.cpp', 'StatsService.cpp', 'AppUnit58CXmlSerializer.cpp', 'ContentProviderLoadContent.cpp', 'AppUnit5E4Primitive.cpp', 'StopgapServiceLookups2008.cpp', 'AutoRecover_004db220.cpp', 'AutoRecover_004f1a60.cpp', 'AppUnit66CAssemblyStage.cpp', 'SleepStage2008.cpp', 'SleepStageSub0064c8a0.cpp', 'SleepStageStepContacts.cpp', 'Flag.cpp', 'AppUnit48C_2008Services.cpp', 'ReflectionDescriptors.cpp', 'AppUnit49C_2008IdSerializerTemplates.cpp', 'InitStatics_NetworkServer.cpp', 'InitStatics_NetworkClient.cpp', 'AppUnit4A0ClientDescriptors.cpp', 'ReplicatorOnReceive2008.cpp', 'AppUnit4A0ServerDescriptors.cpp', 'Inferred_004b3dd0.cpp', 'ForceField.cpp', 'DataModelRenderPass2d.cpp'):
        text = source.read_text()
        lines = text.splitlines(keepends=True)
        if name == 'SerializerV2Load.cpp':
            old = '#include "../native-headers/v8xml/XmlElement.h"\n'
            if text.count(old) != 1:
                raise SystemExit(name + ' duplicate XmlElement include changed; review browser compatibility patch')
            text = text.replace(old, '')
            # Both defines come from this unit's native-flags line; set here too so a build without --native-profile keeps
            # the istream load 00593730 (otherwise compiled out and the link silently loses SerializerV2::load(istream&)).
            text = '#define NATIVE_INSTANCE_READ_DECLARED\n#define NATIVE_CONTENTPROVIDER_READCONTENT_DECLARED\n' + text
        elif name == 'GuidItem.cpp':
            removed = [line for line in lines if line.startswith('template class std::_Tmap_traits<')
                       or line.startswith('template class std::_Tree<')
                       or line.startswith('template class std::pair<std::_Tree<')]
            if len(removed) != 3:
                raise SystemExit(name + ' MSVC map instantiations changed; review browser compatibility patch')
            text = ''.join(line for line in lines if line not in removed)
        elif name == 'GuidRegistryConstructor.cpp':
            removed = [line for line in lines if line.startswith('template class std::')]
            if len(removed) != 4:
                raise SystemExit(name + ' MSVC map instantiations changed; review browser compatibility patch')
            text = ''.join(line for line in lines if line not in removed)
        elif name == 'GuidRegistryInitialize.cpp':
            pass
        elif name == 'HumanoidStates3.cpp':
            part_instance = '#include "v8datamodel/PartInstance.h"'
            stage = '#include "v8world/SimJobStage2008.h"'
            if text.count(part_instance) != 1 or text.count(stage) != 1:
                raise SystemExit(name + ' body/stage includes changed; review browser compatibility patch')
            text = text.replace(part_instance, '#define NATIVE_PRIMITIVE_NATIVE_BODY\n' + part_instance)
            text = text.replace(stage, '#include "v8world/MechanismTracker.h"\n#include "util/Units.h"\n' + stage)
            # MovingNoPhysicsBase::onStep 0066f2c0 blockers named in the unit: util/Units.h is not reached through its
            # includes, and the donor util/Velocity.h lacks the one-argument Velocity(const Vector3&) 0066eb30
            # (linear, rotational = Vector3::zero()); spell that constructor's two-argument equivalent.
            old = 'primitive->setVelocity(Velocity(velocity));'
            if text.count(old) != 1:
                raise SystemExit(name + ' onStep Velocity call changed; review browser compatibility patch')
            text = text.replace(old, 'primitive->setVelocity(Velocity(velocity, G3D::Vector3::zero()));')
        elif name in ('AutoJoint.cpp', 'AutoJointFrames.cpp'):
            # 2008 binds Part0/Part1/C0/C1 on JointInstance: GetSetImpl RTTI 0083e280 / 0083e294 names
            # JointInstance member pointers and Tool::setGrip 005ffb70 calls 005e44c0 on a Weld (JointInstance child).
            # These units carry the donor identity name AutoJoint; bind the same bodies and descriptors to JointInstance.
            if text.count('AutoJoint::') < 4:
                raise SystemExit(name + ' AutoJoint bodies changed; review browser source patch')
            text = text.replace('RBX::AutoJoint', 'RBX::JointInstance').replace('AutoJoint::', 'JointInstance::')
        elif name in ('AppUnit660_2008GroupDragTool.cpp', 'AppUnit660_2008PartDragTool.cpp'):
            # MSVC accepts the Named<MouseCommand, sX>::getName specialization after its first use; clang needs it
            # declared before that use. Declare it right after the name array (definition unchanged).
            tool = 'GroupDragTool' if 'Group' in name else 'PartDragTool'
            decl = '\tchar s' + tool + '[] = "' + tool + '";\n'
            if text.count(decl) != 1:
                raise SystemExit(name + ' tool name array changed; review browser source patch')
            text = text.replace(decl, decl + '\ttemplate<> const Name& Named<MouseCommand, s' + tool + '>::getName() const;\n', 1)
        elif name == 'PartTools.cpp':
            # Same MSVC ordering: FillTool::onMouseDown uses getName() before the Named<PartTool, sX>::getName
            # specializations at the end of the unit. Declare them after the name arrays (definitions unchanged).
            decl = 'char sModelSetPrimaryPartTool[] = "ModelSetPrimaryPart";\n'
            if text.count(decl) != 1:
                raise SystemExit(name + ' tool name arrays changed; review browser source patch')
            text = text.replace(decl, decl + ''.join('template<> const Name& Named<PartTool, s' + t + '>::getName() const;\n'
                                                     for t in ('FillTool', 'DropperTool', 'ModelSetPrimaryPartTool')), 1)
        elif name == 'AppUnit614BoxSelect.cpp':
            # selection-iterators/Selection.h derives its output iterators from MSVC's std::_Outit
            # (std::iterator<output_iterator_tag, void, void, void, void>); MSVC also binds the xyxy temporary
            # to getMouseInstances' non-const Rect2D&. Same objects in both cases.
            inc = '#include "v8datamodel/Selection.h"\n'
            call = 'getMouseInstances(instances, uiEvent, G3D::Rect2D::xyxy(mouseDownView.x, mouseDownView.y, mouseCurrentView.x, mouseCurrentView.y));'
            if text.count(inc) != 1 or text.count(call) != 1:
                raise SystemExit(name + ' Selection include or box call changed; review browser source patch')
            text = text.replace(inc, '#include <iterator>\nnamespace std { typedef iterator<output_iterator_tag, void, void, void, void> _Outit; }\n' + inc, 1)
            text = text.replace(call, '{ G3D::Rect2D selectBox = G3D::Rect2D::xyxy(mouseDownView.x, mouseDownView.y, mouseCurrentView.x, mouseCurrentView.y); getMouseInstances(instances, uiEvent, selectBox); }', 1)
        elif name in ('CachedFileCheck.cpp', 'TextureProxyRender.cpp'):
            # MSVC CRT spellings _stat/_unlink (+ <io.h>); POSIX stat/unlink are the same calls here.
            old = '#include <sys/stat.h>'+chr(10)
            if text.count(old) != 1:
                raise SystemExit(name + ' sys/stat include changed; review browser source patch')
            text = text.replace('#include <io.h>'+chr(10), '', 1)
            text = text.replace(old, old + '#include <unistd.h>'+chr(10)+'#define _stat stat'+chr(10)+'#define _unlink unlink'+chr(10), 1)
            # MSVC std::exception(const char*) message ctor; libc++ has none. runtime_error keeps what() for catch (std::exception&).
            text = text.replace('throw std::exception("unknown texture format")', 'throw std::runtime_error("unknown texture format")')
            text = text.replace(old, old + '#include <stdexcept>'+chr(10), 1)
        elif name == 'FileSystem.cpp':
            # The unit ends by instantiating MSVC's ATL::CPathT/CStringT/CSimpleStringT/ChTraitsCRT templates (their bodies are
            # part of the 2008 object); the browser ATL (browser-mfc) is not those templates. Drop only these lines.
            lines = text.split(chr(10))
            kept = [line for line in lines if not line.startswith('template class ATL::')]
            if len(lines) - len(kept) != 4:
                raise SystemExit(name + ' ATL template instantiations changed; review browser source patch')
            text = chr(10).join(kept)
        elif name == 'AppUnit560DebugProfile.cpp':
            # G3D 6.09 declares RegistryUtil only under G3D_WIN32; declare the same class for the browser build
            # (BrowserPlatformCompat.cpp: readString finds no registry and returns false).
            old = '#include <G3D/RegistryUtil.h>'
            if text.count(old) != 1:
                raise SystemExit(name + ' RegistryUtil include changed; review browser source patch')
            text = text.replace(old, old + chr(10) + 'namespace G3D { class RegistryUtil { public: static bool readString(const std::string& key, std::string& valueData); }; }')
        elif name == 'ContentProviderSub00562730.cpp':
            # MSVC ifstream(name, mode, _SH_DENYNO) share-mode overload: libc++ has none and the Emscripten file
            # system has no share modes, so open with name and mode only.
            old = 'std::ios::in | std::ios::binary, _SH_DENYNO)'
            if text.count(old) != 1:
                raise SystemExit(name + ' ifstream share mode changed; review browser source patch')
            text = text.replace(old, 'std::ios::in | std::ios::binary)')
            # copyStream is the out-of-line boost::iostreams copy_impl 0055f4f0 (ContentProviderRequestContentString.cpp
            # calls boost::iostreams::copy for the same 00562730 body); call it through boost with the same chunk size.
            call = 'copyStream(file, data, 0x1000);'
            if text.count(call) != 1:
                raise SystemExit(name + ' copyStream call changed; review browser source patch')
            text = text.replace(call, 'boost::iostreams::copy(file, data, 0x1000);')
            text = text.replace('#include <fstream>', '#include <boost/iostreams/copy.hpp>' + chr(10) + '#include <fstream>', 1)
        elif name == 'UnifiedWidgetRecovery_00573570.cpp':
            # GuiItem::getFocus is never emitted out of line (focus +0x134 read inline at 00574cbf); give this unit the
            # same unit-local inline definition GuiItem.cpp uses.
            old = '#include "gui/Gui.h"' + chr(10) + 'namespace RBX {' + chr(10)
            if text.count(old) != 1:
                raise SystemExit(name + ' include block changed; review browser source patch')
            text = text.replace(old, old + 'inline GuiItem* GuiItem::getFocus() { return focus.get(); }' + chr(10))
        elif name == 'ViewNewFileMesh.cpp':
            # RenderBaseMesh.h pulls in X11 (#define Status int) right before util/NativeContentProvider.h declares
            # ContentProvider::Status; include it first and drop the X11 macro so the provider enum parses.
            old = '#include "ViewNew/FileMesh.h"'
            if text.count(old) != 1:
                raise SystemExit(name + ' FileMesh include changed; review browser source patch')
            text = text.replace(old, '#include "ViewNew/RenderBaseMesh.h"' + chr(10) + '#undef Status' + chr(10) + old)
            # Browser-only load guard (12-13): a missing/non-text mesh (fetch refused, HTML error body, binary
            # "version 2.00") left numFaces uninitialised; the face loop then grew the vertex pool until malloc
            # failed and G3D BufferPool::flushPool corrupted the heap (memory access out of bounds in
            # Mesh::allocVertex, ~1 in 4 Thrillville loads). Fail the mesh like the client does for a bad file.
            old = ('FILE* f = fopen(filename.c_str(), "r");\n\t\t\t\tfscanf(f, "version 1.00\\n");\n'
                   '\t\t\t\tint numFaces;\n\t\t\t\tfscanf(f, "%d\\n", &numFaces);\n')
            new = ('FILE* f = fopen(filename.c_str(), "r");\n\t\t\t\tif (!f) return false;\n'
                   '\t\t\t\tfscanf(f, "version 1.00\\n");\n\t\t\t\tint numFaces = 0;\n'
                   '\t\t\t\tif (fscanf(f, "%d\\n", &numFaces) != 1 || numFaces < 0 || numFaces > 1000000) { fclose(f); return false; }\n')
            if text.count(old) != 1:
                raise SystemExit(name + ' mesh header parse changed; review browser source patch')
            text = text.replace(old, new)
        elif name == 'Humanoid2008Parts.cpp':
            # Same 005e4450.. setters as above, called through the donor AutoJoint name; bind them to JointInstance.
            old = 'static inline AutoJoint* asAutoJoint(const boost::shared_ptr<JointInstance>& joint)'
            body = 'return static_cast<AutoJoint*>(joint.get());'
            if text.count(old) != 1 or text.count(body) != 1:
                raise SystemExit(name + ' asAutoJoint changed; review browser source patch')
            text = text.replace(old, 'static inline JointInstance* asAutoJoint(const boost::shared_ptr<JointInstance>& joint)')
            text = text.replace(body, 'return joint.get();')
        elif name in ('Fn_004e2c80.cpp', 'Fn_004e3720.cpp'):
            # 00972758 is one global: these units call it meshBevel, NativeGlobalData2008.cpp defines it as
            # RBX::ViewNew::currentBevel (set to 0.065 by BrickMesh::create around the bevel build). Bind the name.
            old = next((l for l in lines if l.startswith('extern float meshBevel;')), None)
            if old is None or text.count(old) != 1:
                raise SystemExit(name + ' meshBevel declaration changed; review browser source patch')
            text = text.replace(old, 'namespace RBX { namespace ViewNew { extern float currentBevel; } }\n'
                                     '#define meshBevel RBX::ViewNew::currentBevel\n')
        elif name == 'CMainFrameCommands.cpp':
            anchor = '#include <G3D/Vector2int16.h>\n'
            if text.count(anchor) != 1:
                raise SystemExit(name + ' includes changed; review browser source patch')
            # X11/X.h (reached through the browser GL headers) defines DestroyAll as 0, hiding the XTP member.
            text = text.replace(anchor, anchor + '#undef DestroyAll\n')
        elif name == 'AppUnit49C_2008IdSerializerTemplates.cpp':
            removed = [line for line in lines if line.startswith('template class std::') and 'std::_' in line]
            if len(removed) != 18:
                raise SystemExit(name + ' MSVC template instantiations changed; review browser compatibility patch')
            kept = []
            statement = []
            for line in lines:
                if statement:
                    statement.append(line)
                    if ';' in line:
                        if 'std::_' not in ''.join(statement):
                            kept.extend(statement)
                        statement = []
                elif line.startswith('template class std::'):
                    statement.append(line)
                    if ';' in line:
                        if 'std::_' not in line:
                            kept.append(line)
                        statement = []
                else:
                    kept.append(line)
            text = ''.join(kept)
            text = '#define NATIVE_GUID_REGISTRY_LOOKUP\n' + text
        elif name == 'ReflectionDescriptors.cpp':
            marker = '// ---------------------------------------------------------------------------------------------------------------\n// RBX::worker_thread rows'
            if text.count(marker) != 1:
                raise SystemExit(name + ' platform-specific tail changed; review browser source selection')
            text = text.split(marker, 1)[0]
            text = remove_function(text,
                'void PropertyDescriptor::read(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const', name)
        elif name == 'AppUnit48C_2008Services.cpp':
            removed = [line for line in lines if line.startswith('template class std::_Vector_iterator<')]
            if len(removed) != 1:
                raise SystemExit(name + ' MSVC iterator instantiation changed; review browser compatibility patch')
            text = ''.join(line for line in lines if line not in removed)
        elif name == 'Flag.cpp':
            replacements = {
                '#include "../native-headers/v8datamodel/PartInstance.h"\n': '#include "v8datamodel/PartInstance.h"\n',
                '#include "../native-headers/v8datamodel/TimerService.h"\n': '#include "v8datamodel/TimerService.h"\n',
                '#include "../native-headers/v8datamodel/FlagStandService.h"\n': '#include "v8datamodel/FlagStandService.h"\n',
                '#include "../native-headers/v8datamodel/FlagStand.h"\n': '#include "v8datamodel/FlagStand.h"\n',
            }
            for old, new in replacements.items():
                if text.count(old) != 1:
                    raise SystemExit(name + ' duplicate native header include changed; review browser compatibility patch')
                text = text.replace(old, new)
            text = remove_function(text, 'void Flag::onChildAdded(Instance* instance)', name)
            text = remove_function(text,
                'void Flag::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)', name)
        elif name in ('AppUnit66CAssemblyStage.cpp', 'SleepStage2008.cpp', 'SleepStageSub0064c8a0.cpp', 'SleepStageStepContacts.cpp'):
            old = '#include "v8world/SimJobStage2008.h"'
            if text.count(old) != 1:
                raise SystemExit(name + ' SimJobStage include changed; review browser compatibility patch')
            text = text.replace(old, '#include "v8world/MechanismTracker.h"\n' + old)
            # SleepStage::stepContacts 0064c280 keeps the 2008 test: `!dragging && !flag+0xab` per primitive. +0xab is
            # the PartInstance CanCollide property (setCanSleep 005e75e0, inverted); +0xac is the Humanoid torso flag.
        elif name == 'ArchiveBinder.cpp':
            removed = [line for line in lines if line.startswith('template class std::')]
            if len(removed) != 7:
                raise SystemExit(name + ' MSVC template instantiations changed; review browser compatibility patch')
            text = ''.join(line for line in lines if line not in removed)
        elif name == 'Guid.cpp':
            marker = 'namespace RBX {\nint Guid::compare(const Guid* a, const Guid* b)'
            if text.count(marker) != 1:
                raise SystemExit('Guid::compare body changed; review browser compatibility patch')
            text = '#include "util/Guid.h"\n' + marker + text.split(marker, 1)[1]
        elif name == 'DataModelInitialize.cpp':
            removed = [line for line in lines if line.startswith('template class std::_Vector_')]
            if len(removed) != 2:
                raise SystemExit('DataModelInitialize.cpp iterator instantiations changed; review browser compatibility patch')
            text = ''.join(line for line in lines if line not in removed)
        elif name == 'WorkspaceUpdate.cpp':
            marker = '#ifdef NATIVE_WORKSPACE_STATSCREATE_PENDING'
            if text.count(marker) != 1:
                raise SystemExit('WorkspaceUpdate provider hook changed; review browser compatibility patch')
            text = text.replace(marker, '#if 1', 1)
            stats = 'if (Stats::StatsService* stats = newProvider->create<Stats::StatsService>())'
            if text.count(stats) != 1:
                raise SystemExit('WorkspaceUpdate stats subtree changed; review browser compatibility patch')
            text = text.replace(stats, '// Browser defers diagnostics item until recovered constructor is available.\n' + stats, 1)
            text = remove_function(text, stats, name)
        elif name == 'ForceField.cpp':
            # 2008 advances the sparkle by one per render (render3dAdorn); the 2008 view rendered once per 30 Hz step
            # (30FpsThrottle on). The browser can render faster, so advance by the sim steps since the last rendered frame
            # (rbx_render sets it; always 1 with the 30 fps cap, which is the 2008 behaviour).
            old = '\t\t\tsparkleCycle = (sparkleCycle + 1) % 30;\n'
            if text.count(old) != 1:
                raise SystemExit('ForceField sparkle step changed; review browser compatibility patch')
            text = text.replace(old, '\t\t\tsparkleCycle = (sparkleCycle + rbxBrowserFrameSteps) % 30;\n', 1)
            text = text.replace('namespace RBX', 'extern "C" int rbxBrowserFrameSteps;\nnamespace RBX', 1)
        elif name == 'DataModelRenderPass2d.cpp':
            # 2008 renderPass2d 0057a1b0 takes the outline colour from 0x514a20 (Color3::gray, static 0.5 grey at
            # 0x973758) with alpha 1.0 (call at 0x57a522, then fld1). The recovered body reads Vector3::minFinite()
            # (identical-folded address), which draws a black outline.
            old = 'G3D::Color4(G3D::Color3(m.x, m.y, m.z), 1.0f)'
            if text.count(old) != 1:
                raise SystemExit('DataModelRenderPass2d outline colour changed; review browser compatibility patch')
            text = text.replace(old, 'G3D::Color4(G3D::Color3::gray(), 1.0f)', 1)
        elif name == 'AppUnit54C_2008RunService.cpp':
            # 2008 RunService::run 0044f170 is `push 1; call setRunState 00554da0; ret` with no guard. The header's inline
            # run() checks a later-donor `runDisabled` that no 2008 code writes (ctor 00556b00 leaves it untouched), so on
            # the Wasm heap it held garbage and Run() silently did nothing: no physics. Zeroing it here makes the inline
            # run() equal 0044f170.
            old = '\t\t  stopRequested(false)\n'
            if text.count(old) != 1:
                raise SystemExit('AppUnit54C RunService ctor initializer list changed; review browser compatibility patch')
            text = text.replace(old, '\t\t  stopRequested(false),\n\t\t  runDisabled(false)\n', 1)
        elif name == 'Q3_RaiseHeartbeat.cpp':
            include = '#include "util/RunStateOwner.h"\n'
            call = '\t\tevent_Heartbeat.fire(this, step);'
            if text.count(include) != 1 or text.count(call) != 1:
                raise SystemExit('Q3 heartbeat descriptor reference changed')
            text = text.replace(include, include +
                'namespace RBX { extern Reflection::SignalDesc<RunService, void(float)> event_Heartbeat; }\n', 1)
            text = text.replace(call, '\t\tRBX::event_Heartbeat.fire(this, step);')
        elif name == 'DataModelStep.cpp':
            old = 'struct Fn00578ca0Run { void stepped(float dt); void heartbeat(float dt); };'
            if text.count(old) != 1:
                raise SystemExit('DataModelStep RunService bridge changed; review browser compatibility patch')
            text = text.replace(old, '')
            old = '''struct Fn00578ca0Array {   // INFERRED: G3D::Array<Vector4> copy; copy constructor is 00496ef0, destructor frees the data
    void* data; char rest[8];
    Fn00578ca0Array(const Fn00578ca0Array& src);   // 00496ef0
    ~Fn00578ca0Array() { fn_00507d20(data); }
};
struct Fn00578ca0State {   // INFERRED: copy of the shared state (array + two flags), copy constructor inline in 00578ca0
    Fn00578ca0Array array; bool flagA; bool flagB;
    Fn00578ca0State(const Fn00578ca0State& s) : array(s.array), flagA(s.flagA), flagB(s.flagB) {}
};'''
            new = '''struct Fn00578ca0State {   // INFERRED: G3D array plus two flags from shared state at 00577690
    G3D::Array<G3D::Vector4> array; bool flagA; bool flagB;
    Fn00578ca0State(const Fn00578ca0State& s) : array(s.array), flagA(s.flagA), flagB(s.flagB) {}
};'''
            if text.count(old) != 1:
                raise SystemExit('DataModelStep render state layout changed; review browser compatibility patch')
            text = text.replace(old, new)
            text = text.replace('#include "v8datamodel/DataModel.h"',
                                '#include "v8datamodel/DataModel.h"\n#include "G3D/Array.h"\n#include "G3D/Vector4.h"\n#include <cstdint>', 1)
            old = 'struct Fn00578ca0WsStep { double stepWith(float dt, Fn00578ca0State* s); };          // 005a2580 (INFERRED signature)'
            if text.count(old) != 1:
                raise SystemExit('DataModelStep Workspace bridge changed; review browser compatibility patch')
            text = text.replace(old, '')
            old = 'struct Fn00578e50Backpack { void onHeartbeat(); };'
            if text.count(old) != 1:
                raise SystemExit('DataModelStep LocalBackpack bridge changed; review browser compatibility patch')
            text = text.replace(old, '')
            text = text.replace('#include "v8datamodel/Workspace.h"',
                                '#include "v8datamodel/Workspace.h"\nnamespace RBX { typedef DescendantAdded DescendentAdded; typedef DescendantRemoving DescendentRemoving; }\n#include "v8datamodel/LocalBackpack.h"', 1)
            for old, new in [
                ('((Fn00578ca0Run*)runService.get())->stepped(dt);', 'runService->raiseStepped(dt);'),
                ('((Fn00578ca0Run*)runService.get())->heartbeat(dt);', 'runService->raiseHeartbeat(dt);'),
                ('((Fn00578e50Backpack*)localBackpack.get())->onHeartbeat();', 'localBackpack->onHeartbeat();'),
                ('((Fn00578ca0WsStep*)workspace.get())->stepWith(dt, &state);',
                 'workspace->step(dt, static_cast<int>(reinterpret_cast<std::uintptr_t>(&state)));')]:
                if text.count(old) != 1:
                    raise SystemExit('DataModelStep RunService call changed; review browser compatibility patch')
                text = text.replace(old, new)
        elif name == 'WorkspaceStep005a2580.cpp':
            old = '#include "v8datamodel/Workspace.h"'
            if text.count(old) != 1:
                raise SystemExit('WorkspaceStep Workspace include changed')
            text = text.replace(old, '#ifdef Always\n#undef Always\n#endif\n' + old, 1)
            old = '#include "v8datamodel/PartInstance.h"'
            if text.count(old) != 1:
                raise SystemExit('WorkspaceStep PartInstance include changed')
            text = text.replace(old, '#ifdef Always\n#undef Always\n#endif\n' + old, 1)
        elif name == 'HitTestShapes.cpp':
            text = remove_function(text,
                'bool HitTest::hitTest(const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)', name)
        elif name == 'StopgapLuaPush2008.cpp':
            old = 'Reflection::BoundProp<double, 1> DoubleValue::desc_Value('
            if text.count(old) != 1:
                raise SystemExit(name + ' DoubleValue specialization changed; review browser source patch')
            text = text.replace(old, 'template<> ' + old)
            start = '// STOPGAP: Value.cpp omitted DoubleValue ("NumberValue") desc_Value static initializer\n'
            end = '// Beats mis-aliased 0049fc50.obj'
            if text.count(start) != 1 or text.count(end) != 1:
                raise SystemExit(name + ' duplicate descriptor provider changed; review browser source patch')
            before, remainder = text.split(start, 1)
            _, after = remainder.split(end, 1)
            text = before + end + after
            # The 2008 Part0/Part1/C0/C1 descriptors are AutoJoint's (AutoJoint.cpp prop_Part0/prop_Part1,
            # AutoJointFrames.cpp prop_C0 0097ab3c / prop_C1 0097ab90). These STOPGAP JointInstance copies bind setters
            # with no 2008 body, so loading a Motor/Snap through them leaves the joint unattached.
            joint_start = 'static Reflection::RefPropDescriptor<JointInstance, PartInstance> prop_Joint_Part0('
            joint_end = '"C1", "Data", &JointInstance::getC1, &JointInstance::setC1, Reflection::PropertyDescriptor::STANDARD);\n'
            if text.count(joint_start) != 1 or text.count(joint_end) != 1:
                raise SystemExit(name + ' JointInstance stopgap descriptors changed; review browser source patch')
            before, remainder = text.split(joint_start, 1)
            _, after = remainder.split(joint_end, 1)
            text = before + after
            text = remove_function(text,
                'template<>\nbool XmlNameValuePair::isValueType<std::string>() const', name)
            text = remove_function(text,
                'void DragUtilities::unJoinFromOutsiders(const std::vector<boost::weak_ptr<PartInstance> >&)', name)
            text = remove_function(text,
                'const UserInputBase* PlayerController::getHardwareDevice() const', name)
        elif name == 'AppUnit5A8_2008ScriptContext.cpp':
            replacements = [
                ('InterlockedExchange(reinterpret_cast<volatile long*>(&exeState), 1)', '__atomic_exchange_n(reinterpret_cast<volatile long*>(&exeState), 1, __ATOMIC_SEQ_CST)'),
                ('InterlockedExchange(reinterpret_cast<volatile long*>(&exeState), 0)', '__atomic_exchange_n(reinterpret_cast<volatile long*>(&exeState), 0, __ATOMIC_SEQ_CST)'),
                ('InterlockedIncrement(&timedOutScripts)', '__atomic_add_fetch(&timedOutScripts, 1, __ATOMIC_SEQ_CST)'),
                ('InterlockedDecrement(&timedOutScripts)', '__atomic_sub_fetch(&timedOutScripts, 1, __ATOMIC_SEQ_CST)'),
            ]
            for old, new in replacements:
                if text.count(old) != 1:
                    raise SystemExit(name + ' timeout atomic changed; review browser compatibility patch')
                text = text.replace(old, new)
        elif name == 'LuaBridge2008Atomic.cpp':
            names = [
                ('Color3Bridge', 'G3D::Color3'),
                ('Vector3Bridge', 'G3D::Vector3'),
                ('BrickColorBridge', 'BrickColor'),
                ('CoordinateFrameBridge', 'G3D::CoordinateFrame'),
            ]
            for bridge, value in names:
                old = 'template<>\nint ' + bridge + '::on_index('
                new = 'template<>\nint Bridge<' + value + ', true>::on_index('
                if text.count(old) != 1:
                    raise SystemExit(name + ' ' + bridge + ' specialization changed')
                text = text.replace(old, new)
        elif name == 'LuaBridge2008Instance.cpp':
            for bridge in ('ObjectBridge::on_index(', 'ObjectBridge::on_newindex('):
                base = 'Bridge<boost::shared_ptr<Reflection::DescribedBase>, false>::' + bridge.split('::',1)[1]
                if text.count(bridge) != 1:
                    raise SystemExit(name + ' ' + bridge + ' specialization changed')
                text = text.replace(bridge, base)
            # 0061bda0 names the class through the object's descriptor ([obj+8]->name); the static
            # DescribedBase::classDescriptor() is the root descriptor and would print <<<ROOT>>>.
            if text.count('->classDescriptor().name.c_str()') != 3:
                raise SystemExit(name + ' class-name error messages changed')
            text = text.replace('->classDescriptor().name.c_str()', '->getDescriptor().name.c_str()')
            lines = text.splitlines(keepends=True)
            removed = [line for line in lines if line.startswith('template ContentId Reflection::TypedPropertyDescriptor<ContentId>::getValue(')]
            if len(removed) != 1:
                raise SystemExit(name + ' duplicate ContentId getValue provider changed')
            text = ''.join(line for line in lines if line not in removed)
        elif name == 'LuaBridge2008Signal.cpp':
            replacements = [
                ('SignalBridge::on_index(', 'Bridge<boost::shared_ptr<Reflection::SignalInstance>, false>::on_index('),
                ('SignalBridge::on_newindex(', 'Bridge<boost::shared_ptr<Reflection::SignalInstance>, false>::on_newindex('),
                ('SignalConnectionBridge::on_index(', 'Bridge<boost::signals::connection, true>::on_index('),
                ('const type_info& argType', 'const std::type_info& argType'),
            ]
            for old, new in replacements:
                if text.count(old) != 1:
                    raise SystemExit(name + ' specialization changed: ' + old)
                text = text.replace(old, new)
            lines = text.splitlines(keepends=True)
            removed = [line for line in lines if line.startswith('template class std::_Vector_const_iterator<')]
            if len(removed) != 1:
                raise SystemExit(name + ' MSVC iterator instantiation changed')
            text = ''.join(line for line in lines if line not in removed)
        elif name in ('LuaBridge2008Yield.cpp', 'ScriptContextLifetime.cpp'):
            if name == 'LuaBridge2008Yield.cpp':
                old = '#include \"LuaBridge2008/LuaYieldingThreads2008.h\"'
                if text.count(old) != 1 or text.count('YieldingThreads2008') != 12:
                    raise SystemExit(name + ' recovered YieldingThreads body changed')
                text = text.replace(old, '#include \"script/ScriptEvent.h\"')
                text = text.replace('YieldingThreads2008', 'YieldingThreads')
                expected = 3
            else:
                expected = 7
            lines = text.splitlines(keepends=True)
            removed = [line for line in lines if line.startswith('template class std::')]
            if len(removed) != expected:
                raise SystemExit(name + ' MSVC container instantiations changed')
            text = ''.join(line for line in lines if line not in removed)
        elif name == 'ScriptContextServiceFind.cpp':
            old = 'extern template boost::shared_ptr<RBX::Instance>::~shared_ptr();\n'
            if text.count(old) != 1:
                raise SystemExit(name + ' shared_ptr destructor declaration changed')
            text = text.replace(old, '')
        elif name == 'ScriptContextRecovery_005aefa0.cpp':
            pass
        elif name == 'SerializerRoot.cpp':
            old = '#include \"../native-headers/v8xml/XmlElement.h\"\n'
            if text.count(old) != 1:
                raise SystemExit(name + ' duplicate XmlElement include changed; review browser compatibility patch')
            text = text.replace(old, '')
        elif name == 'StatsService.cpp':
            old = 'Arg1 default1, Security security)'
            if text.count(old) != 1:
                raise SystemExit(name + ' template security type changed; review browser compatibility patch')
            text = text.replace(old, 'Arg1 default1, Reflection::FunctionDescriptor::Security security)')
        elif name == 'AppUnit58CXmlSerializer.cpp':
            declaration = 'extern std::string legacyHash(std::string);'
            call = 'legacyHash(contentId.toString())'
            if text.count(declaration) != 1 or text.count(call) != 1:
                raise SystemExit(name + ' legacy hash adapter changed; review browser compatibility patch')
            text = text.replace(declaration, '')
            text = text.replace(call, 'RBX::MD5Hasher::convertToLegacyHash(contentId.toString())')
        elif name == 'ContentProviderLoadContent.cpp':
            start = 'namespace RBX {\n'
            lookup = '        if (found != contentCache.end()) return &found->second;\n    }\n    if (id.isAsset()) {'
            if text.count(start) != 1 or text.count(lookup) != 1:
                raise SystemExit(name + ' browser embedded-cache insertion changed; review compatibility patch')
            text = text.replace(start, start + '\tboost::shared_ptr<const std::string> getBrowserEmbeddedContent(const ContentId&);\n')
            text = text.replace(lookup, '        if (found != contentCache.end()) return &found->second;\n    }\n    boost::shared_ptr<const std::string> embedded = getBrowserEmbeddedContent(id);\n    if (embedded) {\n        boost::mutex::scoped_lock lock(contentCacheMutex);\n        CachedContent& content = contentCache[id];\n        content.data = embedded;\n        return &content;\n    }\n    if (id.isAsset()) {')
        elif name == 'AppUnit5E4Primitive.cpp':
            for signature in (
                'void Primitive::onNewTouch(Primitive* p0, Primitive* p1)',
                'float Primitive::computeJointK() const',
                'Contact* Primitive::getFirstContact()',
                'RigidJoint* Primitive::getFirstRigidAt(Edge* start)',
                'Joint* Primitive::getJoint(Primitive* p0, Primitive* p1)'):
                # The s4c dedup (df867cf8e9) already dropped some of these from the source; strip only what is left.
                # setSurfaceType 005e7850 stays: since that dedup this unit is its only native body, and without it
                # the 2007-layout donor App__v8world__Primitive.o is pulled and overwrites geometry (+0x9c).
                if text.count(signature) == 1:
                    text = remove_function(text, signature, name)
        elif name == 'StopgapServiceLookups2008.cpp':
            text = remove_function(text, 'extern \"C\" RBX::ControllerService* __fastcall fn_0045de20(const RBX::ServiceProvider* self, int)', name)
            text = remove_function(text, 'extern \"C\" RBX::ControllerService* fn_005a3330(const RBX::Instance* context)', name)
        elif name == 'AppUnit588_2008ChangeHistory.cpp':
            start = 'namespace std {\ntemplate<> __forceinline boost::checked_deleter<RBX::HistoryRecord> for_each('
            end = '\n}\n\nvoid RBX::ChangeHistoryService::reset()'
            if text.count(start) != 1 or text.count(end) != 1:
                raise SystemExit(name + ' MSVC checked-iterator adapter changed; review browser compatibility patch')
            before, rest = text.split(start, 1)
            _, after = rest.split(end, 1)
            text = before + 'void RBX::ChangeHistoryService::reset()' + after
            duplicates = (
                'RBX::HistoryItem::HistoryItem(ChangeHistoryService* owner, boost::shared_ptr<Instance> instance)',
                'RBX::HistoryItem* RBX::HistoryRecord::get(boost::shared_ptr<Instance> instance)',
                'RBX::HistoryRecord::HistoryRecord(ChangeHistoryService* owner)',
                'void RBX::HistoryItem::captureProperty(const Reflection::PropertyDescriptor* property)',
                'void RBX::HistoryItem::applyProperty(',
                'void RBX::HistoryItem::unplayProperty(',
                'void RBX::HistoryRecord::play()',
                'void RBX::HistoryRecord::unplay()',
                'RBX::HistoryItem::HistoryItem() : kind(0)',
                'void RBX::HistoryItem::mergeProperty(',
                'bool RBX::HistoryRecord::empty()',
                'void RBX::HistoryRecord::merge(HistoryRecord* source)',
                'void RBX::ChangeHistoryService::commit(const char* name)',
                'void RBX::ChangeHistoryService::prepare()',
                'void RBX::ChangeHistoryService::mergeFirst()',
                'void RBX::ChangeHistoryService::play()',
                'void RBX::ChangeHistoryService::unplay()',
                'bool RBX::ChangeHistoryService::queryPlay(std::string& result, int count)',
                'bool RBX::ChangeHistoryService::queryUnplay(std::string& result, int count)',
                'template<> Reflection::ClassDescriptor& Reflection::Described<ChangeHistoryService, sChangeHistoryService,',
                'template<> ChangeHistoryService* ServiceProvider::find<ChangeHistoryService>(const Instance* context)',
                'void recordCameraHistory(const char* name, const Instance* context)',
                'void RBX::ChangeHistoryService::onHistoryAdded(boost::shared_ptr<Instance> instance)',
                'void RBX::ChangeHistoryService::onHistoryRemoving(boost::shared_ptr<Instance> instance)',
                'void RBX::ChangeHistoryService::onHistoryChanged(boost::shared_ptr<Instance> instance,',
                'void RBX::ChangeHistoryService::setEnabled(bool value)',
                'void RBX::ChangeHistoryService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)',
                'void RBX::ChangeHistoryService::start()',
                'void ChangeHistoryService::initializeBase()',
            )
            for signature in duplicates:
                text = remove_function(text, signature, name)
        elif name == 'ContactUnit2008Manager.cpp':
            duplicate_g3d = [line for line in lines if line.startswith('template void G3D::Array<RBX::Contact*>::')]
            vendor_templates = [line for line in lines if line.startswith('template class G3D::Array<RBX::Contact *>;')
                                or line.startswith('template class G3D::Array<RBX::Primitive const *>;')
                                or line.startswith('template class std::_Tree<')
                                or line.startswith('template class std::allocator<')]
            if len(duplicate_g3d) != 2 or len(vendor_templates) != 5:
                raise SystemExit(name + ' explicit instantiations changed; review browser compatibility patch')
            text = ''.join(line for line in lines if line not in duplicate_g3d + vendor_templates)
        elif name in ('BrickColorProviders.cpp', 'BrickColorMapPopulation.cpp'):
            removed = [line for line in lines if line.startswith('template class std::_Tree<')
                       or line.startswith('template class std::allocator<')
                       or line.startswith('template class std::vector<RBX::BrickColor')
                       or line.startswith('template class std::_Vector_')]
            expected = 6 if name == 'BrickColorProviders.cpp' else 5
            if len(removed) != expected:
                raise SystemExit(name + ' MSVC container instantiations changed; review browser compatibility patch')
            text = ''.join(line for line in lines if line not in removed)
            if name == 'BrickColorMapPopulation.cpp':
                old = 'G3D::Color3 paletteColor = map2[iter->number];'
                if text.count(old) != 1:
                    raise SystemExit(name + ' Color4-to-Color3 conversion changed; review browser compatibility patch')
                text = text.replace(old, 'G3D::Color4 paletteColor4 = map2[iter->number];\n\t\t\tG3D::Color3 paletteColor(paletteColor4.r, paletteColor4.g, paletteColor4.b);')
        elif name == 'AutoRecover_00490a60.cpp':
            declaration = 'extern "C" void __fastcall fn_00422c60(void* self, int unusedEdx);'
            calls = 'fn_00422c60(&a1, 0);'
            if text.count(declaration) != 1 or text.count(calls) != 2:
                raise SystemExit(name + ' fastcall adapter changed; review browser ABI patch')
            text = text.replace(declaration,
                                'extern "C" void __fastcall fn_00422c60(void* self);')
            text = text.replace(calls, 'fn_00422c60(&a1);')
        elif name in ('AutoRecover_004ee3b0.cpp', 'AutoRecover_004ee750.cpp',
                      'AutoRecover_004eedb0.cpp', 'AutoRecover_004ef150.cpp',
                      'AutoRecover_004ef7b0.cpp', 'AutoRecover_004db220.cpp',
                      'AutoRecover_004ee530.cpp', 'AutoRecover_004ef2b0.cpp',
                      'AutoRecover_004f1a60.cpp', 'AutoRecover_0056c170.cpp'):
            allocator_declarations = {
                'AutoRecover_004ee3b0.cpp': ('void*', 'extern "C" void* __fastcall fn_006a0920(void* self, int unusedEdx, int a1);'),
                'AutoRecover_004ee750.cpp': ('int', 'extern "C" int __fastcall fn_006a0920(void* self, int unusedEdx, int a1);'),
                'AutoRecover_004eedb0.cpp': ('int', 'extern "C" int __fastcall fn_006a0920(void* self, int unusedEdx, int a1);'),
                'AutoRecover_004ef150.cpp': ('void*', 'extern "C" void* __fastcall fn_006a0920(void* self, int unusedEdx, int a1);'),
                'AutoRecover_004ef7b0.cpp': ('int', 'int  __fastcall fn_006a0920(void* self, int unusedEdx, int a1);'),
            }
            if name in allocator_declarations:
                result, declaration = allocator_declarations[name]
                call = 'fn_006a0920(0, 0, 0x8c)'
                if text.count(declaration) != 1 or text.count(call) != 1:
                    raise SystemExit(name + ' allocator call changed; review browser ABI patch')
                linkage = '' if name == 'AutoRecover_004ef7b0.cpp' else 'extern "C" '
                text = text.replace(declaration,
                                    f'{linkage}{result} __cdecl fn_006a0920(int size);')
                text = text.replace(call, 'fn_006a0920(0x8c)')
            lock_declarations = {
                'AutoRecover_004ee3b0.cpp': ('extern "C" void __fastcall fn_00563090(void* self, int unusedEdx);', 'extern "C" void __cdecl fn_00563090(void* self);', 'fn_00563090(m, 0);', 'fn_00563090(m);'),
                'AutoRecover_004ee530.cpp': ('int __fastcall fn_00563090(void* self, int unusedEdx);', 'void __cdecl fn_00563090(void* self);', 'fn_00563090(mtx, 0);', 'fn_00563090(mtx);'),
                'AutoRecover_004ef2b0.cpp': ('void __fastcall fn_00563090(void* mutex, int unusedEdx);', 'void __cdecl fn_00563090(void* mutex);', 'fn_00563090(m, 0);', 'fn_00563090(m);'),
                'AutoRecover_004ef7b0.cpp': ('void __fastcall fn_00563090(void* mutex, int unusedEdx);', 'void __cdecl fn_00563090(void* mutex);', 'fn_00563090(m, 0);', 'fn_00563090(m);'),
                'AutoRecover_004f1a60.cpp': ('void  __fastcall fn_00563090(RegistryMutex* m, int);', 'void __cdecl fn_00563090(RegistryMutex* m);', 'fn_00563090(m, 0);', 'fn_00563090(m);'),
                'AutoRecover_0056c170.cpp': ('extern "C" void __fastcall fn_00563090(ContainerMutex* self, int unusedEdx);', 'extern "C" void __cdecl fn_00563090(ContainerMutex* self);', 'fn_00563090(m, 0);', 'fn_00563090(m);'),
            }
            if False and name in lock_declarations:
                old_decl, new_decl, old_call, new_call = lock_declarations[name]
                if text.count(old_decl) != 1 or text.count(old_call) != 1:
                    raise SystemExit(name + ' mutex ABI changed; review browser ABI patch')
                text = text.replace(old_decl, new_decl).replace(old_call, new_call)
            unlock_declarations = {
                'AutoRecover_004ee3b0.cpp': ('extern "C" void __fastcall fn_005630e0(void* self, int unusedEdx);', 'extern "C" void __cdecl fn_005630e0(void* self);', 'fn_005630e0(m, 0);', 'fn_005630e0(m);'),
                'AutoRecover_004ee530.cpp': ('int __fastcall fn_005630e0(void* self, int unusedEdx);', 'void __cdecl fn_005630e0(void* self);', 'fn_005630e0(mtx, 0);', 'fn_005630e0(mtx);'),
                'AutoRecover_004ef2b0.cpp': ('void __fastcall fn_005630e0(void* mutex, int unusedEdx);', 'void __cdecl fn_005630e0(void* mutex);', 'fn_005630e0(m, 0);', 'fn_005630e0(m);'),
                'AutoRecover_004ef7b0.cpp': ('void __fastcall fn_005630e0(void* mutex, int unusedEdx);', 'void __cdecl fn_005630e0(void* mutex);', 'fn_005630e0(m, 0);', 'fn_005630e0(m);'),
                'AutoRecover_004f1a60.cpp': ('void  __fastcall fn_005630e0(RegistryMutex* m, int);', 'void __cdecl fn_005630e0(RegistryMutex* m);', 'fn_005630e0(m, 0);', 'fn_005630e0(m);'),
                'AutoRecover_0056c170.cpp': ('extern "C" void __fastcall fn_005630e0(ContainerMutex* self, int unusedEdx);', 'extern "C" void __cdecl fn_005630e0(ContainerMutex* self);', 'fn_005630e0(m, 0);', 'fn_005630e0(m);'),
            }
            if False and name in unlock_declarations:
                old_decl, new_decl, old_call, new_call = unlock_declarations[name]
                if text.count(old_decl) != 1 or text.count(old_call) != 1:
                    raise SystemExit(name + ' mutex ABI changed; review browser ABI patch')
                text = text.replace(old_decl, new_decl).replace(old_call, new_call)
        elif name in ('NativeWorkspaceClassNames.cpp', 'NativeClassNames.cpp', 'NameConstants2008.cpp', 'NameConstants2008B.cpp', 'NativeLinkClassNames.cpp'):
            duplicate_names = {
                'NativeWorkspaceClassNames.cpp': ('sModel',),
                'NameConstants2008.cpp': ('sDataModel', 'sLocalBackpack', 'sLocalBackpackItem',
                                          'sBodyPosition', 'sBodyVelocity', 'sBodyGyro',
                                          'sBodyAngularVelocity', 'sBodyForce', 'sBodyThrust'),
                # Hopper.cpp no longer defines sBackpackItem / sHopperBin / sStarterPackService / sLegacyHopperService
                # (s4c duplicate removal, 12-07): this unit is their only definition now, so keep all of them. Stripping
                # them left the strings undefined (address 0): StarterPack lost its class name and the Backpack stayed empty.
                'NameConstants2008B.cpp': (),
                'NativeLinkClassNames.cpp': ('sClass', 'sClasses', 'sEvents',
                                             'sFunctions', 'sMember', 'sProperties', 'sPlayer',
                                             'sAuthoringSettings'),
                'NativeClassNames.cpp': ('sTexture',),
            }[name]
            for symbol in duplicate_names:
                matches = [line for line in lines
                           if re.search(r'\b' + symbol + r'\b', line.split('//', 1)[0])
                           and '=' in line.split('//', 1)[0] and '"' in line.split('//', 1)[0]]
                if len(matches) != 1:
                    raise SystemExit(name + ' duplicate-name adapter changed for ' + symbol)
                lines.remove(matches[0])
            text = ''.join(lines)
            if name == 'NameConstants2008.cpp':
                old = '#pragma comment(linker, "/alternatename:?sAutoJoint@RBX@@3QBDB=?sJointInstance@RBX@@3QBDB")'
                if text.count(old) != 1:
                    raise SystemExit('NameConstants2008 alias changed; review browser compatibility patch')
                text = text.replace(old,
                    'namespace RBX { extern const char sAutoJoint[14] __attribute__((alias("_ZN3RBX14sJointInstanceE"))); }')
        elif name == 'RocketControl.cpp':
            text = remove_function(text,
                'void BodyForce::computeForce(const float dt, bool throttling)', name)
        elif name == 'ValueDouble2008.cpp':
            old = '\t\tsetName("Value");'
            if text.count(old) != 1:
                raise SystemExit('ValueDouble2008 setName changed; review browser compatibility patch')
            text = text.replace(old, '\t\tthis->setName("Value");')
        elif name == 'Q3_FindController.cpp':
            text = remove_function(text, 'void setCharacterRenderImportance(Instance* instance)', name)
        elif name == 'SurfacePropDescriptor.cpp':
            old = ', Functionality flags)'
            if text.count(old) != 2:
                raise SystemExit('Surface descriptor constructors changed; review browser compatibility patch')
            text = text.replace(old, ', Reflection::PropertyDescriptor::Functionality flags)')
            old = 'std::auto_ptr<Reflection::TypedPropertyDescriptor<Type>::GetSet>'
            if text.count(old) != 1:
                raise SystemExit('SurfacePropDescriptor GetSet type changed; review browser compatibility patch')
            text = text.replace(old, 'std::auto_ptr<typename Reflection::TypedPropertyDescriptor<Type>::GetSet>')
        elif name == 'Clump.cpp':
            text = remove_function(text, 'void Clump::removePrimitiveImp(Primitive* p)', name)
        elif name == 'AppUnit5E8_2008World.cpp':
            assembly = '#include "v8world/Assembly.h"\n'
            stage = '#include "v8world/SimJobStage2008.h"'
            if text.count(assembly) != 1 or text.count(stage) != 1:
                raise SystemExit('World include profile changed; review browser compatibility patch')
            text = text.replace(assembly, '')
            text = text.replace(stage, '#include "v8world/MechanismTracker.h"\n' + stage)
        elif name == 'L2_Tiny_Forwarders.cpp':
            text = remove_function(text, 'Kernel& World::getKernel()', name)
        elif name == 'Feature.cpp':
            for enum in ('TopBottom', 'LeftRight', 'InOut'):
                old = '\tReflection::EnumDesc<Feature::' + enum + '>::EnumDesc()'
                if text.count(old) != 1:
                    raise SystemExit('Feature enum specialization changed: ' + enum)
                text = text.replace(old, '\ttemplate<>\n' + old)
            lines = text.splitlines(keepends=True)
            removed = [line for line in lines if line.startswith('template class std::') and 'std::_' in line]
            if len(removed) != 27:
                raise SystemExit('Feature STL internal instantiations changed; review browser compatibility patch')
            text = ''.join(line for line in lines if line not in removed)
        elif name == 'SpecialShape.cpp':
            old = '\tReflection::EnumDesc<SpecialShape::MeshType>::EnumDesc()'
            if text.count(old) != 1:
                raise SystemExit('SpecialShape enum specialization changed')
            text = text.replace(old, '\ttemplate<>\n' + old)
            lines = text.splitlines(keepends=True)
            removed = [line for line in lines if line.startswith('template class std::') and 'std::_' in line]
            if len(removed) != 7:
                raise SystemExit('SpecialShape STL internal instantiations changed; review browser compatibility patch')
            text = ''.join(line for line in lines if line not in removed)
        elif name in ('SpawnLocation.cpp', 'FlagStand.cpp', 'TimerService.cpp', 'DebrisService.cpp'):
            expected = {'SpawnLocation.cpp': 6, 'FlagStand.cpp': 2, 'TimerService.cpp': 2, 'DebrisService.cpp': 3}[name]
            removed = [line for line in lines if line.startswith('template class std::') and 'std::_' in line]
            if len(removed) != expected:
                raise SystemExit(name + ' STL internal instantiations changed; review browser compatibility patch')
            text = ''.join(line for line in lines if line not in removed)
        elif name == 'GameSettings.cpp':
            old = '\t\tsetName(ClassName);'
            if text.count(old) != 1:
                raise SystemExit('GameSettings setName changed; review browser compatibility patch')
            text = text.replace(old, '\t\tthis->setName(ClassName);')
        elif name == 'AppUnit634_2008Value.cpp':
            old = '\t\tsetName("Value");'
            if text.count(old) != 1:
                raise SystemExit('AppUnit634 setName changed; review browser compatibility patch')
            text = text.replace(old, '\t\tthis->setName("Value");')
            lines = text.splitlines(keepends=True)
            removed = [line for line in lines if line.startswith('template class std::_Container_base_aux_alloc_real')
                       or 'template class std::allocator<std::_List_nod<' in line]
            if len(removed) != 4:
                raise SystemExit('AppUnit634 STL internal instantiations changed; review browser compatibility patch')
            text = ''.join(line for line in lines if line not in removed)
        elif name == 'InstanceTreeSignals2008.cpp':
            text = remove_function(text,
                'void Instance::signalDescendentAdded(Instance* instance, Instance* beginParent, Instance* oldParent)', name)
            text = remove_function(text,
                'void Instance::signalDescendentRemoving(const boost::shared_ptr<Instance>& instance, Instance* beginParent, Instance* newParent)', name)
        elif name == 'Explosion.cpp':
            text = remove_function(text,
                'void Explosion::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)', name)
        elif name in ('AppUnit594_2008Decal.cpp', 'AppUnit628Explosion.cpp'):
            pass
        elif name == 'InstanceLifetime.cpp':
            if text.count('#include <windows.h>') != 1 or text.count('InterlockedIncrement(&instanceCount)') != 2 or text.count('InterlockedDecrement(&instanceCount)') != 1:
                raise SystemExit('InstanceLifetime.cpp changed; review browser compatibility patch')
            if sum(line.startswith('template class std::') for line in lines) != 12:
                raise SystemExit('InstanceLifetime.cpp template instantiations changed; review browser compatibility patch')
            text = text.replace('#include <windows.h>', '')
            text = text.replace('InterlockedIncrement(&instanceCount)', '__atomic_add_fetch(&instanceCount, 1, __ATOMIC_SEQ_CST)')
            text = text.replace('InterlockedDecrement(&instanceCount)', '__atomic_sub_fetch(&instanceCount, 1, __ATOMIC_SEQ_CST)')
            text = ''.join(line for line in text.splitlines(keepends=True) if not line.startswith('template class std::'))
        elif name == 'ServiceLookup.cpp':
            marker = '// Template members emitted by this unit'
            old = 'InterlockedIncrement(reinterpret_cast<LONG*>(&index))'
            if text.count(marker) != 1 or text.count(old) != 1:
                raise SystemExit('ServiceLookup.cpp changed; review browser compatibility patch')
            # Later definitions duplicate the separately selected 2008 providers.
            text = text.split(marker, 1)[0].replace(old, '__atomic_add_fetch(&index, 1, __ATOMIC_SEQ_CST)')
        elif name == 'InstanceSerialization.cpp':
            for header in ('v8tree/Instance.h', 'v8xml/XmlElement.h'):
                old = '#include "../native-headers/' + header + '"'
                if text.count(old) != 1:
                    raise SystemExit(name + ' include changed; review browser compatibility patch')
                text = text.replace(old, '#include "' + header + '"')
            start = 'XmlElement* Instance::write() {'
            end = '// 00558110: serialize each child'
            if text.count(start) != 1 or text.count(end) != 1:
                raise SystemExit(name + ' write method changed; review browser compatibility patch')
            text = text[:text.index(start)] + text[text.index(end):]
        elif name == 'InstanceBaseCallbacks.cpp':
            old = 'void RBX::Instance::setName(const std::string& value) {\n    if (name != value) {\n        name = value;\n        raisePropertyChanged(desc_Name);\n    }\n}\n'
            other = 'void RBX::Instance::onChildChanged(Instance* instance, const PropertyChanged& event)\n{\n    Instance* p = parent;\n    if (p) p->onChildChanged(instance, event);\n}\n'
            if text.count(old) != 1 or text.count(other) != 1:
                raise SystemExit(name + ' callbacks changed; review browser compatibility patch')
            text = text.replace(old, '').replace(other, '')
        elif name == 'NetworkClientServer2008Client.cpp':
            old = 'extern template boost::shared_ptr<RBX::Instance>::~shared_ptr();'
            if text.count(old) != 1:
                raise SystemExit(name + ' destructor declaration changed; review browser compatibility patch')
            text = text.replace(old, '')
        elif name in ('JointStage2008.cpp', 'Leaves2008StandardOut.cpp', 'AppUnit570_2008Reflection.cpp', 'AppUnit54C_2008RunService.cpp', 'Hopper.cpp', 'LocalBackpack2008.cpp', 'NetworkClientServer2008Server.cpp', 'AppUnit57C_2008ModelInstance.cpp', 'ContactUnit2008PVInstance.cpp', 'AppUnit558_2008Instance.cpp'):
            removed = [line for line in lines if line.startswith('template class std::') and 'std::_' in line]
            expected = {'JointStage2008.cpp': 7, 'Leaves2008StandardOut.cpp': 1, 'AppUnit570_2008Reflection.cpp': 11, 'AppUnit54C_2008RunService.cpp': 11, 'Hopper.cpp': 6, 'LocalBackpack2008.cpp': 8, 'NetworkClientServer2008Server.cpp': 2, 'AppUnit57C_2008ModelInstance.cpp': 10, 'ContactUnit2008PVInstance.cpp': 6, 'AppUnit558_2008Instance.cpp': 3}
            # stage_browser_source already drops every MSVC `template class std::_...` line (0 left here); a staged copy that still has them must match.
            if len(removed) not in (0, expected[name]):
                raise SystemExit(name + ' template instantiations changed; review browser compatibility patch')
            text = ''.join(line for line in lines if line not in removed)
            if name == 'Hopper.cpp':
                old = '\tReflection::EnumDesc<HopperBin::BinType>::EnumDesc()'
                if text.count(old) != 1:
                    raise SystemExit('Hopper enum specialization changed; review browser compatibility patch')
                text = text.replace(old, '\ttemplate<> Reflection::EnumDesc<HopperBin::BinType>::EnumDesc()')
                old = '"Command", "Data", NULL, &HopperBin::setLegacyCommand'
                if text.count(old) != 1:
                    raise SystemExit('Hopper property descriptor changed; review browser compatibility patch')
                text = text.replace(old, '"Command", "Data", 0, &HopperBin::setLegacyCommand')
                old = '"TextureName", "Data", NULL, &HopperBin::setLegacyTextureName'
                if text.count(old) != 1:
                    raise SystemExit('Hopper texture descriptor changed; review browser compatibility patch')
                text = text.replace(old, '"TextureName", "Data", 0, &HopperBin::setLegacyTextureName')
            elif name == 'ContactUnit2008PVInstance.cpp':
                old = '"CoordinateFrame", "Data", NULL, &PVInstance::setPVGridOffsetLegacy'
                if text.count(old) != 1:
                    raise SystemExit('PVInstance descriptor changed; review browser compatibility patch')
                text = text.replace(old, '"CoordinateFrame", "Data", 0, &PVInstance::setPVGridOffsetLegacy')
                old = 'Reflection::PropDescriptor<PVInstance, G3D::CoordinateFrame> desc_CoordFrame'
                if text.count(old) != 1:
                    raise SystemExit('PVInstance descriptor linkage changed; review browser compatibility patch')
                text = text.replace(old, 'static ' + old)
        elif name == 'AppUnit588_2008RootInstance.cpp':
            old = 'MessageBoxA(NULL, "Put this tool into the starter pack (otherwise drop into the 3d view)?", "Inserting Tool", MB_YESNO) == IDYES'
            if text.count(old) != 1:
                raise SystemExit('RootInstance prompt changed; review browser compatibility patch')
            text = text.replace(old, 'browserConfirm("Put this tool into the starter pack (otherwise drop into the 3d view)?")')
            lines = text.splitlines(keepends=True)
            removed = [line for line in lines if line.startswith('template class std::') and ('std::_' in line)]
            if len(removed) != 2:
                raise SystemExit('RootInstance template instantiations changed; review browser compatibility patch')
            text = ''.join(line for line in lines if line not in removed)
        elif name == 'WorldLifetime.cpp':
            for header in ('Contact', 'SpatialHash', 'Assembly', 'SleepStage', 'ClumpStage', 'SimJobStage', 'JointBuilder'):
                line = '#include "v8world/' + header + '.h"\n'
                if text.count(line) != 1:
                    raise SystemExit('WorldLifetime.cpp includes changed; review browser compatibility patch')
                text = text.replace(line, '')
        elif name == 'Camera.cpp':
            old = '\tReflection::EnumDesc<Camera::CameraType>::EnumDesc()'
            if text.count(old) != 1:
                raise SystemExit('Camera enum specialization changed; review browser compatibility patch')
            text = text.replace(old, '\ttemplate<> Reflection::EnumDesc<Camera::CameraType>::EnumDesc()')
        elif name == 'AppUnit564_2008Type.cpp':
            old = '#include "G3D/Color3.h"\n'
            if text.count(old) != 1:
                raise SystemExit('AppUnit564 type includes changed; review browser compatibility patch')
            text = text.replace(old, old + '#include "G3D/Vector3.h"\n#include "G3D/CoordinateFrame.h"\n')
        elif name == 'PartInstanceCoordinate.cpp':
            marker = '#include "v8datamodel/PartInstance.h"'
            if text.count(marker) != 1:
                raise SystemExit('PartInstanceCoordinate PartInstance include changed')
            text = text.replace(marker, '#define NATIVE_PRIMITIVE_NATIVE_BODY\n' + marker, 1)
            # getVelocity: Velocity.linear is at +0, so the 2008 body is the identical COMDAT folded with
            # getLinearVelocity 00599850 (body velocity +0xc4).
            text += '\nnamespace RBX {\nconst Velocity& PartInstance::getVelocity() const { return primitive.getBody()->getVelocity(); }\n}\n'
        elif name == 'BodyMovers.cpp':
            removed = [line for line in lines if line.startswith('template class std::_Vector_')]
            if len(removed) != 2:
                raise SystemExit('BodyMovers MSVC iterator instantiations changed')
            text = ''.join(line for line in lines if line not in removed)
        elif name == 'PartInstanceProperties.cpp':
            start = '\t// Unit-local redeclaration (pattern of BlockBlockContactStep.cpp): Sim::AssemblyState'
            end = '\n\t// 0097610c:'
            if text.count(start) != 1 or text.count(end) != 1:
                raise SystemExit('PartInstanceProperties AssemblyState profile changed')
            left, right = text.split(start, 1)
            body, tail = right.split(end, 1)
            body = re.sub(r'^\s*copied from the donor\n', '', body, count=1)
            if body.count('SLEEPING_DEEPLY') != 1 or body.count('ANCHORED') < 1:
                raise SystemExit('PartInstanceProperties AssemblyState body changed')
            if body.count('enum AssemblyState\n') != 1:
                raise SystemExit('PartInstanceProperties AssemblyState declaration changed')
            text = left + body.replace('enum AssemblyState\n', 'enum AssemblyState : int\n', 1) + end + tail
            old = '''\t\t\tfor (int i = 0; i < primitive.getNumContacts(); ++i)
\t\t\t{
\t\t\t\tContact* contact = primitive.getContact(i);'''
            new = '''\t\t\tfor (Contact* contact = primitive.getFirstContact(); contact; contact = primitive.getNextContact(contact))
\t\t\t{'''
            if text.count(old) != 1:
                raise SystemExit('PartInstanceProperties contact iteration changed')
            text = text.replace(old, new)
            old = '\tReflection::EnumDesc<PartInstance::FormFactor>::EnumDesc()'
            if text.count(old) != 1:
                raise SystemExit('PartInstanceProperties enum descriptor changed')
            text = text.replace(old, '\ttemplate<> Reflection::EnumDesc<PartInstance::FormFactor>::EnumDesc()')
            start = '\t// 0059c640 ?findParts@PartInstance'
            end = '\t// 0059d370: GuidItem<Instance>::registerGuid'
            if text.count(start) != 1 or text.count(end) != 1:
                raise SystemExit('PartInstanceProperties findParts definition changed')
            left, right = text.split(start, 1)
            discarded, tail = right.split(end, 1)
            if discarded.count('void PartInstance::findParts(') != 1:
                raise SystemExit('PartInstanceProperties findParts body changed')
            text = left + '\t// findParts supplied by DragUtilitiesPvsToPartsBrowserCompat.cpp.\n\n' + end + tail
        elif name == 'ContactUnit2008Contact.cpp':
            duplicate = 'void RBX::Primitive::setCanSleep(bool v) { if (v != canSleep) canSleep = v; }\n'
            if text.count(duplicate) != 1:
                raise SystemExit('ContactUnit2008Contact setCanSleep provider changed')
            text = text.replace(duplicate, '', 1)
        elif name == 'WorldTicklePrimitive.cpp':
            marker = '#include "v8world/World2008.h"\n'
            if text.count(marker) != 1:
                raise SystemExit('WorldTicklePrimitive World2008 include changed')
            text = text.replace(marker, '#ifdef Always\n#undef Always\n#endif\n' + marker, 1)
        elif name == 'PrimitiveState.cpp':
            marker = '#include "v8world/World2008.h"\n'
            if text.count(marker) != 1:
                raise SystemExit('PrimitiveState World2008 include changed')
            text = text.replace(marker, '#ifdef Always\n#undef Always\n#endif\n' + marker, 1)
        elif name == 'PrimitiveLifetime.cpp':
            start = '// STOPGAP: 2008-layout Primitive setters beating 2007-layout client_app_v8world_V8worldMiscI.cpp.obj'
            end = '\n}\n\n// Template members emitted by this unit'
            if text.count(start) != 1 or text.count(end) != 1:
                raise SystemExit('PrimitiveLifetime duplicate setter block changed')
            left, right = text.split(start, 1)
            discarded, tail = right.split(end, 1)
            expected = ('void Primitive::setClump(', 'void Primitive::setCanCollide(',
                        'void Primitive::setFriction(', 'void Primitive::setElasticity(',
                        'void Primitive::setGuid(', 'void Primitive::setVelocity(')
            if any(discarded.count(signature) != 1 for signature in expected):
                raise SystemExit('PrimitiveLifetime duplicate setter bodies changed')
            text = left + '// Duplicate 2008 setters are supplied by AppUnit5E4PrimitiveParts.cpp.\n' + end + tail
        elif name == 'HumanoidCamera.cpp':
            start = '// Unit-local Connector, exactly as native-headers/v8kernel/Connector2008.h declares it (see the header comment above).'
            end = '#define NATIVE_HUMANOID_UNIT_CONNECTOR'
            if text.count(start) != 1 or text.count(end) != 1:
                raise SystemExit('HumanoidCamera Connector profile changed')
            left, right = text.split(start, 1)
            discarded, tail = right.split(end, 1)
            if discarded.count('class Connector : public KernelIndex') != 1 or discarded.count('virtual void computeForce') != 1:
                raise SystemExit('HumanoidCamera local Connector body changed')
            text = left + discarded + end + tail
        elif name in ('InitStatics_NetworkServer.cpp', 'InitStatics_NetworkClient.cpp', 'AppUnit4A0ClientDescriptors.cpp'):
            # Network Start/Stop/Connect/Disconnect reflection: same BoundFuncDesc ctor fix as NetworkPlayers.cpp below.
            old = '\t\t\tSecurity security)'
            if old not in text:
                raise SystemExit(name + ' BoundFuncDesc signature changed; review browser compatibility patch')
            text = text.replace(old, '\t\t\tFunctionDescriptor::Security security)')
            if name == 'AppUnit4A0ClientDescriptors.cpp':   # dependent-base names, as compat_headers.py does for reflection.h
                for a, b in (('Arguments& arguments', 'FunctionDescriptor::Arguments& arguments'),
                             ('signature.resultType', 'this->signature.resultType'),
                             ('signature.addArgument', 'this->signature.addArgument')):
                    if a not in text:
                        raise SystemExit(name + ' BoundFuncDesc<4> body changed; review browser compatibility patch')
                    text = text.replace(a, b)
        elif name == 'AppUnit4A0ServerDescriptors.cpp':
            # MSVC-internal std::_Count_if instantiation (libc++ has none); getClientCount's count_if instantiates it anyway.
            old = 'template std::ptrdiff_t std::_Count_if<const boost::shared_ptr<RBX::Instance>*, InstancePredicate>(\n'
            if text.count(old) != 1:
                raise SystemExit(name + ' _Count_if instantiation changed; review browser compatibility patch')
            i = text.index(old)
            text = text[:i] + text[text.index(';', i) + 1:]
        elif name == 'Inferred_004b3dd0.cpp':
            # Explicit member specialization: MSVC accepts it without template<>; clang requires it.
            old = 'void RBX::GuidItem<RBX::Instance>::sub_004b3dd0('
            if text.count(old) != 1:
                raise SystemExit(name + ' definition changed; review browser compatibility patch')
            text = text.replace(old, 'template<> ' + old)
            # this->~GuidItem() on the live instance: clang's destructor re-stores the GuidItem vptr (Instance's primary
            # base); call the same registry-erase body without it (recovered/GuidItemUnregister.cpp).
            if text.count('this->~GuidItem();') != 1:
                raise SystemExit(name + ' destructor call changed; review browser compatibility patch')
            text = text.replace('this->~GuidItem();', 'rbxGuidItemUnregister(this);')
            text = text.replace('#include "util/GuidItem.h"', '#include "util/GuidItem.h"' + chr(10) + 'namespace RBX { class Instance; }' + chr(10) + 'void rbxGuidItemUnregister(RBX::GuidItem<RBX::Instance>* item);', 1)
        elif name == 'ReplicatorOnReceive2008.cpp':
            # MSVC std::exception(const char*) message ctor; libc++ has none. runtime_error keeps what() for catch (std::exception&).
            old = 'throw std::exception("Remote peer is running in the same process")'
            if text.count(old) != 1:
                raise SystemExit(name + ' same-process throw changed; review browser compatibility patch')
            text = '#include <stdexcept>\n' + text.replace(old, 'throw std::runtime_error("Remote peer is running in the same process")')
        elif name == 'NetworkPlayers.cpp':
            old = '\t\t\tSecurity security)'
            if text.count(old) != 1:
                raise SystemExit('NetworkPlayers BoundFuncDesc signature changed; review browser compatibility patch')
            text = text.replace(old, '\t\t\tFunctionDescriptor::Security security)')
            marker = 'template void std::list<RBX::Network::ChatMessage>::_Incsize'
            if text.count(marker) != 1:
                raise SystemExit('NetworkPlayers list instantiation changed; review browser compatibility patch')
            text = ''.join(line for line in text.splitlines(keepends=True) if not line.startswith(marker))
            # Players::OnReceive 0049d770 (chat + abuse report) needs GuidItem::sub_0049ba80, which util/GuidItem.h now
            # declares (defined by AppUnit49C_2008IdSerializerTemplates.cpp under the same guard).
            text = '#define NATIVE_GUID_REGISTRY_LOOKUP\n' + text
        elif name == 'Humanoid2008.cpp':
            old = '\t\t\tSecurity security)'
            if text.count(old) != 1:
                raise SystemExit('Humanoid2008 BoundFuncDesc signature changed; review browser compatibility patch')
            text = text.replace(old, '\t\t\tFunctionDescriptor::Security security)')
        elif name == 'PartInstanceLifetime.cpp':
            marker = 'template class std::_Container_base_aux_alloc_real'
            if text.count(marker) != 1:
                raise SystemExit('PartInstanceLifetime container instantiation changed; review browser compatibility patch')
            text = ''.join(line for line in text.splitlines(keepends=True) if not line.startswith(marker))
            destructor = 'PartInstance::~PartInstance() {}'
            if text.count(destructor) != 1:
                raise SystemExit('PartInstanceLifetime destructor changed; review browser duplicate-provider patch')
            text = text.replace(destructor, '')
        elif name in ('FactoryProductCreators2008.cpp', 'FactoryProductCreators2008Backpack.cpp', 'FactoryProductCreators2008Html.cpp', 'FactoryProductCreators2008Names.cpp', 'FactoryProductCreators2008Sound.cpp', 'Native_CreatorsDecalTextureMessage.cpp', 'GeneratedInit_Creators.cpp'):
            # The 2008 compiler resolved the unqualified getCreators() inside
            # FactoryProduct<...>::Creator against a dependent base class; Clang
            # does not look into dependent bases. The map is always the one that
            # Instance inherits from AbstractFactoryProduct<Instance> (the same
            # map AppUnit57C_2008ModelInstance.cpp already names explicitly).
            text, count = re.subn(r'(?<!::)getCreators\(\)',
                                  'AbstractFactoryProduct<Instance>::getCreators()', text)
            if not count:
                raise SystemExit(name + ' getCreators uses changed; review browser compatibility patch')
        elif name == 'XmlNameValuePair.cpp':
            # XmlElement.cpp already defines isValueEqual and the string / Name*
            # getValue overloads; this unit adds the ContentId, unsigned, bool,
            # float, InstanceHandle and replaceHandles bodies. Drop the three
            # duplicates so the two units link together.
            start = 'bool XmlNameValuePair::isValueEqual(const RBX::Name* value) const'
            end = '// 0057c3d0 ?getValue@XmlNameValuePair@@QBE_NAAVContentId@RBX@@@Z'
            if text.count(start) != 1 or text.count(end) != 1:
                raise SystemExit('XmlNameValuePair.cpp layout changed; review browser compatibility patch')
            head, tail = text.split(end, 1)
            if head.count('XmlNameValuePair::getValue(') != 2 or head.count('isValueEqual') != 1:
                raise SystemExit('XmlNameValuePair.cpp duplicates changed; review browser compatibility patch')
            text = '#include "v8xml/XmlElement.h"\n\n' + end + tail
        elif name == 'WorkspaceServiceFind.cpp':
            old = 'extern template boost::shared_ptr<RBX::Instance>::~shared_ptr();\n'
            if text.count(old) != 1:
                raise SystemExit('WorkspaceServiceFind destructor declaration changed; review browser compatibility patch')
            text = text.replace(old, '')
        elif name in ('StringConverterBasic.cpp', 'StringConverterTemplates2008.cpp'):
            # MSVC's _snprintf has the same call shape as POSIX snprintf.
            text = text.replace('_snprintf', 'snprintf')
        elif name == 'TypedPropertySpecializations2008.cpp':
            # Clang requires 'template<>' on out-of-line member specializations.
            old = 'bool TypedPropertyDescriptor<G3D::Vector2int16>::setStringValue'
            if text.count(old) != 1:
                raise SystemExit('TypedPropertySpecializations2008 setStringValue changed; review browser compatibility patch')
            text = text.replace(old, 'template<> ' + old)
        elif name == 'DragPrimitiveBounds.cpp':
            kept = [line for line in text.splitlines(keepends=True)
                    if not (line.startswith('template class std::_Vector_') and 'std::_' in line)]
            if len(kept) != len(text.splitlines(keepends=True)) - 2:
                raise SystemExit('DragPrimitiveBounds vector instantiations changed; review browser compatibility patch')
            text = ''.join(kept)
        elif name == 'NetworkPlayer.cpp':
            # Recovered MSVC form `Security` -> `FunctionDescriptor::Security`
            # (matches the existing NetworkPlayers.cpp patch), and drop trailing
            # MSVC std::_Container_base_aux_alloc_real instantiations.
            old = 'Security security)'
            if text.count(old) < 1:
                raise SystemExit('NetworkPlayer BoundFuncDesc security changed; review browser compatibility patch')
            text = text.replace(old, 'FunctionDescriptor::Security security)')
            kept = [line for line in text.splitlines(keepends=True)
                    if not (line.startswith('template class std::_Container_base_aux_alloc_real') and 'std::_' in line)]
            text = ''.join(kept)
        elif name == 'UnifiedWidgetLayout.cpp':
            start = '\t// 00573250: (0.7, 0.7, 0.7, 1) from 008288b8 and fld1.\n\tconst G3D::Color4& GuiItem::menuSelect()'
            end = '\n\t// 00573310:'
            if text.count(start) != 1 or text.count(end) != 1:
                raise SystemExit('UnifiedWidgetLayout menuSelect changed; review browser duplicate-provider patch')
            left, right = text.split(start, 1)
            body, tail = right.split(end, 1)
            if body.count('return c;') != 1:
                raise SystemExit('UnifiedWidgetLayout menuSelect body changed')
            text = left + end + tail
        elif name == 'FamA_TreeSignals.cpp':
            first = '\tvoid Instance::signalDescendentAdded('
            second = '\tvoid Instance::signalDescendentRemoving('
            if text.count(first) != 1 or text.count(second) != 1:
                raise SystemExit('FamA_TreeSignals methods changed; review browser duplicate-provider patch')
            start = text.index(first)
            middle = text.index(second, start)
            end = text.rfind('\n}')
            if end <= middle or text.count('p->onDescendentAdded(instance);') != 1 or text.count('p->onDescendentRemoving(instance);') != 1:
                raise SystemExit('FamA_TreeSignals method bodies changed')
            text = text[:start] + text[middle:end] + text[end:]
            start = text.index(second)
            end = text.rfind('\n}')
            text = text[:start] + text[end:]
        elif name == 'FamA_NameLookup_00554290.cpp':
            helper = ('static const RBX::Name* nullName;\n'
                      'static void initNullName() {\n'
                      '    nullName = &RBX::Name::declare("", 0);\n'
                      '}\n\n')
            getter = ('const Name& Name::getNullName() {\n'
                      '    static boost::once_flag nullNameFlag = BOOST_ONCE_INIT;\n'
                      '    boost::call_once(initNullName, nullNameFlag);\n'
                      '    return *nullName;\n'
                      '}\n\n')
            if text.count(helper) != 1 or text.count(getter) != 1:
                raise SystemExit('FamA_NameLookup null-name provider changed')
            text = text.replace(helper, '').replace(getter, '')
            text = text.replace('#include <boost/thread/once.hpp>\n', '')
        elif name == 'MetadataContainersLifetime.cpp':
            # Browser (wasm32) class sizes differ from the 2008 MSVC layout; the
            # sizeof self-checks are native-only, drop them.
            kept = [line for line in text.splitlines(keepends=True)
                    if not (line.startswith('typedef char ') and 'Size[' in line)]
            if len(kept) != len(text.splitlines(keepends=True)) - 5:
                raise SystemExit('MetadataContainersLifetime size checks changed; review browser compatibility patch')
            text = ''.join(kept)
        elif name == 'RefPropDescriptorGetRefValue.cpp':
            for inc in ['#include "v8datamodel/Camera.h"\n', '#include "humanoid/Humanoid.h"\n', '#include "v8datamodel/PartInstance.h"\n', '#include "v8datamodel/ModelInstance.h"\n', '#include "Network/Player.h"\n', '#include "Network/Players.h"\n']:
                if inc not in text:
                    text = text.replace('#include "v8tree/Instance.h"', '#include "v8tree/Instance.h"\n' + inc, 1)
            marker = '\t\ttemplate DescribedBase* RefPropDescriptor<Instance, Instance>::getRefValue(const DescribedBase*) const;'
            if text.count(marker) != 1:
                raise SystemExit('RefPropDescriptorGetRefValue marker changed; review browser compatibility patch')
            extra = ('\n\t\ttemplate Instance* RefPropDescriptor<Camera, Instance>::getValue(const DescribedBase*) const;'
                     '\n\t\ttemplate PartInstance* RefPropDescriptor<Humanoid, PartInstance>::getValue(const DescribedBase*) const;'
                     '\n\t\ttemplate Instance* RefPropDescriptor<Instance, Instance>::getValue(const DescribedBase*) const;'
                     '\n\t\ttemplate PartInstance* RefPropDescriptor<ModelInstance, PartInstance>::getValue(const DescribedBase*) const;'
                     '\n\t\ttemplate Network::Player* RefPropDescriptor<Network::Players, Network::Player>::getValue(const DescribedBase*) const;')
            text = text.replace(marker, marker + extra)
        elif name in ('VerbContainer.cpp', 'VerbContainerLookup.cpp'):
            header = 'VerbContainer.h' if name == 'VerbContainer.cpp' else 'Verb.h'
            old = '#include "../native-headers/v8tree/' + header + '"'
            if text.count(old) != 1:
                raise SystemExit(name + ' include changed; review browser compatibility patch')
            text = text.replace(old, '#include "v8tree/' + header + '"')
            if name == 'VerbContainer.cpp':
                removed = [line for line in text.splitlines(keepends=True) if line.startswith('template class std::') and ('std::_' in line)]
                if len(removed) != 2:
                    raise SystemExit(name + ' template instantiations changed; review browser compatibility patch')
                text = ''.join(line for line in text.splitlines(keepends=True) if line not in removed)
        else:
            old = '#include "../native-headers/v8datamodel/DataModel.h"'
            if text.count(old) != 1:
                raise SystemExit('DataModelLock.cpp include changed; review browser compatibility patch')
            text = text.replace(old, '#include "v8datamodel/DataModel.h"')
        source = OUT / name
        source.write_text(text)
    peer_fires = {'NetworkClientServer2008Server.cpp': 1, 'ReplicatorOnReceive2008.cpp': 2, 'ClientOnReceive_004a1070.cpp': 4}
    if name in peer_fires:
        # Scripts must not read a connected peer's IP: event args carry PeerIdBrowserCompat.cpp's opaque id instead of ToString().
        text = source.read_text(errors='replace')
        text, count = re.subn(r'(\.fire\(this, )packet->systemAddress\.ToString\(\)', r'\1rbxPeerId(packet->systemAddress.ToString())', text)
        if count != peer_fires[name]:
            raise SystemExit(name + ' peer event fire() calls changed; review browser compatibility patch')
        source = OUT / name
        source.write_text('#include <string>\nstd::string rbxPeerId(const char* address);\n' + text)
    if base == ROOT / 'rebuild/2008-06/native-classes':
        text = source.read_text(errors='replace')
        rewritten = remap_native_header_includes(text)
        if rewritten != text:
            source = OUT / name
            source.write_text(rewritten)
    object_file = OUT / (source.stem + '.o')
    depfile = OUT / (source.stem + '.d')
    receipt = OUT / (source.stem + '.cache.json')
    unit_command = command
    profile_dirs = []
    if name in BODY_PROFILE_UNITS:
        profile_dirs.extend([BODY_PROFILE, PART_EMBEDDED_HEADERS])
    profile_extra = []
    if name == 'LuaBridge2008Enum.cpp':
        native_dirs, profile_extra = source_profile(source)
        profile_dirs.extend(native_dirs)
    if name == 'ReplicationOwnerBrowserCompat.cpp' and not native_profile:
        # Its readInstanceNew body requires the same scratch replication headers
        # as the recovered native implementation, including Guid accessors.
        native_dirs, profile_extra = source_profile(source)
        profile_dirs.extend(native_dirs)
    # AppUnit57C_2008ModelInstance.cpp: its native-flags carry {headers}/part-embedded, the 2008 Primitive (geometry at +0x9c, donor +0x70).
    # Without them computeLocalGridExtents 00584d80 / render3dSelect 00583da0 dereferenced the wrong field and trapped (chaos-canyon edit
    # mode: selecting the second Mast / yardarm Model).
    if native_profile or name in ('AppUnit57C_2008ModelInstance.cpp', 'RakNetProcessNetworkPacket.cpp', 'ReplicatorBaseVirtuals.cpp', 'SignalFire3_004a0f00.cpp', 'DescriptorDictionarySendReceive.cpp', 'ReplicatorReceiveTimestampData2008.cpp', 'GuidItemUnregister.cpp', 'RakNetReliabilityHelpers.cpp', 'WorkspaceSaveBrowser.cpp', 'RectPointInRect.cpp', 'CameraVerbRows.cpp','MathRotateAboutY.cpp', 'LightingMinutesFuncs.cpp', 'BoxSelectCommandName.cpp', 'ScriptContextWrite.cpp', 'NetworkWriteNull.cpp', 'UnifiedWidgetVirtuals.cpp', 'AppUnit58CXmlSerializer.cpp', 'SleepStageStepContacts.cpp', 'Flag.cpp', 'AppUnit48C_2008Services.cpp', 'RunServiceSubs.cpp', 'GlueJointKernel.cpp', 'Q3_RaiseHeartbeat.cpp', 'Q5_RaiseStepped.cpp', 'WorkspaceStep005a2580.cpp', 'AppUnit5E4PrimitiveParts.cpp', 'WF_RBX_Profiling_Mark_005c3f80.cpp', 'Q3_WorldStepsPerSec.cpp', 'ViewNewFileMesh.cpp', 'ViewNewPartMaterial.cpp', 'ViewNewSurfaceMaterial2008.cpp', 'ViewNewPartMesh2008.cpp', 'ViewNewBrickCacheRecovery2008.cpp', 'ViewNewBrickMeshCtor.cpp', 'V2_bevelPlain.cpp'):
        native_dirs, profile_extra = source_profile(source)
        profile_dirs.extend(native_dirs)
    if name in ('ViewNewPartUpdateMesh.cpp', 'ViewNewBrickCacheRecovery2008.cpp', 'ViewNewBrickMeshCtor.cpp'):
        native_dirs, profile_extra = source_profile(source)
        profile_dirs.append(native / 'brickcache-profile')
        profile_dirs.extend(native_dirs)
        if name == 'ViewNewPartUpdateMesh.cpp':
            profile_extra.append('-DNATIVE_PARTMESH_PENDING')
    if name == 'ContactUnit2008PVInstance.cpp':
        profile_extra.append('-DNATIVE_CONTACTUNIT_PENDING')
    if name == 'HumanoidStates3.cpp':
        # MovingNoPhysicsBase::onStep 0066f2c0 / applyFloorImpulse 0066eb90: the running/strafing humanoid step.
        # Without it the character never walks (RunningNoPhysics::onStep calls it).
        profile_extra.append('-DNATIVE_MOVING_NO_PHYSICS_ONSTEP_PENDING')
    if name == 'GuiHudBuilder2008.cpp':
        # buildControlHud / buildChatMenu / buildRightPaletteItems (the HUD CRobloxWnd::finishAttach builds).
        profile_extra.append('-DNATIVE_GUIHUD_PENDING')
    if name in ('G3DGImage.cpp', 'G3DGImage_png.cpp', 'G3DGImage_jpeg.cpp'):
        # G3D 6.09 builds GImage from source/G3Dcpp: '../png/png.h' is its bundled libpng 1.2.7, jpeglib from source/IJG.
        profile_extra += ['-I' + str(ROOT / 'tools/libs/g3d-6.09/source/G3Dcpp'), '-I' + str(ROOT / 'tools/libs/g3d-6.09/source/IJG')]
    if name in G3D_GL_EXT_UNITS:
        native_dirs, profile_extra = source_profile(source)
        profile_dirs.extend(native_dirs)
    if name == 'G3Dfileutils.cpp':
        # IJG libjpeg 6b headers, as the 2008 jpeg module recipe (rebuild/2008-06/modules/jpeg.json) uses.
        profile_extra.append('-I' + str(ROOT / 'tools/libs/jpeg-6b'))
    if name in ('BrowserOgreRenderer.cpp', 'RenderSceneNew2008.cpp', 'RenderSceneBase2008.cpp',
                'AdornRbxGfx.cpp', 'AdornRbxGfxCtor.cpp', 'AdornRbxGfx2d.cpp', 'AdornRbxGfx3.cpp',
                'AdornRbxGfxShapes.cpp', 'AdornRbxGfxMeshLookup.cpp',
                'MegaTextureProxyResolve2008.cpp', 'RenderMaterialNew.cpp', 'TextureProxyResolve2008.cpp',
                'ViewRbxGfxLighting2008.cpp', 'ViewRbxGfxSkybox2008.cpp', 'RenderBaseMeshLevelLifetime2008.cpp', 'OgreVRbxFont.cpp', 'AdornRbxGfxBounds_0066fe30.cpp', 'AdornRbxGfxCylX_006726a0.cpp',
                'RbxSubEntityShadowCacheBrowserCompat.cpp'):
        if name == 'AdornRbxGfxCtor.cpp':
            profile_dirs.append(native / '_scratch_adorn')
        profile_dirs.extend([
            ROOT / 'work/wasm-castle/build/include',
            ROOT / 'work/wasm-castle/build/gl-include',
            ROOT / 'tools/libs/ogre-1.4.5/ogrenew/RenderSystems/GL/src/GLSL/include',
        ])
        profile_extra.extend([
            '-DOGRE_STATIC_LIB',
            '-D_snprintf=snprintf',
            '-include', str(ROOT / 'rebuild/2008-06/wasm-castle/compat/LegacyCharTraits.h'),
            # The native-flags /I of tools/libs Ogre precedes the castle include dir, so the unpatched
            # OgreStringConverter.h (toString(size_t) + toString(unsigned long), identical types on wasm32) won.
            # Force the castle copy (adds the __EMSCRIPTEN__ arm) first; its guard makes later includes no-ops.
            '-include', str(ROOT / 'work/wasm-castle/build/include/OgreStringConverter.h'),
        ])
    if name in manifest.get('client_source_sources', []):
        client_app = ROOT / 'tools/rbxgs/Client/App'
        app_include_args = ['-I' + str(client_app / 'include'), '-I' + str(client_app)]
    if '_malloca' in source.read_text(errors='replace'):
        profile_extra.extend(['-include', str(Path(__file__).resolve().parent / 'MsvcStackAllocBrowserCompat.h')])
    if profile_dirs or profile_extra:
        generated_roots = (native, g3d, gl, BODY_PROFILE, PART_EMBEDDED_HEADERS, BROWSER_INCLUDE, BROWSER_MFC)
        generated_dirs = [path for path in profile_dirs
                          if any(path == root or path.is_relative_to(root) for root in generated_roots)]
        external_dirs = [path for path in profile_dirs if path not in generated_dirs]
        external_index = command.index('-I' + str(ROOT / 'tools/rbxgs/Client/Rendering/AppDraw/include'))
        unit_command = (command[:2] + ['-I' + str(path) for path in generated_dirs] + profile_extra
                        + command[2:external_index] + ['-I' + str(path) for path in external_dirs]
                        + command[external_index:])
    if name in manifest.get('client_source_sources', []):
        unit_command = unit_command[:2] + app_include_args + unit_command[2:]
    if re.search(r'^// native-flags: .*/TC\b', source.read_text(encoding='utf-8-sig', errors='replace'), re.M):
        # /TC: MSVC compiles the unit as C (C linkage, unmangled names). Use emcc and drop the C++-only prelude includes.
        c_command, k = [], 0
        while k < len(unit_command):
            if unit_command[k] == '-include' and k + 1 < len(unit_command):
                k += 2
                continue
            if unit_command[k] != '-std=c++11':
                c_command.append(unit_command[k])
            k += 1
        unit_command = c_command[:1] + [str(sdk / 'upstream/emscripten/emcc.py')] + c_command[2:] + ['-x', 'c']
    profile_key = tuple(map(str, profile_dirs))
    if profile_key not in profile_tree_cache:
        profile_tree_cache[profile_key] = hashlib.sha256((include_tree + build_cache.include_tree(profile_dirs)).encode()).hexdigest() if profile_dirs else include_tree
    cache_command = {'arguments': unit_command + ['-c', str(source)], 'toolchain': toolchain_hashes, 'include_tree': profile_tree_cache[profile_key]}
    if not clean and build_cache.valid(receipt, cache_command, object_file):
        print('CACHED ' + name, flush=True)
        continue
    object_file.unlink(missing_ok=True)
    receipt.unlink(missing_ok=True)
    result = subprocess.run(unit_command + ['-MD', '-MF', str(depfile), '-MT', 'target', '-c', str(source), '-o', str(object_file)],
                            env=env, capture_output=True, text=True)
    log = OUT / (source.stem + '.log')
    log.write_text(result.stdout + result.stderr, encoding='utf-8')
    if result.returncode == 0:
        build_cache.record(receipt, cache_command, object_file, depfile)
    print(('FAIL ' if result.returncode else 'PASS ') + name + ': ' + str(log), flush=True)
    failed |= result.returncode != 0
raise SystemExit(1 if failed else 0)
