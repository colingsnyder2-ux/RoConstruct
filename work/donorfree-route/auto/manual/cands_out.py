"""python cands_out.py ADDR... : for verified-exact CLEAN drafts (no own struct/class, not initializer/0x7c-0x80 range, not already listed)
compile once via the runner (like autorecover) and append '<addr> <results.json>' to auto/llm_candidates.txt after re-checking exact."""
import sys,json
from lib import *
inv=load_inv(); lc=A/'llm_candidates.txt'
have=lc.read_text() if lc.exists() else ''
for a in sys.argv[1:]:
    f=NC/('AutoRecover_%s.cpp'%a)
    if a in [l.split()[0] for l in have.splitlines() if l.strip()]: print(a,'already listed'); continue
    if excluded(a,inv): print(a,'skip: initializer/range/non-target'); continue
    s=f.read_text(encoding='utf8',errors='replace')
    if own_class(s): print(a,'skip: defines own struct/class'); continue
    if not score_files([f]).get('AutoRecover_%s.cpp'%a,(0,False))[1]: print(a,'skip: not exact now'); continue
    man=M/('cm_%s.json'%a); man.write_text(json.dumps({'compiler_build':21022,'jobs':[{'source':'native-classes/'+f.name}]}))
    for _ in range(4):
        r=subprocess.run([sys.executable,str(R/'rebuild/2008-06/tests/native_check_runner.py'),'run',str(man),'--workers','1'],cwd=R,capture_output=True,text=True)
        if 'inputs changed' not in r.stdout: break
    try: res=json.loads(r.stdout.strip().splitlines()[-1])['results']
    except Exception: print(a,'runner failed'); continue
    with open(lc,'a') as fh: fh.write('%s %s\n'%(a,res))
    print(a,'listed',res)
