"""Inventory of LLM-only targets. python manual/inventory.py -> manual/inventory.json + summary"""
import json,re,collections,bisect
from pathlib import Path
R=Path(__file__).resolve().parents[4]; W=R/'work/donorfree-route'; A=W/'auto'
d=json.loads((W/'renamed/rename.json').read_text())
ff=json.loads((R/'work/native-client/layout/function-files.json').read_text())
hs=json.loads((A/'orig_hash.json').read_text())
addrs=sorted(d)
tg=[a for a,v in d.items() if v['status'] in('nomatch','compile','error')]
res=collections.defaultdict(list)
for l in open(A/'metrics.jsonl',encoding='utf8',errors='replace'):
    try: r=json.loads(l)
    except: continue
    if r['kind']=='result': res[r['addr']].append(r)
exact_all={a for a,rs in res.items() if any(r['exact'] for r in rs)}
grp=collections.defaultdict(list)
for a,h in hs.items(): grp[h].append(a)
def kind(p):
    m=re.search(r'## Your previous draft compiled but is only ([\d.]+)%',p)
    if m: return 'diff',float(m.group(1))
    if '## Your previous attempt failed to compile' in p:
        e=p[p.find('Compiler errors:'):p.find('## Previous source')]
        if 'hardcoded exe addresses' in e: return 'addr_literal',None
        m=re.search(r'error (C\d+)',e)
        if m: return m.group(1),None
        return 'compile_other',None
    if 'had no cpp code block' in p: return 'nocode',None
    return 'none',None
defined=set(json.loads((A/'defined_cache.json').read_text())['symbols'])
NC=R/'rebuild/2008-06/native-classes'
nat={a for a in tg if (ff.get(a) or {}).get('name') in defined}
out=[]
for a in tg:
    name=(ff.get(a) or {}).get('name') or ''
    i=bisect.bisect_right(addrs,a); size=int(addrs[i],16)-int(a,16) if i<len(addrs) else 0
    pf=A/('packet_%s.md'%a); p=pf.read_text(encoding='utf8',errors='replace') if pf.exists() else ''
    k,sc=kind(p)
    g=grp.get(hs.get(a),[a])
    out.append(dict(addr=a,name=name,init=name.startswith(('??__E','??__F')),size=size,tried=a in res,draft=(NC/('AutoRecover_%s.cpp'%a)).exists(),native=a in nat,exact=a in exact_all,
      tries=sum(r['tries'] for r in res.get(a,[])),fail=k,score=sc,group=hs.get(a),gsize=len(g),
      gexact=[x for x in g if x!=a and x in exact_all]))
(A/'manual/inventory.json').write_text(json.dumps(out,indent=1))
if __name__=='__main__':
    ni=[o for o in out if not o['init']]
    print('init',sum(o['init'] for o in out),'defined by other native objs',sum(o['native'] for o in ni))
    ni=[o for o in ni if not o['native'] or o['exact']]
    print('already native (skipped by autorecover):',sum(o['native'] and not o['init'] for o in out))
    print('targets',len(out))
    for lab,s in(('never',[o for o in ni if not o['tried']]),('tried-notexact',[o for o in ni if o['tried'] and not o['exact']]),('exact',[o for o in ni if o['exact']])):
        print(lab,len(s),'size<=32:',sum(o['size']<=32 for o in s),'<=128:',sum(o['size']<=128 for o in s))
    ne=[o for o in ni if not o['exact']]
    print(collections.Counter(o['fail'] for o in ne).most_common())
    print('with exact group member:',sum(bool(o['gexact']) for o in ne), 'in same-hash group size>1:',sum(o['gsize']>1 for o in ne))
