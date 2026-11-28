import json, subprocess, sys
from pathlib import Path
ROOT = Path(r'C:\Users\colin\RoConstruct')
sys.path.insert(0, str(ROOT))
from roc import match
src = ROOT / 'work/donorfree-route/auto/manual/gemini/test_thiscall.cpp'
man = ROOT / 'work/donorfree-route/auto/manual/gemini/test_sym_manifest.json'
man.write_text(json.dumps({'compiler_build':21022,'jobs':[{'source':str(src)}]}))
out = subprocess.run([sys.executable, str(ROOT/'rebuild/2008-06/tests/native_check_runner.py'),'run',str(man),'--workers','1'],capture_output=True,text=True,cwd=str(ROOT))
d = json.loads(out.stdout.strip().splitlines()[-1])
print('state',d['state'])
if d['state']!='complete':
    print(d.get('issues')); sys.exit(1)
rows = json.load(open(d['results']))
for r in rows:
    print('status', r['status'])
    if r['status']!='complete':
        print(open(r['object'].replace('candidate.obj','compile.log')).read()[-800:]); continue
    for n,c,rel in match.coff_functions(Path(r['object']).read_bytes()):
        print('sym', repr(n), len(c), c.hex(' '))
