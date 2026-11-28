import os,re,subprocess,sys
from pathlib import Path
h=Path(__file__).resolve().parent
p=h/'auto'/'linked-audit-20261128'; mp=p/'map.map'
m=re.search(r'^\s*\S+\s+\?ProcessException@RobloxCrashReporter@@\S*\s+([0-9a-f]{8})\s',mp.read_text(errors='replace'),re.M)
env=dict(os.environ,FASTFWD='0',ROC_IE_ALLOW='1',ROC_PROBE_VISIBLE='1',SECOND_CHANCE_ONLY='1',POSTCMD='0xE100',BPIMP='_invalid_parameter_noinfo,_purecall,abort,_invoke_watson,_crt_debugger_hook,_amsg_exit',PROBE_IDLE='12')
if m:env.update(BPENTRY=m.group(1),ENTRY_MEM='**esp+4')
exe=h/'run'/'RobloxQTBatchAudit.exe'
run=subprocess.run([sys.executable,str(h.parents[1]/'work/native-client/shortcut/crashsite.py'),str(exe),str(mp),'40'],capture_output=True,text=True,env=env,cwd=h)
(p/'batch-probe.log').write_text(run.stdout+run.stderr,encoding='utf-8')
for line in run.stdout.splitlines():
 if line.startswith(('POSTCMD','exception','ENTRY hit','process exited','no crash','C++ throw')):print(line,flush=True)
if run.returncode:raise SystemExit(run.returncode)
