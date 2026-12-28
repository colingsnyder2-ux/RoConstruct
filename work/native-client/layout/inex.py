import re,sys; sys.path[:0]=['work/native-client/layout']; import exact
from pathlib import Path
assert not sys.argv[1].endswith((".exe", ".map")), "argument is the OUTPUT text file"
O=Path('out/one-build/srcgate/compile-layout/obj'); L=Path('rebuild/2008-06/layout/client')
M={}
for l in open(max(__import__('glob').glob('out/one-build/srcgate/*/srcgate.map'), key=__import__('os').path.getmtime)):
    p=l.split()
    if l.startswith(' 0') and len(p)>3 and p[-1].startswith('client_'): M[p[1]]=(int(p[2],16),p[-1])
own=[n for n,(a,u) in M.items() if n[0]=='?' and '?$' not in n and not n.startswith('??_')]
bad=own
print(len(own),'own linked functions;',len(bad),'not paired with the shipped client')
import collections; c=collections.Counter(M[n][1] for n in bad); print(c.most_common(40))
import fold; from concurrent.futures import ThreadPoolExecutor
C=fold.comp(); U={'client_'+q.relative_to(L).as_posix().replace('/','_')+'.obj':q.relative_to(L).as_posix() for q in L.rglob('*.cpp')}
g=collections.defaultdict(list)
for n in bad: g[M[n][1]].append(n)
def job(u):
    if u not in U or 'g3d/' in U[u] or 'raknet' in U[u]: return []
    try:
        m,_=C('client/'+U[u],(L/U[u]).read_text(errors='surrogateescape').replace('\r\n','\n'),C.flags('client/'+U[u]))
        if m is None: return [(U[u],'COMPILE',0,'')]
        return [(U[u],n,len(exact.diff(m,n,int(exact.ADDR[n],16))) if n in exact.ADDR else -1,exact.ADDR.get(n,'')) for n in g[u] if n in m.funcs()]
    except Exception as e: return [(U[u],repr(e)[:80],-2,'')]
R=[r for x in ThreadPoolExecutor(3).map(job,list(g)) for r in x]
with open(sys.argv[1],'w') as f:
    for r in sorted(R,key=lambda r:(r[0],-r[2])): print(*r,sep='\t',file=f)
print('no known address',sum(r[2]==-1 for r in R),'exact',sum(r[2]==0 for r in R),'inexact',sum(r[2]>0 for r in R),'errors',sum(r[2]==-2 or r[1]=='COMPILE' for r in R))
print(collections.Counter(r[0] for r in R if r[2]>0).most_common(60))
