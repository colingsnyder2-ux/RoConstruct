"""Build isolated WebAssembly physics probes, without touching the live build."""
import argparse
import ctypes
import os
from pathlib import Path
import subprocess
import sys
import urllib.request

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
WORK = ROOT / 'work/wasm-client/experimental-jolt-deps'
REFERENCE = ROOT / 'work/wasm-client/experimental-2016-reference'
SDK = ROOT / 'tools/emsdk'
JOLT_COMMIT = 'cf16769bb0ede9c45d57d06068ff0689e9702f5c'  # v5.7.0
SOURCE_2016 = 'e0cfac59fea3a5b986843e65b0fda286e439f9fc'
SIMD_FILES = ('simd.h', 'simd_common.inl', 'simd_neon.inl', 'simd_platform.h',
              'simd_sse.inl', 'simd_types.h', 'simd_types.inl')
PGS_FILES = ('App/solver/SolverKernel.cpp', 'App/solver/SolverConfig.cpp',
             'App/include/solver/Constraint.h', 'App/include/solver/ConstraintJacobian.h',
             'App/include/solver/SolverBody.h', 'App/include/solver/SolverConfig.h',
             'App/include/solver/SolverContainers.h', 'App/include/solver/SolverKernel.h',
             'Base/include/rbx/ArrayDynamic.h')
ENV = dict(os.environ, EMSDK=str(SDK), EM_CONFIG=str(SDK / '.emscripten'),
           EM_CACHE=str(ROOT / 'work/wasm-client/emscripten-cache'))


def run(command):
    subprocess.run([str(x) for x in command], cwd=ROOT, env=ENV, check=True)


def jolt():
    source = WORK / 'JoltPhysics'
    if not source.exists():
        source.parent.mkdir(parents=True, exist_ok=True)
        run(['git', 'clone', '--depth', '1', '--branch', 'v5.7.0',
             'https://github.com/jrouwe/JoltPhysics.git', source])
    commit = subprocess.check_output(['git', '-C', str(source), 'rev-parse', 'HEAD'], text=True).strip()
    if commit != JOLT_COMMIT:
        raise RuntimeError(f'Unexpected Jolt revision: {commit}')
    ninja = WORK / 'python/bin/ninja.exe'
    if not ninja.exists():
        run([sys.executable, '-m', 'pip', 'install', '--target', WORK / 'python', 'ninja==1.13.2'])
    build = WORK / 'build-wasm'
    run(['cmake', '-S', HERE, '-B', build, '-G', 'Ninja',
         f'-DCMAKE_MAKE_PROGRAM={ninja}', f'-DCMAKE_TOOLCHAIN_FILE={SDK / "upstream/emscripten/cmake/Modules/Platform/Emscripten.cmake"}',
         f'-DJOLT_ROOT={source}', '-DCMAKE_BUILD_TYPE=Release', '-DUSE_WASM_SIMD=OFF'])
    run(['cmake', '--build', build, '--target', 'jolt_smoke', '--parallel', '4'])
    run(['node', build / 'jolt_smoke.js'])


def fetch_2016(paths):
    for path in paths:
        dest = REFERENCE / path
        if not dest.is_file():
            dest.parent.mkdir(parents=True, exist_ok=True)
            url = f'https://raw.githubusercontent.com/Artifaqt/ROBLOX2016/{SOURCE_2016}/{path}'
            with urllib.request.urlopen(url, timeout=30) as response:
                dest.write_bytes(response.read())


def simd():
    fetch_2016([f'Base/include/simd/{name}' for name in SIMD_FILES])
    output = REFERENCE / 'simd_2016_smoke.js'
    run([SDK / 'upstream/emscripten/em++.exe', '-std=c++17', '-O1', '-msimd128', '-msse2',
         '-DRBX_SIMD_X86', '-I' + str(HERE / 'compat'), '-I' + str(REFERENCE / 'Base/include'),
         '-I' + str(ROOT / 'tools/rbxgs/Client/boost_1_34_1/src'), HERE / 'simd_2016_smoke.cpp',
         '-sENVIRONMENT=node', '-sEXIT_RUNTIME=1', '-o', output])
    run(['node', output])


def pgs():
    fetch_2016([f'Base/include/simd/{name}' for name in SIMD_FILES] + list(PGS_FILES))
    # The numerical kernel uses only ConstraintVariables from this header.
    # Preserve its original definition verbatim while isolating the probe from
    # the unrelated 2016 game-world classes in the remainder of the header.
    source = (REFERENCE / 'App/include/solver/Constraint.h').read_text(encoding='utf-8')
    start = source.index('class ConstraintVariables\n')
    end = source.index('\n//\n// MovingRegression', start)
    header = REFERENCE / 'kernel-include/solver/Constraint.h'
    header.parent.mkdir(parents=True, exist_ok=True)
    header.write_text('#pragma once\n#include "solver/ConstraintJacobian.h"\n'
                      '#include "solver/SolverBody.h"\nnamespace RBX {\n'
                      'class DebugSerializer;\n' + source[start:end] + '\n}\n', encoding='utf-8')
    includes = [REFERENCE / 'kernel-include', HERE / 'pgs2016-compat', HERE / 'compat',
                REFERENCE / 'App/include', REFERENCE / 'Base/include',
                ROOT / 'work/wasm-client/datamodel-probe/g3d-include',
                ROOT / 'tools/rbxgs/Client/boost_1_34_1/src']
    if not (includes[-2] / 'G3D/Vector3.h').is_file():
        raise RuntimeError('The browser datamodel probe G3D headers are missing')
    output = REFERENCE / 'pgs_2016_smoke.js'
    compiler = SDK / 'upstream/emscripten/em++.exe'
    flags = ['-std=c++17', '-O1', '-msimd128', '-msse2', '-DRBX_SIMD_X86',
             '-Wno-deprecated-declarations', *['-I' + str(p) for p in includes]]
    build = REFERENCE / 'kernel-build'
    build.mkdir(parents=True, exist_ok=True)
    sources = [REFERENCE / 'App/solver/SolverKernel.cpp', REFERENCE / 'App/solver/SolverConfig.cpp',
               HERE / 'pgs2016_backend.cpp']
    objects = []
    for source in sources:
        obj = build / (source.stem + '.o')
        run([compiler, *flags, '-c', source, '-o', obj])
        objects.append(obj)
    archive = build / 'libroconstruct_pgs2016.a'
    run([SDK / 'upstream/emscripten/emar.exe', 'rcs', archive, *objects])
    run([compiler, *flags, HERE / 'pgs_2016_smoke.cpp', archive, '-sENVIRONMENT=node',
         '-sEXIT_RUNTIME=1', '-sSTACK_SIZE=1048576', '-o', output])
    run(['node', output])


def networking():
    build = REFERENCE / 'network-build'
    build.mkdir(parents=True, exist_ok=True)
    compiler = SDK / 'upstream/emscripten/em++.exe'
    obj = build / 'replication2016_priority.o'
    archive = build / 'libroconstruct_network2016.a'
    output = build / 'replication_2016_smoke.js'
    run([compiler, '-std=c++17', '-O2', '-c', HERE / 'replication2016_priority.cpp', '-o', obj])
    run([SDK / 'upstream/emscripten/emar.exe', 'rcs', archive, obj])
    run([compiler, '-std=c++17', '-O2', HERE / 'replication_2016_smoke.cpp', archive,
         '-sENVIRONMENT=node', '-sEXIT_RUNTIME=1', '-o', output])
    run(['node', output])


BULLET_COMMIT = '2c204c49e56ed15ec5fcfa71d199ab6d6570b3f5'  # bullet3 3.25
BULLET_WORK = ROOT / 'work/wasm-client/experimental-bullet'


def bullet():
    """Bullet Physics (zlib) — the open-source Havok-class rigid-body solver.

    The proprietary Havok SDK is not available to embed; Bullet provides the
    same class of solver (rigid bodies, fixed/hinge constraints with motors,
    contact manifolds) under a permissive license, behind the same adapter
    surface as the Jolt backend (solver mode 3)."""
    source = BULLET_WORK / 'bullet3'
    if not source.exists():
        source.parent.mkdir(parents=True, exist_ok=True)
        run(['git', 'clone', '--depth', '1', '--branch', '3.25',
             'https://github.com/bulletphysics/bullet3.git', source])
    commit = subprocess.check_output(['git', '-C', str(source), 'rev-parse', 'HEAD'], text=True).strip()
    if BULLET_COMMIT and commit != BULLET_COMMIT:
        raise RuntimeError(f'Unexpected Bullet revision: {commit}')
    if not BULLET_COMMIT:
        print(f'NOTE: pin BULLET_COMMIT = {commit!r} in build_probes.py')
    ninja = WORK / 'python/bin/ninja.exe'
    if not ninja.exists():
        run([sys.executable, '-m', 'pip', 'install', '--target', WORK / 'python', 'ninja==1.13.2'])
    build = BULLET_WORK / 'build-wasm'
    run(['cmake', '-S', source, '-B', build, '-G', 'Ninja',
         f'-DCMAKE_MAKE_PROGRAM={ninja}', f'-DCMAKE_TOOLCHAIN_FILE={SDK / "upstream/emscripten/cmake/Modules/Platform/Emscripten.cmake"}',
         '-DCMAKE_BUILD_TYPE=Release', '-DBUILD_BULLET2_DEMOS=OFF', '-DBUILD_CPU_DEMOS=OFF',
         '-DUSE_GRAPHICAL_BENCHMARK=OFF', '-DBUILD_EXTRAS=OFF', '-DBUILD_UNIT_TESTS=OFF',
         '-DBUILD_OPENCL_DEMOS=OFF', '-DBUILD_BULLET2_LIBRARY=ON', '-DCMAKE_POLICY_VERSION_MINIMUM=3.5'])
    run(['cmake', '--build', build, '--parallel', '4'])
    out = BULLET_WORK / 'build-wasm-out'
    out.mkdir(parents=True, exist_ok=True)
    compiler = SDK / 'upstream/emscripten/em++.exe'
    for name in ('bullet_backend', 'world2008_bullet'):
        run([compiler, '-std=c++17', '-O1', '-c', HERE / f'{name}.cpp',
             '-I' + str(source / 'src'), '-I' + str(HERE), '-o', out / f'{name}.o'])
    archive = out / 'libroconstruct_bullet.a'
    libs = [out / 'bullet_backend.o', out / 'world2008_bullet.o',
            build / 'lib/libBulletDynamics.a',
            build / 'lib/libBulletCollision.a',
            build / 'lib/libLinearMath.a']
    run([SDK / 'upstream/emscripten/emar.exe', 'rcs', archive, *libs])
    run([compiler, '-std=c++17', '-O1', HERE / 'bullet_smoke.cpp', archive,
         build / 'lib/libBulletDynamics.a', build / 'lib/libBulletCollision.a', build / 'lib/libLinearMath.a',
         '-I' + str(source / 'src'), '-I' + str(HERE),
         '-sENVIRONMENT=node', '-sEXIT_RUNTIME=1', '-sSTACK_SIZE=1048576', '-o', out / 'bullet_smoke.js'])
    run(['node', out / 'bullet_smoke.js'])


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('probe', choices=['jolt', 'simd', 'pgs', 'network', 'bullet', 'all'], default='all', nargs='?')
    args = parser.parse_args()
    if os.name == 'nt':
        ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(), 0x00004000)
    if args.probe in ('jolt', 'all'):
        jolt()
    if args.probe in ('simd', 'all'):
        simd()
    if args.probe in ('pgs', 'all'):
        pgs()
    if args.probe in ('network', 'all'):
        networking()
    if args.probe in ('bullet', 'all'):
        bullet()
