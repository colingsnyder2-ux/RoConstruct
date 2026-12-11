"""Audit relocation-backed pointers. Mappings are candidates, not proof."""
import bisect,collections,json,struct
from pathlib import Path
import pefile

HERE=Path(__file__).resolve().parent
SRC=HERE.parent/'linked-audit-20261128'
def relocations(pe):
 return sorted({x.rva for block in getattr(pe,'DIRECTORY_ENTRY_BASERELOC',[]) for x in block.entries if x.type==3})
def readword(pe,rva):
 data=pe.get_data(rva,4)
 return struct.unpack('<I',data)[0] if len(data)==4 else None

def main():
 original=pefile.PE(str(SRC/'original.exe'));rebuilt=pefile.PE(str(SRC/'rebuilt.exe'))
 analysis={r['addr']:r for r in map(json.loads,(SRC/'analysis.jsonl').read_text().splitlines())}
 rows=json.loads((SRC/'report.json').read_text())['rows']; paired={r['orig']:r for r in rows}
 funcs=sorted((int(r['addr'],16),r.get('size') or 0) for r in analysis.values() if r.get('kind')=='code' and r.get('size'))
 starts=[a for a,_ in funcs];recompiled_relocs=set(relocations(rebuilt));counts=collections.Counter();groups=collections.Counter();examples=[];zero=[]
 for rva in relocations(original):
  va=original.OPTIONAL_HEADER.ImageBase+rva;target=readword(original,rva)
  counts['original_relocations']+=1
  sec=original.get_section_by_rva(rva);section=sec.Name.rstrip(b'\0').decode('ascii','replace') if sec else 'unmapped'
  counts['section_'+section]+=1
  i=bisect.bisect_right(starts,va)-1
  if i<0 or va+4>funcs[i][0]+funcs[i][1]:counts['outside_cataloged_code']+=1;continue
  counts['in_cataloged_code']+=1;function='%08x'%funcs[i][0];row=paired.get(function)
  if not row or not row['masked_equal']:
   counts['caller_unpaired_or_unmatched']+=1;continue
  offset=va-funcs[i][0];other_rva=int(row['linked'],16)-rebuilt.OPTIONAL_HEADER.ImageBase+offset
  if other_rva not in recompiled_relocs:
   counts['linked_relocation_missing_or_moved']+=1;continue
  actual=readword(rebuilt,other_rva)
  if actual is None:counts['linked_pointer_unreadable']+=1;continue
  if actual==0:
   counts['linked_pointer_zero']+=1
   if len(zero)<200:zero.append({'original_function':function,'offset':offset,'original_target':'%08x'%target,'linked_site':'%08x'%(other_rva+rebuilt.OPTIONAL_HEADER.ImageBase)})
  expected=paired.get('%08x'%target)
  if not expected:
   counts['target_not_cataloged_or_unmapped']+=1;continue
  wanted=int(expected['linked'],16)
  if actual==wanted:counts['candidate_target_matches']+=1
  else:
   counts['candidate_target_differs']+=1;key=('%08x'%target,'%08x'%wanted,'%08x'%actual);groups[key]+=1
   if len(examples)<200:examples.append({'original_function':function,'offset':offset,'original_target':key[0],'expected_candidate':key[1],'actual_target':key[2]})
 out={'counts':dict(counts),'candidate_groups':[{'original_target':k[0],'expected_candidate':k[1],'actual_target':k[2],'sites':n} for k,n in groups.most_common()],
      'zero_sites':zero,'sample_differences':examples,
      'limits':'Only PE HIGHLOW relocations are enumerated. Only original relocations inside inferred ordinary functions with same-offset matched callers can be compared; data pointers, indirect runtime targets, imports and other relocation types require separate checks. Mapped target identity remains inferred.'}
 (HERE/'pointer-references.json').write_text(json.dumps(out,indent=2),encoding='utf-8')
 print(json.dumps({'counts':dict(counts),'top_groups':out['candidate_groups'][:10]},indent=2))
if __name__=='__main__':main()
