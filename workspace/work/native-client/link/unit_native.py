"""Report STOPGAP unit-copy files: ADDR, registry name, placeholder?, stand-in struct size."""
import re,json,glob,sys
R=json.load(open('work/2008-06/identity-registry.json'))
rows=[]
for f in sorted(glob.glob('rebuild/2008-06/native-classes/*.cpp')):
    t=open(f,encoding='utf8',errors='replace').read()
    if 'local-class-name server-exact unit copy' not in t: continue
    m=re.search(r'for ([0-9a-f]{8})',t) or re.search(r'Unit_([0-9a-f]{8})',f)
    a=m.group(1) if m else '?'
    e=R.get(a,{})
    pads=[int(x) for x in re.findall(r'pad\w*\[(\d+)\]',t)]
    rows.append((f.split('/')[-1],a,e.get('name'),not e.get('placeholder',True),e.get('owner_class'),sum(pads),len(t)))
conv=[r for r in rows if r[3]]
for r in sorted(rows,key=lambda r:r[6]): print('\t'.join(map(str,r)))
print('total',len(rows),'real-name',len(conv),file=sys.stderr)
