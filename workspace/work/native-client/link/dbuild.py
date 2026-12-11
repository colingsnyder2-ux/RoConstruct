"""dbuild.py LIB OUTLIB UNIT... : recompile UNITs of LIB (from their cache *.command.json) inside the original build
tree layout so __FILE__ strings match the 2008-06 original: cwd = d:\\Roblox\\Releases\\2008.06.17\\Client\\Rendering\\g3d
(subst D: + junction to the rbx2008 G3D tree), relative source arg .\\glg3dcpp\\X.cpp / .\\G3Dcpp\\X.cpp, /I via d:\\.
Writes OUTLIB with LIB's member order, the UNITs replaced. Same compiler, flags and source bytes: only path strings change."""
import sys, json, re, shutil
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[3]))
from roc import rebuild
D = r'd:\Roblox\Releases\2008.06.17\Client\Rendering\g3d'
SUBDIR = {'GLG3Dcpp': 'glg3dcpp'}  # original spelling per project folder (.\glg3dcpp\VAR.cpp, .\G3Dcpp\GImage.cpp)
lib, outlib, units = Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve(), sys.argv[3:]
tc = rebuild.toolchain(); od = outlib.parent / ('cache-' + outlib.stem); od.mkdir(parents=True, exist_ok=True)
c, t = rebuild.run(tc, 'lib', ['/nologo', '/list', str(lib)], '.'); members = t.splitlines()
for u in units:
    m = next(x for x in members if Path(x).stem.lower() == u.lower())
    d = json.load(open(Path(m).with_suffix('.command.json')))
    tree = re.search(r'/I(\S*g3d-6\.09-rbx2008-[0-9a-f]+)$', next(a for a in d['args'] if 'rbx2008' in a))[1]
    args = []
    for a in d['args']:
        if a == '/showIncludes': continue
        if a.startswith('/Fo'): a = '/Fo' + str(od / (u + '.obj'))
        elif a == d['args'][-1]:
            rel = Path(a).relative_to(tree); sub = SUBDIR.get(rel.parts[0], rel.parts[0])
            a = '.\\' + '\\'.join((sub,) + rel.parts[1:])
        else: a = a.replace(tree, D)
        args.append(a)
    c, t = rebuild.run(tc, 'cl', args, D)
    print(u, 'ok' if c == 0 else 'FAIL\n' + t[-800:])
new = [str(od / (Path(x).stem + '.obj')) if Path(x).stem.lower() in [u.lower() for u in units] else x for x in members]
c, t = rebuild.run(tc, 'lib', ['/nologo', '/out:' + str(outlib)] + new, '.'); print('lib', c, t[-300:])
