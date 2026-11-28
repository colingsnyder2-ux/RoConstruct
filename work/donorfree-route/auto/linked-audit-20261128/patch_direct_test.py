"""Retarget MFC error-handler calls in the isolated import-fixed snapshot."""
import hashlib,json,struct
from pathlib import Path
import pefile
p=Path(__file__).resolve().parent
source=p/'import-fixed-test.exe'; image=bytearray(source.read_bytes())
manifest=json.loads((p/'import-fix-manifest.json').read_text())
assert hashlib.sha256(image).hexdigest()==manifest['output_sha256']
group=next(x for x in json.loads((p/'direct-groups.json').read_text())['groups'] if x['original_target']=='00401680')
pe=pefile.PE(data=bytes(image),fast_load=True)
for site in group['sites']:
 assert site['caller_masked_equal']
 address=int(site['linked_site'],16); pos=pe.get_offset_from_rva(address-pe.OPTIONAL_HEADER.ImageBase)
 assert image[pos]==0xe8
 previous=(address+5+struct.unpack_from('<i',image,pos+1)[0])&0xffffffff
 assert previous==int(group['actual'],16)
 struct.pack_into('<i',image,pos+1,int(group['expected'],16)-address-5)
(p/'batch-fixed-test.exe').write_bytes(image)
(p/'batch-fix-manifest.json').write_text(json.dumps({'source_sha256':manifest['output_sha256'],'output_sha256':hashlib.sha256(image).hexdigest(),'handler_sites':len(group['sites']),'import_sites':manifest['patched'],'scope':'test copy; function identities inferred; behavior not fully verified'},indent=2))
print('patched',len(group['sites']),'error-handler calls')
