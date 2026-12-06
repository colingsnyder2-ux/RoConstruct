"""nc_build.py SRC.cpp [SRC.cpp ...] : compile native-classes sources with native_check_runner (2 workers),
copy each unit's candidate.obj to out/one-build/native-sources/<Stem>.obj (mapped by the unit's own source path, never by index).
One line per source: stem status obj."""
import sys, json, subprocess, shutil, pathlib, re
R = pathlib.Path(r'C:\Users\colin\RoConstruct'); NS = R / 'out/one-build/native-sources'
srcs = [pathlib.Path(s).stem for s in sys.argv[1:]]
man = R / 'work/native-client/link/_ncb-manifest.json'
man.write_text(json.dumps({'jobs': [{'source': 'native-classes/%s.cpp' % s, 'checks': []} for s in srcs]}))
out = subprocess.run([sys.executable, str(R / 'rebuild/2008-06/tests/native_check_runner.py'), '--workers', '2', 'run', str(man)], capture_output=True, text=True).stdout
run = pathlib.Path(json.loads(out.strip().splitlines()[-1])['run'])
for u in sorted(run.glob('unit-*')):
    txt = ' '.join(p.read_text(errors='replace') for p in u.glob('*.json'))
    m = re.search(r'native-classes[\\/]+([A-Za-z0-9_]+)\.cpp', txt)
    stem = m and m.group(1); obj = u / 'candidate.obj'
    if stem and obj.exists():
        shutil.copy(obj, NS / (stem + '.obj')); print(stem, 'ok', NS / (stem + '.obj'))
    else:
        print(stem or u.name, 'FAIL')
