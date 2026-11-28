import collections, json
from pathlib import Path
import capstone, pefile
from capstone.x86 import X86_OP_MEM
p=Path(__file__).resolve().parent
pefile.MAX_IMPORT_SYMBOLS=100000
orig=pefile.PE(str(p/'original.exe')); built=pefile.PE(str(p/'rebuilt.exe'))
def slots(pe):
 return {i.address:(d.dll.decode().lower(), i.name.decode() if i.name else '#'+str(i.ordinal)) for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports}
a,b=slots(orig),slots(built)
scan=json.loads((p/'report.json').read_text()); analysis={x['addr']:x for x in map(json.loads,(p/'analysis.jsonl').read_text().splitlines())}
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
stats=collections.Counter(); examples=[]
for row in scan['rows']:
 x=analysis.get(row['orig'],{}); n=x.get('size') or 0
 if x.get('kind')!='code' or n<=0 or n>65536: continue
 old=int(row['orig'],16); new=int(row['linked'],16)
 def insns(pe,addr): return list(md.disasm(pe.get_data(addr-pe.OPTIONAL_HEADER.ImageBase,n),addr))
 i2={i.address-new:i for i in insns(built,new)}
 for i in insns(orig,old):
  if i.mnemonic not in ('call','jmp') or not i.operands or i.operands[0].type!=X86_OP_MEM:continue
  m=i.operands[0].mem
  if m.base or m.index:continue
  target=a.get(m.disp & 0xffffffff)
  if not target:continue
  stats['observed_original_import_sites']+=1
  j=i2.get(i.address-old)
  if not j or j.mnemonic!=i.mnemonic or not j.operands or j.operands[0].type!=X86_OP_MEM or j.operands[0].mem.base or j.operands[0].mem.index:
   stats['unpaired']+=1;continue
  slot=j.operands[0].mem.disp & 0xffffffff; actual=b.get(slot)
  if actual==target:stats['same_import']+=1
  elif actual is None:
   stats['unknown_not_iat']+=1
   if len(examples)<30:examples.append(dict(original_function=hex(old),offset=hex(i.address-old),expected=target,linked_slot=hex(slot),actual=actual))
  else:
   stats['different_import']+=1
   if len(examples)<30:examples.append(dict(original_function=hex(old),offset=hex(i.address-old),expected=target,linked_slot=hex(slot),actual=actual))
result={'counts':dict(stats),'examples':examples,'limits':'Same-offset paired function candidates; different layouts and dynamic initialization remain unverified.'}
(p/'import-call-audit.json').write_text(json.dumps(result,indent=2));print(json.dumps(result,indent=2))
