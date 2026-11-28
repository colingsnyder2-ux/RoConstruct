import json, subprocess, sys
from pathlib import Path
ROOT = Path(r'C:\Users\colin\RoConstruct')
sys.path.insert(0, str(ROOT))
from roc import match
ff = json.load(open(ROOT/'work/native-client/layout/function-files.json'))
by_name = {v['name']: a for a, v in ff.items() if isinstance(v, dict) and v.get('name')}
import re
for addr in ['0054b520','0054e6b0']:
    src = 'native-classes/AutoRecover_%s.cpp' % addr
    m = ROOT/'work/donorfree-route/auto/exact_runs' / ('diag-%s.json' % addr)
    m.parent.mkdir(exist_ok=True)
    m.write_text(json.dumps({'compiler_build':21022,'jobs':[{'source':src}]}))
    out = subprocess.run([sys.executable, str(ROOT/'rebuild/2008-06/tests/native_check_runner.py'),
                          'run', str(m), '--workers','1'], cwd=ROOT, capture_output=True, text=True)
    d = json.loads(out.stdout.strip().splitlines()[-1])
    rows = json.load(open(d['results']))
    obj = rows[0]['object']
    names = [f[0] for f in match.coff_functions(Path(obj).read_bytes())]
    print('===', addr, 'symbols:')
    for n in names:
        tag = ''
        if n in by_name: tag = 'BY_NAME->'+by_name[n]
        elif re.match(r'^[_@]?fn_[0-9a-f]{8}(@\d+)?$', n): tag = 'FNADDR'
        print('  ', repr(n), tag)
