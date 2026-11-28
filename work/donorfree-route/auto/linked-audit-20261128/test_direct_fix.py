import json, struct
from pathlib import Path
import pefile
p=Path(__file__).resolve().parent
report=json.loads((p/'direct-groups.json').read_text())
group=next(x for x in report['groups'] if x['original_target']=='00401680')
pe=pefile.PE(str(p/'batch-fixed-test.exe'),fast_load=True)
for site in group['sites']:
 addr=int(site['linked_site'],16)
 b=pe.get_data(addr-pe.OPTIONAL_HEADER.ImageBase,5)
 assert b[0]==0xe8
 target=(addr+5+struct.unpack('<i',b[1:])[0])&0xffffffff
 assert target==int(group['expected'],16), (hex(addr),hex(target))
print('9 MFC error-handler call targets verified')
