import collections,json
from pathlib import Path
import capstone
from capstone.x86 import X86_OP_IMM
import full_audit as audit
p=Path(__file__).resolve().parent
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32);md.detail=True
stats=collections.Counter(); groups={}
for addr,row in audit.analysis.items():
 if row.get('kind')!='code' or not 0<(row.get('size') or 0)<=65536:continue
 src=int(addr,16);n=row['size']; candidate=audit.paired.get(addr)
 if not candidate:continue
 dst=int(candidate['linked'],16)
 target_ins={i.address-dst:i for i in md.disasm(audit.body(audit.rebuilt,dst,n),dst)}
 for ins in md.disasm(audit.body(audit.original,src,n),src):
  if ins.mnemonic!='call' or not ins.operands or ins.operands[0].type!=X86_OP_IMM:continue
  target=ins.operands[0].imm&0xffffffff; expected=audit.paired.get('%08x'%target)
  other=target_ins.get(ins.address-src)
  if not expected or not other or other.mnemonic!='call' or not other.operands or other.operands[0].type!=X86_OP_IMM:continue
  actual=other.operands[0].imm&0xffffffff; exp=int(expected['linked'],16)
  if actual==exp:continue
  orig_target=audit.analysis.get('%08x'%target,{}); size=orig_target.get('size') or 0
  exact=0<size<=65536 and audit.body(audit.rebuilt,actual,size)==audit.body(audit.rebuilt,exp,size)
  key=('%08x'%target,'%08x'%exp,'%08x'%actual)
  g=groups.setdefault(key,{'original_target':key[0],'expected':key[1],'actual':key[2],'target_size':size,'actual_bytes_match_expected':exact,'sites':[]})
  g['sites'].append({'original_function':addr,'original_offset':ins.address-src,'linked_site':'%08x'%other.address,'caller_masked_equal':candidate['masked_equal']})
  stats['different']+=1
  if exact:stats['same_target_bytes']+=1
out={'counts':dict(stats),'groups':sorted(groups.values(),key=lambda g:len(g['sites']),reverse=True),'limits':'Candidate identities and boundaries inferred. Equal target bytes do not prove global data or dynamic effects. Different targets may be valid alternative implementations.'}
(p/'direct-groups.json').write_text(json.dumps(out,indent=2))
print(out['counts']);print([(g['original_target'],g['expected'],g['actual'],len(g['sites']),g['actual_bytes_match_expected']) for g in out['groups'][:15]])
