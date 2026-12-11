import collections,json
from pathlib import Path
import capstone,pefile
from capstone.x86 import X86_OP_MEM
p=Path(__file__).resolve().parent
pefile.MAX_IMPORT_SYMBOLS=100000
orig=pefile.PE(str(p/'original.exe')); built=pefile.PE(str(p/'rebuilt.exe'))
def slots(pe):return {i.address:(d.dll.decode().lower(),i.name.decode() if i.name else '#'+str(i.ordinal)) for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports}
a,b=slots(orig),slots(built)
rows=json.loads((p/'report.json').read_text())['rows']; analysis={x['addr']:x for x in map(json.loads,(p/'analysis.jsonl').read_text().splitlines())}
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32);md.detail=True
stats=collections.Counter();examples=[]
for row in rows:
 x=analysis.get(row['orig'],{});n=x.get('size') or 0
 if x.get('kind')!='code' or not 0<n<=65536:continue
 old=int(row['orig'],16);new=int(row['linked'],16)
 def insns(pe,addr):return list(md.disasm(pe.get_data(addr-pe.OPTIONAL_HEADER.ImageBase,n),addr))
 ii={i.address-new:i for i in insns(built,new)}
 for i in insns(orig,old):
  if i.mnemonic in ('call','jmp'):continue
  for k,op in enumerate(i.operands):
   if op.type!=X86_OP_MEM or op.mem.base or op.mem.index:continue
   expected=a.get(op.mem.disp&0xffffffff)
   if not expected:continue
   stats['observed']+=1;j=ii.get(i.address-old)
   if not j or j.mnemonic!=i.mnemonic or k>=len(j.operands) or j.operands[k].type!=X86_OP_MEM or j.operands[k].mem.base or j.operands[k].mem.index:
    stats['unpaired']+=1;continue
   addr=j.operands[k].mem.disp&0xffffffff;actual=b.get(addr)
   if actual==expected:stats['same']+=1
   else:
    stats['different' if actual else 'non_import']+=1
    examples.append({'original_function':row['orig'],'linked_function':row['linked'],'offset':i.address-old,'mnemonic':i.mnemonic,'operand':k,'expected':expected,'actual':actual,'linked_slot':'%08x'%addr,'caller_masked_equal':row['masked_equal']})
out={'counts':dict(stats),'examples':examples,'limits':'Candidate pairing and matching instruction offsets inferred; indirect value use and runtime effects unverified.'}
(p/'import-data-reference-audit.json').write_text(json.dumps(out,indent=2))
print(json.dumps(out,indent=2)[:5000])
