from pathlib import Path
import json,sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
import scripttest
scripttest.ieclean.clean=lambda *args:None
root=Path(__file__).resolve().parents[1]
result=scripttest.run(sys.argv[1],(root/'auto/client_compat_properties.lua').read_text(encoding='utf-8-sig'),wait=18)
print(json.dumps(result,indent=2))
r=result.get('R1',{})
sys.exit(0 if r.get('pass')==2 and not r.get('fail') else 1)
