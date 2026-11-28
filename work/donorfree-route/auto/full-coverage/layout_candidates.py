"""Find candidate object-member displacement changes in paired function bodies."""
import collections,difflib,json
from pathlib import Path
import capstone,pefile
from capstone.x86 import X86_OP_REG,X86_OP_IMM,X86_OP_MEM

HERE=Path(__file__).resolve().parent; SRC=HERE.parent/'linked-audit-20261128'
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32);md.detail=True

def token(ins):
 ops=[]
 for o in ins.operands:
  if o.type==X86_OP_REG:ops.append(('r',o.reg,o.size))
  elif o.type==X86_OP_IMM:ops.append(('i',o.size))
  elif o.type==X86_OP_MEM:ops.append(('m',o.mem.segment,o.mem.base,o.mem.index,o.mem.scale,o.size))
  else:ops.append(('other',o.type))
 return (ins.id,tuple(ops))

def main():
 orig=pefile.PE(str(SRC/'original.exe'),fast_load=True);built=pefile.PE(str(SRC/'rebuilt.exe'),fast_load=True)
 analysis={x['addr']:x for x in map(json.loads,(SRC/'analysis.jsonl').read_text().splitlines())}
 registry=json.loads((SRC/'registry.json').read_text()); rows=json.loads((SRC/'report.json').read_text())['rows']
 symbols=collections.defaultdict(list)
 for line in (SRC/'map.map').open(errors='replace'):
  p=line.split()
  if len(p)<4 or not p[1].startswith('?') or not p[0].startswith('0001:'):continue
  try:symbols[int(p[2],16)].append(p[1])
  except ValueError:continue
 counts=collections.Counter(); findings=[]; classes=collections.Counter()
 for row in rows:
  if row.get('kind')!='code' or row.get('masked_equal'):continue
  source=int(row['orig'],16);dest=int(row['linked'],16);size=analysis.get(row['orig'],{}).get('size') or 0
  if not 0<size<=4096:counts['skipped_extent']+=1;continue
  old=list(md.disasm(orig.get_data(source-orig.OPTIONAL_HEADER.ImageBase,size),source))
  new=list(md.disasm(built.get_data(dest-built.OPTIONAL_HEADER.ImageBase,size+64),dest))
  if not old or len(old)>600 or len(new)>650:counts['skipped_complex']+=1;continue
  counts['functions_compared']+=1
  matcher=difflib.SequenceMatcher(None,[token(i) for i in old],[token(i) for i in new],autojunk=False)
  meta=registry.get(row['orig']) or {};owner=meta.get('owner_class') or None
  name=meta.get('name') or ''
  if not owner:
   decorated=next((s for s in symbols[dest] if '@' in s and not s.startswith('??_')),None)
   if decorated:name=decorated
  for block in matcher.get_matching_blocks():
   for x in range(block.size):
    a=old[block.a+x];b=new[block.b+x]
    for j,op in enumerate(a.operands):
     if op.type!=X86_OP_MEM or not op.mem.base or op.mem.index:continue
     base=md.reg_name(op.mem.base)
     if base in ('esp','ebp','eip'):continue
     other=b.operands[j]
     if op.mem.disp==other.mem.disp:continue
     counts['displacement_candidate_sites']+=1
     key=(owner or 'unknown',op.mem.disp,other.mem.disp);classes[key]+=1
     findings.append({'function':row['orig'],'linked':row['linked'],'owner_class':owner,'name':name,
       'original_instruction':'%08x'%a.address,'linked_instruction':'%08x'%b.address,
       'original':a.mnemonic+' '+a.op_str,'rebuilt':b.mnemonic+' '+b.op_str,
       'base_register':base,'original_displacement':op.mem.disp,'rebuilt_displacement':other.mem.disp})
 out={'counts':dict(counts),'groups':[{'owner_class':k[0],'original_displacement':k[1],'rebuilt_displacement':k[2],'sites':n} for k,n in classes.most_common()],
      'findings':findings,
      'limits':'Only paired ordinary functions previously classified as non-matching, aligned by instruction and operand shape. Registers may point to another class or temporary rather than this; changed offsets can be intentional. Function identity and extent are inferred. Not a size, inheritance, RTTI, or complete layout proof.'}
 (HERE/'layout-candidates.json').write_text(json.dumps(out,indent=2),encoding='utf-8')
 print(json.dumps({'counts':out['counts'],'groups':out['groups'][:10], 'drag':[x for x in findings if x['function']=='0066d0d0']},indent=2))
if __name__=='__main__':main()
