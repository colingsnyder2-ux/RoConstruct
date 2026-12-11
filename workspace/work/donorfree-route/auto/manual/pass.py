"""One mechanical pass. python pass.py [--dry]   state: state.json {exact:[verified exact addrs], score:{addr:best}}
targets = needs_review.txt + tried-not-exact with an exact same-hash sibling; skips initializers/0x7c0000-0x800000.
variants: /EHs<->/EHsc flip, litfix, adapt from exact siblings (+flips). Installs a variant only if its exact_check score beats the current file's."""
import json,re,sys,collections
from lib import *
import adapt as AD
dry='--dry' in sys.argv
inv=load_inv(); hs=json.loads((A/'orig_hash.json').read_text())
grp=collections.defaultdict(list)
for a,h in hs.items(): grp[h].append(a)
st=json.loads((M/'state.json').read_text()) if (M/'state.json').exists() else {'exact':[],'score':{}}
def cur_file(a): return NC/('AutoRecover_%s.cpp'%a)
# 1. re-score every draft of candidate targets + known exact set (fresh truth)
nr=[l.split()[0] for l in open(A/'needs_review.txt') if l.strip() and not l.startswith('#')]
tg=set(nr)
metr=set()
for l in open(A/'metrics.jsonl',encoding='utf8',errors='replace'):
    try: r=json.loads(l)
    except: continue
    if r['kind']=='result' and r.get('exact'): metr.add(r['addr'])
metr|=set(st['exact'])
for a,x in inv.items():
    if not x['exact'] and any(g in metr for g in grp.get(hs.get(a),[]) if g!=a): tg.add(a)
tg={a for a in tg if a in inv and not excluded(a,inv) and cur_file(a).exists()}
known=sorted(a for a in (metr|tg) if cur_file(a).exists())
sc=score_files([cur_file(a) for a in known])
cur={a:sc.get('AutoRecover_%s.cpp'%a,(-1,False)) for a in known}
exact={a for a,v in cur.items() if v[1]}
tg={a for a in tg if a not in exact}
print('known',len(known),'exact now',len(exact),'targets',len(tg))
# 2. candidates
cd=M/'cand'; shutil.rmtree(cd,ignore_errors=True); cd.mkdir()
def flip(s):
    l,_,r=s.partition('\n')
    if '/EHsc' in l: l=l.replace('/EHsc','/EHs',1)
    elif re.search(r'/EHs\b',l): l=re.sub(r'/EHs\b','/EHsc',l,1)
    return l+'\n'+r
def litfix(s):
    decl=set()
    def rep(m):
        v=int(m.group(2),16)
        if not 0x401000<=v<0xa00000: return m.group(0)
        n='g_%08x'%v; decl.add(n); return (m.group(1) or '(unsigned)')+n
    ls=[l if l.lstrip().startswith('//') else re.sub(r'(reinterpret_cast<[^>]*>\()?\b0x([0-9a-fA-F]{6,8})\b',rep,l) for l in s.split('\n')]
    a,_,_b=s.partition('\n'); body='\n'.join(ls).partition('\n')[2]
    return (a+'\n'+''.join('extern "C" char %s[];\n'%n for n in sorted(decl))+body) if decl else None
cands=collections.defaultdict(dict)
def add(a,name,src):
    if src is None: return
    f=cd/('AutoRecover_%s__%s.cpp'%(a,name)); f.write_text(src,encoding='utf8',newline='\n'); cands[a][name]=f
for a in tg:
    s=cur_file(a).read_text(encoding='utf8',errors='replace')
    add(a,'flip',flip(s))
    L=litfix(s)
    if L: add(a,'lit',L); add(a,'litflip',flip(L))
    n=0
    for e in grp.get(hs.get(a),[]):
        if e==a or e not in exact or n>=2: continue
        new,why=AD.adapt(a,e)
        if new: n+=1; add(a,'ad%s'%e,new); add(a,'ad%sflip'%e,flip(new))
print('candidates',sum(len(v) for v in cands.values()),'for',len(cands),'targets')
allc=[f for d in cands.values() for f in d.values()]
cs=score_files(allc)
# 3. install improvements
gain=[]
log=[]
for a,d in cands.items():
    best=max(d.items(),key=lambda kv:cs.get(kv[1].name,(-1,False))[0])
    bs=cs.get(best[1].name,(-1,False)); c0=cur[a]
    if bs[0]>c0[0]+0.5 or (bs[1] and not c0[1]):
        c0=score_files([cur_file(a)]).get('AutoRecover_%s.cpp'%a,(-1,False))   # batch scores flake while other workers edit native-classes
        if c0[1] or bs[0]<=c0[0]+0.5 and not (bs[1] and not c0[1]): continue
        log.append((a,c0[0],best[0],bs[0]))
        if dry: continue
        if not old(cur_file(a)): log.append((a,'fresh file, skipped')); continue
        backup(a); src=best[1].read_text(encoding='utf8'); cur_file(a).write_text(src,encoding='utf8',newline='\n')
        chk=score_files([cur_file(a)]).get('AutoRecover_%s.cpp'%a,(-1,False))
        if chk[0]<c0[0]: 
            shutil.copy2(M/'backup'/('AutoRecover_%s.p%d.cpp'%(a,max(int(x.name.split('.p')[1][:-4]) for x in (M/'backup').glob('AutoRecover_%s.p*.cpp'%a)))),cur_file(a)); log.append((a,'reverted',chk)); continue
        if chk[1]: gain.append(a)
        st['score'][a]=chk[0]
st['exact']=sorted(set(st['exact'])|exact|set(gain))
(M/'state.json').write_text(json.dumps(st))
print('improved/installed:'); [print(' ',l) for l in log]
print('NEW EXACT',len(gain),gain)
