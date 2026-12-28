"""misaddr.py [write]: names whose recorded address is wrong because our own link picked another copy of the function.
Evidence: a caller that matches the shipped client exactly, at the only place its bytes occur, shows the callee's true address
in its call instruction. A name is corrected when all such callers agree and one of our copies matches there exactly.
'write' stores the corrections in pairs_fixed.json."""
import sys,re,json,struct,collections; from pathlib import Path; sys.path.insert(0,'work/native-client/layout')
import fold,exact,trysrc
T=bytes(exact.EXE[0]); B=exact.EXE[1]; live=set(Path('work/native-client/link/srcgate-order.txt').read_text().split())
def body(c,n):
    b,rl=trysrc.body(c,n); k,v=c.defs[n]
    if len(c.bysec[k])>1: lo,hi=c.slice(k,v); b=b[lo:hi]; rl=[(r[0]-lo,r[1]) for r in rl if lo<=r[0]<hi]
    b=bytes(b).rstrip(b'\xcc'); return b,rl,{r[0]+i for r in rl for i in range(4)}
same=lambda b,s,a: all(i in s or T[a-B+i:a-B+i+1]==b[i:i+1] for i in range(len(b)))
votes=collections.defaultdict(collections.Counter); copies=collections.defaultdict(list); uniq={}; who={}; calls=[]; rel={}; full={}; shared=collections.defaultdict(set)
for o in fold.OBJ.glob('*.obj'):
    if o.name not in live: continue
    try: c=fold.Coff(o)
    except Exception: continue
    for n in c.defs:
        if n.startswith(('??_7','??_R','??_C','__real')): continue
        try: b,rl,s=body(c,n)
        except Exception: continue
        if not b: continue
        full[c.norm(n).replace('U','V')]=n; n=c.norm(n).replace('U','V')      # call names come normalised like this
        copies[n].append((o.name,b,s)); rel[o.name,n]=(b,s,rl); 
        if len(b)-len(s)<20 or not rl: continue
        k=(b,frozenset(s))
        if k not in uniq:      # search with the longest run of fixed bytes, then compare the whole body
            runs=[]; i=0
            while i<len(b):
                j=i
                while j<len(b) and j not in s: j+=1
                runs.append((j-i,i)); i=max(j,i)+1
            L,i=max(runs); hits=[]; p=T.find(b[i:i+L]) if L>=6 else -1
            while p>=0 and len(hits)<2:
                if p>=i and same(b,s,p-i+B): hits.append(p-i+B)
                p=T.find(b[i:i+L],p+1)
            uniq[k]=hits[0] if len(hits)==1 else None
        a=uniq[k]
        if a is None: continue
        shared[k].add(tuple(t for _,t in rl)); calls.append((k,n,a,b,rl,o.name))
todo=[(o,n,a) for k,n,a,b,rl,o in calls if len(shared[k])==1]      # code shared by several types proves nothing: the one place found may belong to another type
seen=set(todo)
while todo:      # an exact copy at a proven address proves the addresses of what it calls
    o,n,a=todo.pop(); b,s,rl=rel[o,n]
    for off,t in rl:
        if not off or b[off-1] not in(0xe8,0xe9): continue
        z=a+off+4+struct.unpack_from('<i',T,a-B+off)[0]; votes[t][z]+=1; who[t,z]=(n,a)
        q=(o,t,z)
        if q not in seen and (o,t) in rel and B<=z<B+len(T) and len(rel[o,t][0])-len(rel[o,t][1])>=9 and same(*rel[o,t][:2],z): seen.add(q); todo.append(q)
out={}; amb=0
for n,v in sorted(votes.items()):
    if n not in copies: continue
    a=exact.ADDR.get(full[n])
    if len(v)>1: amb+=1; print('AMB',n[:90],[('%08x'%z,k,'%s %08x'%who[n,z]) for z,k in v.most_common(3)])
    t,k=v.most_common(1)[0]
    if k<sum(v.values()) or (a and int(a,16)==t): continue
    ok=[o for o,b,s in copies[n] if same(b,s,t)]; old=[o for o,b,s in copies[n] if a and same(b,s,int(a,16))]
    if ok: out[full[n]]='%08x'%t
    print(a,'->','%08x'%t,k,'EXACT' if ok else 'differs',full[n][:80],'|',','.join(x[7:-8] for x in (ok or [q[0] for q in copies[n]])[:3]),'| old:',','.join(x[7:-8] for x in old[:2]),'| from %s %08x'%who[n,t])
print(len(votes),'callees read,',amb,'ambiguous,',len(out),'corrected')
if 'write' in sys.argv:
    p=Path('work/native-client/layout/pairs_fixed.json'); d=json.loads(p.read_text()); d.update(out); p.write_text('{\n'+',\n'.join(' %s: %s'%(json.dumps(k),json.dumps(v)) for k,v in sorted(d.items()))+'\n}\n',newline='\n')
