"""python hdiff.py ADDR [--src FILE]: compile native-classes/AutoRecover_ADDR.cpp (or FILE copied over it), print exact_check
and the instruction diff vs the original (roc native-asm --obj). Hand-fix helper (2026-11-24)."""
import json, subprocess, sys, shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
H = ROOT / 'work/donorfree-route'
NC = ROOT / 'rebuild/2008-06/native-classes'
addr = sys.argv[1]
f = NC / (sys.argv[sys.argv.index('--file') + 1] if '--file' in sys.argv else 'AutoRecover_%s.cpp' % addr)
if '--src' in sys.argv:
    shutil.copy(sys.argv[sys.argv.index('--src') + 1], f)
run = lambda c: subprocess.run(c, capture_output=True, text=True, cwd=ROOT, encoding='utf-8', errors='replace')
man = H / 'auto/manual/m_%s.json' % addr if False else H / 'auto/manual' / ('m_%s.json' % addr)
man.write_text(json.dumps({'compiler_build': 21022, 'jobs': [{'source': 'native-classes/' + f.name}]}))
r = run([sys.executable, str(ROOT / 'rebuild/2008-06/tests/native_check_runner.py'), 'run', str(man), '--workers', '1'])
d = json.loads(r.stdout.strip().splitlines()[-1])
if d['state'] != 'complete':
    log = Path(d['run']) / 'unit-000' / 'compile.log'
    print('COMPILE FAILED', d.get('issues'))
    print(log.read_text(errors='replace')[-2000:] if log.exists() else r.stdout[-2000:])
    sys.exit(1)
print('results', d['results'])
print(run([sys.executable, str(H / 'exact_check.py'), 'native-classes/' + f.name]).stdout.strip().splitlines()[-1])
rows = json.load(open(d['results']))
rows = rows if isinstance(rows, list) else rows['results']
obj = rows[0]['object']
sys.path.insert(0, str(ROOT))
from roc.rebuild import coff_externals
syms = [n for n, dd in coff_externals(Path(obj).read_bytes()).items() if dd and addr in n]
names = json.load(open(ROOT / 'work/native-client/layout/function-files.json'))
nm = (names.get(addr) or {}).get('name') or ''
sym = syms[0] if syms else (nm if nm.startswith('?') else '')
print(run([sys.executable, str(ROOT / 'roc.py'), 'native-asm', '2008-06', addr, '--obj', obj, '--context', '2'] + (['--sym', sym] if sym else [])).stdout[:7000])
