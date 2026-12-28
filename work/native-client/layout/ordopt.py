import sys,re,collections,pickle,os; sys.path[:0]=['work/native-client/layout']; import fold,exact
G='out/one-build/srcgate/'+sys.argv[1]+'/'
order=[]
for x in re.findall(r'[^\s"]+\.obj',open(G+'srcgate.rsp',errors='ignore').read().replace('\\','/')):
    x=x.rsplit('/',1)[-1]
    if x not in order: order.append(x)
order=[o for o in order if (fold.OBJ/o).exists()]; print(len(order),'objs',len([o for o in order if o.startswith('client_')]))
H=collections.defaultdict(lambda: collections.defaultdict(list)); CO={}
for i,o in enumerate(order):
    c=fold.Coff(fold.OBJ/o); CO[o]=c
    for n,(h,sel,s) in c.funcs().items():
        if sel and s.startswith('.text') and n in exact.ADDR: H[n][h].append(i)
S={}      # name -> (good objs, bad objs)
for n,d in H.items():
    if len(d)<2: continue
    g=set(); b=set()
    for h,l in d.items():
        try: x=len(exact.diff(CO[order[l[0]]],n,int(exact.ADDR[n],16)))
        except Exception: x=1
        (b if x else g).update(l)
    if g and b: S[n]=(g,b)
print(len(S),'names with good and bad copies')
pickle.dump((order,S),open(sys.argv[2],'wb'))
bad=[n for n,(g,b) in S.items() if min(b)<min(g)]
print(len(bad),'wrong now'); 
