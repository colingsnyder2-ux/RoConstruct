"""python diff1.py ADDR : compile one AutoRecover draft and print the instruction diff vs original."""
import sys,json,subprocess,os
from pathlib import Path
R=Path(__file__).resolve().parents[4]; a=sys.argv[1]
m=R/('work/donorfree-route/auto/manual/d1_%s.json'%a); m.write_text(json.dumps({'compiler_build':21022,'jobs':[{'source':'native-classes/AutoRecover_%s.cpp'%a}]}))
p=subprocess.run([sys.executable,str(R/'rebuild/2008-06/tests/native_check_runner.py'),'run',str(m),'--workers','1'],cwd=R,capture_output=True,text=True)
res=json.loads(p.stdout.strip().splitlines()[-1])['results']; rows=json.load(open(res)); rows=rows if isinstance(rows,list) else rows['results']
obj=rows[0]['object']; sys.path.insert(0,str(R)); from roc.rebuild import coff_externals
sym=[n for n,d in coff_externals(Path(obj).read_bytes()).items() if d and a in n]
print(subprocess.run([sys.executable,str(R/'roc.py'),'native-asm','2008-06',a,'--obj',obj,'--context','2']+(['--sym',sym[0]] if sym else []),cwd=R,capture_output=True,text=True).stdout[:4000])
