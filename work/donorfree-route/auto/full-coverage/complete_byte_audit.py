"""Literal file-offset byte inventory, grouped by original PE regions.

This is not a function- or relocation-aware comparison. All original file bytes
are counted once; additional rebuilt bytes are reported separately.
"""
import collections,hashlib,json,pickle
from pathlib import Path
import pefile

HERE=Path(__file__).resolve().parent
SOURCE=HERE.parent/'linked-audit-20261128'

def paint(labels,start,end,value):
    start=max(0,start);end=min(len(labels),end)
    if start<end:labels[start:end]=bytes([value])*(end-start)

def compare_bytes(original,rebuilt,labels,names):
    if len(original)!=len(labels):raise ValueError('label coverage differs from original length')
    stats={name:dict(total=0,equal=0,different=0,missing=0) for name in names.values()}
    for i,(a,label) in enumerate(zip(original,labels)):
        group=stats[names[label]];group['total']+=1
        if i>=len(rebuilt):group['missing']+=1
        elif a==rebuilt[i]:group['equal']+=1
        else:group['different']+=1
    assert sum(g['total'] for g in stats.values())==len(original)
    return {'groups':{k:v for k,v in stats.items() if v['total']},'original_bytes':len(original),
            'rebuilt_bytes':len(rebuilt),'rebuilt_extra_bytes':max(0,len(rebuilt)-len(original)),
            'original_missing_bytes':max(0,len(original)-len(rebuilt))}

def mapped_file_range(pe,rva,size):
    section=pe.get_section_by_rva(rva)
    if section is None:return None
    delta=rva-section.VirtualAddress
    if delta<0 or delta>=section.SizeOfRawData:return None
    return section.PointerToRawData+delta, min(size,section.SizeOfRawData-delta)

def main():
    inputs=json.loads((SOURCE/'inputs.json').read_text())
    raw=(SOURCE/'original.exe').read_bytes();rebuilt=(SOURCE/'rebuilt.exe').read_bytes()
    for key,data in [('original',raw),('rebuilt',rebuilt)]:
        if hashlib.sha256(data).hexdigest()!=inputs[key]['sha256']:raise ValueError(key+' snapshot changed')
    pefile.MAX_IMPORT_SYMBOLS=100000
    pe=pefile.PE(data=raw)
    names={0:'unmapped_file_bytes',1:'pe_headers',2:'uncataloged_code',3:'rdata_other',4:'data_other',5:'tls',6:'resource_region',7:'relocations',8:'other_section',9:'cataloged_code',10:'cataloged_generated',11:'cataloged_adjustor',12:'cataloged_thunk',13:'cataloged_exception_handling',14:'vtable_candidate',15:'import_table_subset'}
    labels=bytearray(len(raw));paint(labels,0,min(pe.OPTIONAL_HEADER.SizeOfHeaders,len(raw)),1)
    sections={b'.text':2,b'.rdata':3,b'.data':4,b'.tls':5,b'.rsrc':6,b'.reloc':7}
    for section in pe.sections:
        paint(labels,section.PointerToRawData,section.PointerToRawData+section.SizeOfRawData,sections.get(section.Name.rstrip(b'\0'),8))
    functions=0
    for line in (SOURCE/'analysis.jsonl').open(encoding='utf-8'):
        row=json.loads(line);size=row.get('size') or 0;kind=row.get('kind');addr=row.get('addr')
        cls={'code':9,'gen':10,'adjustor':11,'thunk':12,'eh':13}.get(kind)
        if not cls or not size or not addr:continue
        region=mapped_file_range(pe,int(addr,16)-pe.OPTIONAL_HEADER.ImageBase,size)
        if region:
            start,n=region;paint(labels,start,start+n,cls);functions+=1
    _,tables=pickle.load((SOURCE/'orig_vt.pkl').open('rb'))
    vt=0
    for (cls,_),value in tables.items():
        if not cls.startswith(('.?AV','.?AU')):continue
        region=mapped_file_range(pe,value[0]-pe.OPTIONAL_HEADER.ImageBase,4*len(value[1]))
        if region:
            start,n=region;paint(labels,start,start+n,14);vt+=1
    directory=pe.OPTIONAL_HEADER.DATA_DIRECTORY[1]
    region=mapped_file_range(pe,directory.VirtualAddress,directory.Size)
    if region:paint(labels,region[0],region[0]+region[1],15)
    for dll in getattr(pe,'DIRECTORY_ENTRY_IMPORT',[]):
        for rva in (dll.struct.OriginalFirstThunk,dll.struct.FirstThunk):
            if not rva:continue
            region=mapped_file_range(pe,rva,4*(len(dll.imports)+1))
            if region:paint(labels,region[0],region[0]+region[1],15)
    report=compare_bytes(raw,rebuilt,labels,names)
    # Categorize all rebuilt-only bytes by section; do not infer unmatched symbol boundaries.
    rebpe=pefile.PE(data=rebuilt,fast_load=True)
    extra_labels=bytearray(len(rebuilt))
    paint(extra_labels,0,min(rebpe.OPTIONAL_HEADER.SizeOfHeaders,len(rebuilt)),1)
    for section in rebpe.sections:
        paint(extra_labels,section.PointerToRawData,section.PointerToRawData+section.SizeOfRawData,sections.get(section.Name.rstrip(b'\0'),8))
    extra_counts=collections.Counter(names[x] for x in extra_labels[len(raw):])
    assert sum(extra_counts.values())==report['rebuilt_extra_bytes']
    report['rebuilt_extra_by_section']=dict(extra_counts)
    report['source_sha256']={k:inputs[k]['sha256'] for k in ('original','rebuilt')}
    report['cataloged_function_ranges_painted']=functions
    report['vtable_candidate_ranges_painted']=vt
    report['category_priority']='imports > candidate vtables > function ranges > PE section > header > unclassified; overlapping ranges assigned once'
    report['limits']='Literal same-file-offset comparisons only: shifted sections/code often appear different even when semantically equivalent. Original catalog ranges and vtables are inferred. Imports cover descriptor and thunk subsets. Additional rebuilt bytes are grouped by PE section, without inferred symbol boundaries.'
    (HERE/'byte-inventory.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
    print(json.dumps(report,indent=2))
if __name__=='__main__':main()
