"""Render a fixed-snapshot coverage report; JSON files retain full detail."""
import html,json
from pathlib import Path
P=Path(__file__).resolve().parent;old=P.parent/'linked-audit-20261128'
def read(path):return json.loads(path.read_text(encoding='utf-8'))
a=read(P/'byte-inventory.json');p=read(P/'pointer-references.json');l=read(P/'layout-candidates.json');v=read(old/'vtable-audit.json');d=read(old/'full-audit.json')
def esc(x):return html.escape(str(x))
def pct(n,d):return f'{n/d*100:.2f}%' if d else 'n/a'
def table(headers,rows):return '<table><thead><tr>'+''.join('<th>'+esc(x)+'</th>' for x in headers)+'</tr></thead><tbody>'+''.join('<tr>'+''.join('<td>'+esc(x)+'</td>' for x in row)+'</tr>' for row in rows)+'</tbody></table>'
def page():
 groups=a['groups'];same=sum(x['equal'] for x in groups.values());different=sum(x['different'] for x in groups.values());missing=sum(x['missing'] for x in groups.values())
 rows=[(name,*[f'{x[k]:,}' for k in ('total','equal','different','missing')]) for name,x in groups.items()]
 c=p['counts'];dc=d['direct_calls']['counts'];vs=v['slots']
 drag=[x for x in l['findings'] if x['function']=='0066d0d0' and x['original_displacement']==132 and x['rebuilt_displacement']==64]
 head='''<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width"><title>2008 executable coverage</title><style>body{font:16px system-ui;color:#17212b;max-width:1120px;margin:2rem auto;padding:0 1rem}h2{margin-top:2rem}table{border-collapse:collapse;width:100%}th,td{text-align:left;vertical-align:top;border-bottom:1px solid #ddd;padding:.55rem}th{background:#eef2f5}.notice{background:#fff1cd;padding:1rem;border-radius:6px}code{overflow-wrap:anywhere}</style><h1>2008 executable coverage</h1><p>Frozen 2026-11-28 snapshot</p><p class="notice"><strong>No overall semantic or class-layout percentage is proven.</strong> Literal file offsets, inferred functions, candidate bindings and runtime behavior are different measurements. Unknown is not a failure or a pass.</p>'''
 body='<h2>Every file byte: literal offsets</h2><p>'+esc(f'Original {a["original_bytes"]:,} bytes: {same:,} equal at the same file offset ({pct(same,a["original_bytes"])}), {different:,} different, {missing:,} absent. Rebuilt has {a["rebuilt_extra_bytes"]:,} extra bytes after the original file length.')+'</p><p>Section moves shift bytes; this is not a behavior or function-similarity score. Every original byte is counted once under the category priority in byte-inventory.json. “Uncataloged” means no inferred function range, not proven unused.</p>'+table(['Original region','Bytes','Same offset','Different','Missing'],rows)
 body+='<h3>Rebuilt-only bytes by section</h3>'+table(['Section','Bytes'],[(k,f'{v:,}') for k,v in a['rebuilt_extra_by_section'].items()])
 body+='<h2>References</h2>'+table(['Measure','Result','Meaning'],[
 ('Direct calls',f"{dc['direct_match_candidate']:,} candidate matches / {dc['direct_total']:,} observed",f"{dc['direct_different_candidate']:,} candidate differences, {dc['direct_unknown']:,} unknown; {dc['direct_zero']} calls to zero in this snapshot."),
 ('Indirect calls',f"{dc['indirect_unknown']:,} observed",'Targets unknown; requires runtime or stronger static proof.'),
 ('HIGHLOW relocation-backed pointers',f"{c['original_relocations']:,} original entries",f"{c['candidate_target_matches']:,} candidate matches; {c['candidate_target_differs']:,} candidate differences; most targets cannot be mapped. See pointer-references.json."),
 ('Imports',f"{d['imports']['present_in_rebuilt']:,} / {d['imports']['original']:,} original entries present",'Name presence only; missing names can have alternate linkage.')])
 body+='<h2>Class layout and vtables</h2>'+table(['Measure','Result','Meaning'],[
 ('Vtable addresses mapped',f"{v['mapped_unique_original_addresses']:,} / {v['original_unique_table_addresses']:,}",'Candidate identities, primary and secondary tables; table discovery is incomplete.'),
 ('Mapped slots',f"{vs['matching_expected']:,} matches / {vs['mapped_slots']:,} mapped slots",f"{vs['different_expected']:,} candidate differences; {vs['unknown_expected']:,} unknown. Slots can duplicate an original table."),
 ('Memory displacement candidates',f"{l['counts']['displacement_candidate_sites']:,} sites in {l['counts']['functions_compared']:,} compared functions",'Only a subset of nonmatching functions. Base register may not refer to the stated class.'),
 ('Class sizes, offsets, inheritance', 'Unknown','No complete trusted layout inventory; displacements alone cannot establish field identities.')])
 if drag:
  x=drag[0];body+='<p><strong>Known drag candidate:</strong> '+esc(x['original_instruction']+' '+x['original']+'; '+x['linked_instruction']+' '+x['rebuilt'])+'. Original expects World +0x84; rebuilt used +0x40. An isolated fix exists; actual drag test still needed.</p>'
 body+='<h2>Input hashes</h2><ul>'+''.join('<li>'+esc(k)+': <code>'+esc(h)+'</code></li>' for k,h in a['source_sha256'].items())+'</ul><p>Full details: <a href="byte-inventory.json">byte inventory</a>, <a href="pointer-references.json">pointer references</a>, <a href="layout-candidates.json">layout candidates</a>, <a href="../linked-audit-20261128/vtable-audit.json">vtable audit</a>, <a href="../linked-audit-20261128/dashboard.html">earlier dashboard</a>. These files are snapshot-specific.</p>'
 return head+body+'</html>'
if __name__=='__main__':
 (P/'dashboard.html').write_text(page(),encoding='utf-8');print(P/'dashboard.html')
