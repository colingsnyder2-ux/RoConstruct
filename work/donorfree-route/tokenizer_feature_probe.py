import json
from pathlib import Path
h=Path(__file__).resolve().parent
source=(h/'scripttest.py').read_text().replace('    ieclean.clean(); exe = os.path.abspath(exe)','    exe = os.path.abspath(exe)')
ns={'__name__':'audit_module','__file__':str(h/'scripttest.py')}
exec(compile(source,str(h/'scripttest.py'),'exec'),ns)
lua=(h/'feature_test.lua').read_text()
out={}
for label,name in [('baseline','RobloxQTImportBaseline.exe'),('tokenizer','RobloxQTTokenizerAudit.exe')]:
 result=ns['run'](str(h/'run'/name),lua)
 out[label]=result
 print(label,json.dumps(result),flush=True)
(h/'auto'/'linked-audit-20261128'/'tokenizer-feature-results.json').write_text(json.dumps(out,indent=2),encoding='utf-8')
