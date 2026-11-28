import hashlib,json,struct
from pathlib import Path
import pefile
p=Path(__file__).resolve().parent
raw=(p/'batch-fixed-test.exe').read_bytes();manifest=json.loads((p/'batch-fix-manifest.json').read_text())
assert hashlib.sha256(raw).hexdigest()==manifest['output_sha256']
pefile.MAX_IMPORT_SYMBOLS=100000
pe=pefile.PE(data=raw); imp={(d.dll.lower(),i.name):i.address for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports}
addr=0x751aa0+213;pos=pe.get_offset_from_rva(addr-pe.OPTIONAL_HEADER.ImageBase);data=bytearray(raw)
assert data[pos:pos+2]==b'\x8b\x1d'
assert struct.unpack_from('<I',data,pos+2)[0]==imp[(b'msvcr90.dll',b'strtok_s')]
struct.pack_into('<I',data,pos+2,imp[(b'msvcr90.dll',b'_mbstok_s')])
(p/'tokenizer-fixed-test.exe').write_bytes(data)
(p/'tokenizer-fix-manifest.json').write_text(json.dumps({'source_sha256':manifest['output_sha256'],'output_sha256':hashlib.sha256(data).hexdigest(),'patched':1,'warning':'Experimental; runtime unverified.'},indent=2))
print('patched 1 tokenizer reference')
