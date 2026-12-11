import os,re,subprocess,sys
from pathlib import Path
h=Path(__file__).resolve().parent;p=h/'auto'/'linked-audit-20261128';mp=p/'map.map'
m=re.search(r'^\s*\S+\s+\?ProcessException@RobloxCrashReporter@@\S*\s+([0-9a-f]{8})\s',mp.read_text(errors='replace'),re.M)
env=dict(os.environ,FASTFWD='0',ROC_IE_ALLOW='1',ROC_PROBE_VISIBLE='1',SECOND_CHANCE_ONLY='1',POSTCMD='0xE100',BPIMP='_invalid_parameter_noinfo,_purecall,abort,_invoke_watson,_crt_debugger_hook,_amsg_exit',PROBE_IDLE='12')
if m:env.update(BPENTRY=m.group(1),ENTRY_MEM='**esp+4')
for label,exe in [('baseline','RobloxQTImportBaseline.exe'),('batch','RobloxQTBatchAudit.exe'),('baseline2','RobloxQTImportBaseline.exe'),('batch2','RobloxQTBatchAudit.exe')]:
 r=subprocess.run([sys.executable,str(h.parents[1]/'work/native-client/shortcut/crashsite.py'),str(h/'run'/exe),str(mp),'40'],capture_output=True,text=True,env=env,cwd=h)
 (p/('repeat-'+label+'.log')).write_text(r.stdout+r.stderr,encoding='utf-8')
 lines=r.stdout.splitlines(); post=next((i for i,x in enumerate(lines) if x.startswith('POSTCMD')),len(lines))
 print(label,'exit',r.returncode,'throw before/after',sum(x.startswith('C++ throw') for x in lines[:post]),sum(x.startswith('C++ throw') for x in lines[post:]),'no crash',any(x.startswith('no crash') for x in lines),flush=True)
