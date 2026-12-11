"""Patch verified same-offset import-call candidates in a frozen test copy only."""
import hashlib, json, struct
from pathlib import Path
import pefile

pefile.MAX_IMPORT_SYMBOLS=100000
p=Path(__file__).resolve().parent
source=p/'rebuilt.exe'
inputs=json.loads((p/'inputs.json').read_text())
assert hashlib.sha256(source.read_bytes()).hexdigest()==inputs['rebuilt']['sha256']
report=json.loads((p/'import-call-audit.json').read_text())
rows={int(r['orig'],16):r for r in json.loads((p/'report.json').read_text())['rows']}
pe=pefile.PE(str(source)); image=bytearray(source.read_bytes())
slots={}
for d in pe.DIRECTORY_ENTRY_IMPORT:
 for i in d.imports:
  key=(d.dll.decode().lower(),i.name.decode() if i.name else '#'+str(i.ordinal))
  slots.setdefault(key,[]).append(i.address)
patches={}; skipped=[]
for item in report['examples']:
 row=rows[int(item['original_function'],16)]
 expected=tuple(item['expected']); options=slots.get(expected,[])
 if not row['masked_equal'] or len(options)!=1:
  skipped.append(item);continue
 address=int(row['linked'],16)+int(item['offset'],16)
 pos=pe.get_offset_from_rva(address-pe.OPTIONAL_HEADER.ImageBase)
 assert image[pos:pos+2] in (b'\xff\x15',b'\xff\x25')
 assert struct.unpack_from('<I',image,pos+2)[0]==int(item['linked_slot'],16)
 assert pos not in patches or patches[pos]==options[0]
 patches[pos]=options[0]
for pos,slot in patches.items():struct.pack_into('<I',image,pos+2,slot)
(p/'import-fixed-test.exe').write_bytes(image)
(p/'import-fix-manifest.json').write_text(json.dumps({'source_sha256':hashlib.sha256(source.read_bytes()).hexdigest(),'output_sha256':hashlib.sha256(image).hexdigest(),'patched':len(patches),'skipped':skipped,'warning':'Static experimental test copy; mapped function identities and runtime behavior unverified.'},indent=2))
print('patched',len(patches),'skipped',len(skipped))
