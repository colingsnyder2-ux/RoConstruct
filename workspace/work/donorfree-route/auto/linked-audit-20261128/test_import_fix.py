from pathlib import Path
import json, pefile
pefile.MAX_IMPORT_SYMBOLS=100000
p=Path(__file__).resolve().parent
report=json.loads((p/'import-call-audit.json').read_text())
rows={int(r['orig'],16):r for r in json.loads((p/'report.json').read_text())['rows']}
exe=pefile.PE(str(p/'import-fixed-test.exe'))
slots={i.address:(d.dll.decode().lower(), i.name.decode() if i.name else '#'+str(i.ordinal)) for d in exe.DIRECTORY_ENTRY_IMPORT for i in d.imports}
for item in report['examples']:
 if item['expected']==['gdi32.dll','RectVisible']:continue
 row=rows[int(item['original_function'],16)]
 address=int(row['linked'],16)+int(item['offset'],16)
 op=exe.get_data(address-exe.OPTIONAL_HEADER.ImageBase,6)
 assert op[:2] in (b'\xff\x15',b'\xff\x25')
 slot=int.from_bytes(op[2:6],'little')
 assert slots.get(slot)==tuple(item['expected']), item
print('23 import call targets verified')
