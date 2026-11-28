"""Independent check: patched operands resolve to original imports, no other bytes changed."""
import json, struct
from pathlib import Path
import capstone, pefile
p=Path(__file__).resolve().parent
base=p.parent/'linked-audit-20261128'
r=json.loads((p/'batch-report.json').read_text())
pefile.MAX_IMPORT_SYMBOLS=100000
orig=pefile.PE(str(base/'original.exe')); built=pefile.PE(str(p/'clientwide-mixed-test.exe'))
def slots(pe):
 return {i.address:(d.dll.decode().lower(),i.name.decode() if i.name else '#'+str(i.ordinal)) for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports}
o,b=slots(orig),slots(built)
old=(base/'rebuilt.exe').read_bytes();new=(p/'clientwide-mixed-test.exe').read_bytes()
allowed=set();md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32);md.detail=True
for x in r['patches']:
 site=x['site'];offset=built.get_offset_from_rva(site-built.OPTIONAL_HEADER.ImageBase)
 original_site=int(x['original_function'],16)+site-int(x['linked_function'],16)
 oi=next(md.disasm(orig.get_data(original_site-orig.OPTIONAL_HEADER.ImageBase,15),original_site))
 ni=next(md.disasm(built.get_data(site-built.OPTIONAL_HEADER.ImageBase,15),site))
 assert oi.id==ni.id and oi.disp_size==ni.disp_size==4
 old_slot=struct.unpack('<I',oi.bytes[oi.disp_offset:oi.disp_offset+4])[0]
 new_slot=struct.unpack('<I',ni.bytes[ni.disp_offset:ni.disp_offset+4])[0]
 assert o[old_slot]==b[new_slot],(hex(site),o.get(old_slot),b.get(new_slot))
 allowed.update(range(offset+ni.disp_offset,offset+ni.disp_offset+4))
rows={r['orig']:r for r in json.loads((base/'report.json').read_text())['rows']}
for x in r['zero_call_patches']:
 site=x['site']; offset=built.get_offset_from_rva(site-built.OPTIONAL_HEADER.ImageBase)
 original_site=int(x['original_function'],16)+site-int(x['linked_function'],16)
 oi=next(md.disasm(orig.get_data(original_site-orig.OPTIONAL_HEADER.ImageBase,5),original_site))
 ni=next(md.disasm(built.get_data(site-built.OPTIONAL_HEADER.ImageBase,5),site))
 assert oi.mnemonic==ni.mnemonic=='call' and oi.operands[0].imm&0xffffffff==int(x['original_target'],16)
 assert ni.operands[0].imm&0xffffffff==int(rows[x['original_target']]['linked'],16)
 allowed.update(range(offset+1,offset+5))
assert len(old)==len(new)
assert all(i in allowed for i,(x,y) in enumerate(zip(old,new)) if x!=y)
print(len(r['patches']),'import references and',len(r['zero_call_patches']),'zero calls independently checked; no unrelated bytes changed')
