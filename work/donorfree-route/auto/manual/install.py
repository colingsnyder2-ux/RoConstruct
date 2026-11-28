"""python install.py ADDR CANDFILE : install a hand-fixed variant if it verifies better than the current file (backup first)."""
import sys,json
from lib import *
a,c=sys.argv[1],Path(sys.argv[2]); f=NC/('AutoRecover_%s.cpp'%a)
from glob import glob
assert old(f) or glob(str(M/'backup'/('AutoRecover_%s.p*.cpp'%a))),'file fresh (job may be writing)'
n='AutoRecover_%s.cpp'%a
c0=score_files([f]).get(n,(-1,False)); 
if c0[1]: sys.exit('already exact')
backup(a); f.write_text(c.read_text(encoding='utf8'),encoding='utf8',newline='\n')
c1=score_files([f]).get(n,(-1,False)); print(a,c0[0],'->',c1)
if c1[0]<c0[0]:
    import glob; b=sorted(glob.glob(str(M/'backup'/('AutoRecover_%s.p*.cpp'%a))),key=lambda p:int(p.split('.p')[-2][-0:] if False else p.rsplit('.p',2)[-2].split('.p')[-1] if False else p.split('.p')[1].split('.')[0]))[-1]
    shutil.copy2(b,f); sys.exit('reverted')
if c1[1]:
    st=json.loads((M/'state.json').read_text()); st['exact']=sorted(set(st['exact'])|{a}); (M/'state.json').write_text(json.dumps(st)); print('EXACT',a)
