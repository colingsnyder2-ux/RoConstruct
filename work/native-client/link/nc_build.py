"""nc_build.py SRC.cpp[:ADDR:SYMBOL] ... (ADDR:SYMBOL adds a score check) : compile native-classes sources with native_check_runner (2 workers),
copy each unit's candidate.obj to out/one-build/native-sources/<Stem>.obj (mapped by the unit's own source path, never by index).
One line per source: stem status obj."""
import os, sys, json, subprocess, shutil, pathlib, re
R = pathlib.Path(r'C:\Users\colin\RoConstruct'); NS = R / 'out/one-build/native-sources'
args = [(lambda m: [m.group(1), m.group(2), m.group(3)] if m else [a])(re.match(r'(.+):([0-9a-fA-F]{8}):([^:]+)$', a)) for a in sys.argv[1:]]
srcs = [pathlib.Path(a[0]).stem for a in args]
CANON = {l.strip().strip('"').replace(chr(92), '/').rsplit('/', 1)[-1].lower() for l in open(R / 'work/native-client/link/canonical.rsp')}
man = R / ('work/native-client/link/_ncb-manifest.%d.json' % os.getpid())
man.write_text(json.dumps({'jobs': [{'source': 'native-classes/%s.cpp' % s, 'checks': [{'addr': a[1], 'symbol': a[2]}] if len(a) > 2 else []} for s, a in zip(srcs, args)]}))
out = subprocess.run([sys.executable, str(R / 'rebuild/2008-06/tests/native_check_runner.py'), '--workers', '2', 'run', str(man)], capture_output=True, text=True).stdout
run = pathlib.Path(json.loads(out.strip().splitlines()[-1])['run'])
for u in sorted(run.glob('unit-*')):
    txt = ' '.join(p.read_text(errors='replace') for p in u.glob('*.json'))
    m = re.search(r'native-classes[\\/]+([A-Za-z0-9_]+)\.cpp', txt)
    stem = m and m.group(1); obj = u / 'candidate.obj'
    if stem and obj.exists():
        dst = (NS / 'cand' if (stem + '.obj').lower() in CANON else NS) / (stem + '.obj'); dst.parent.mkdir(exist_ok=True)
        shutil.copy(obj, dst)  # objs the canonical link uses are never overwritten: propose a swap to cand/ and gate it
        rows = [r for p in u.glob('*.json') for d in [json.loads(p.read_text(errors='replace'))] if isinstance(d, dict) for r in d.get('checks', []) if isinstance(r, dict) and 'score' in r]
        print(stem, 'ok', dst, *('%s:%s:%.2f' % (r.get('addr'), r.get('status'), r.get('score', 0)) for r in rows))
    else:
        print(stem or u.name, 'FAIL')
