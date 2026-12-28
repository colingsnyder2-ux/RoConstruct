import pickle,sys,random,math,time
order,S=pickle.load(open(sys.argv[1],'rb')); n=len(order); random.seed(1)
N=[(tuple(g),tuple(b)) for g,b in S.values()]; use=[[] for _ in range(n)]
for k,(g,b) in enumerate(N):
    for i in g+b: use[i].append(k)
key=[float(i) for i in range(n)]      # sort key per object
bad=lambda k: min(key[i] for i in N[k][1])<min(key[i] for i in N[k][0])
st=[bad(k) for k in range(len(N))]; cur=sum(st); act=[i for i in range(n) if use[i]]; moved=set()
cost=lambda s,m: s+0.15*m
best=(cost(cur,0),cur,{}); t0=time.time(); T0=float(sys.argv[2])
while time.time()-t0<T0:
    T=1.2*(1-(time.time()-t0)/T0)+0.02
    if random.random()<.7:
        k=random.choice([k for k,x in enumerate(st) if x] or [0]); g,b=N[k]
        if random.random()<.6: i=random.choice(g); new=min(key[j] for j in b)-random.random()*.5
        else: i=min(b,key=key.__getitem__); new=min(key[j] for j in g)+random.random()*.5
    else: i=random.choice(act); new=float(i) if random.random()<.5 else random.uniform(-1,n)
    old=key[i]; key[i]=new; d={k:bad(k) for k in use[i]}; ns=cur+sum(d[k]-st[k] for k in d); nm=len(moved|{i}) if new!=i else len(moved-{i})
    de=cost(ns,nm)-cost(cur,len(moved))
    if de<=0 or random.random()<math.exp(-de/T):
        cur=ns
        for k in d: st[k]=d[k]
        moved=(moved|{i}) if new!=i else (moved-{i})
        if cost(cur,len(moved))<best[0]: best=(cost(cur,len(moved)),cur,{i:key[i] for i in moved})
    else: key[i]=old
_,s,mv=best; print('best wrong',s,'moves',len(mv)); K=[float(i) for i in range(n)]
for i,v in mv.items(): K[i]=v
L=sorted(range(n),key=K.__getitem__)
for i in mv: q=L.index(i); print(order[i][7:-8],i,'->',q,'before',order[L[q+1]][7:-8] if q+1<n else '-')
for nm,(g,b) in S.items():
    if min(K[i] for i in b)<min(K[i] for i in g): print(' left',nm[:60])
