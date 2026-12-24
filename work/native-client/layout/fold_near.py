"""for near misses: compile the merge, and say for each differing function what its first difference is"""
import sys,json,re; sys.path[:0]=['C:/Users/colin/RoConstruct/work/native-client/layout']; import fold,trysrc,capstone
from concurrent.futures import ProcessPoolExecutor
W=sys.argv[1]; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
def f(it):
    k,h=it; C=fold.comp(); r=lambda u:(fold.L/u).read_bytes().decode('latin-1'); best=None
    for fl in fold.flagsets(C.flags(h),C.flags(k)):
        for o in (0,4):
            t,m,e=fold.repair(C,h,r(h),r(k),fl,o)
            if m is None: continue
            b=fold.differs(m,[fold.ofuncs(h)[0],fold.ofuncs(k)[0]])[0]
            if best is None or len(b)<len(best[0]): best=(b,m,fl,o)
    if best is None: return k,h,None
    b,m,fl,o=best; O=[fold.Coff(fold.OBJ/fold.on(u)) for u in (h,k)]; out=[]
    for n in b[:4]:
        if n.startswith('clash'): out.append('CLASH '+n[6:90]); continue
        c=next((c for c in O for q in c.defs if c.norm(q)==n),None); q=next(q for q in c.defs if c.norm(q)==n); y=next((q for q in m.defs if m.norm(q)==n),None); who='home' if c is O[0] else 'frag'; sel=c.secs[c.defs[q][0]][6]
        if y is None: out.append('%s sel%d %s NOT EMITTED'%(who,sel,n[:60])); continue
        A,B=trysrc.body(c,q),trysrc.body(m,y)
        a=[(i.mnemonic+' '+i.op_str) for i in md.disasm(A[0],0)]; d=[(i.mnemonic+' '+i.op_str) for i in md.disasm(B[0],0)]; i=next((i for i,(x,z) in enumerate(zip(a,d)) if x!=z),None)
        ca=[x[1][:40] for x in A[1]]; cb=[x[1][:40] for x in B[1]]
        out.append('%s sel%d %s %d>%d ins %s | was "%s" now "%s" | lost %s gained %s'%(who,sel,n[:50],len(A[0]),len(B[0]),i,a[i] if i is not None else '',d[i] if i is not None else '',[x for x in ca if x not in cb][:2],[x for x in cb if x not in ca][:2]))
    return k,h,(len(b),o,out)
if __name__=='__main__':
    F=json.load(open(W+'/fold_rL10250/fail.json')); J=[(k,v[0]) for k,v in F.items() if 'bytes:' in v[2] and int(re.search(r'bytes: (\d+)',v[2])[1])<=5]
    with ProcessPoolExecutor(18) as ex:
        R=list(ex.map(f,J))
    json.dump(R,open(W+'/near.json','w'))
    for k,h,x in sorted(R,key=lambda r:r[2][0] if r[2] else 99):
        print('##',k.split('/')[-1][:-4],'>',h.split('/')[-1][:-4],x and x[0]); [print('    ',l[:300]) for l in (x[2] if x else [])]
