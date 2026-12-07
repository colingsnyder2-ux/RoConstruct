"""textdiff.py [GATE] : .text size gap ours vs original: matched-pair size delta, duplicate pairings, int3 padding, unmatched bytes by obj (12-07 analysis, was scratch td.py)."""
import sys,re,json,bisect,collections
G=sys.argv[1] if len(sys.argv)>1 else open('C:/Users/colin/RoConstruct/work/native-client/link/canonical.gate').read().split()[1]
sys.argv=['x','C:/Users/colin/RoConstruct/out/one-build/run/%s.exe'%G,'C:/Users/colin/RoConstruct/out/one-build/run/%s.map'%G,'^$']
H='C:/Users/colin/RoConstruct/work/native-client/link/'
g={'__file__':H+'bodydiff_check.py'}
exec(open(H+'bodydiff_check.py').read().split('rows = []')[0],g)
st=g['st'];names=g['names'];objof=g['objof'];by=g['by'];codes=g['codes'];reg=g['reg']
tb=0x1000  # text rva start? use map addrs 0001:off -> va
# text bounds from map
txt=[];tot=0x413fb6
# our function sizes by next start among ALL symbols in text
allv=sorted(names)
def sz(i): 
    s=st[i]; n=st[i+1] if i+1<len(st) else s+1
    return n-s
# map 0001 offset -> va: names keys are va? names keyed int(m[2]) = Rva+Base
ph={}
for a,v in reg.items():
    if v.get('kind')=='code': ph[int(a,16)]=v
cs=sorted(ph)
osz={}
for i,a in enumerate(cs): osz[a]=(cs[i+1] if i+1<len(cs) else a+16)-a
def orig(s):
    for n in names[s]:
        if n in by: return by[n][0]
        m=re.match(r'(?:fn|func)_([0-9a-fA-F]{8})$',n)
        if m and int(m[1],16) in ph: return int(m[1],16)
    return None
M=[];U=[]
for i,s in enumerate(st):
    o=orig(s); z=sz(i)
    (M if o else U).append((s,z,o,names[s][0],objof.get(s,'')))
print('ours funcs',len(st),'bytes',sum(sz(i) for i in range(len(st))))
print('matched',len(M),sum(x[1] for x in M),'unmatched',len(U),sum(x[1] for x in U))
d=[(x[1]-osz[x[2]],x) for x in M]
print('matched ours',sum(x[1] for x in M),'orig',sum(osz[x[2]] for x in M),'delta',sum(a for a,_ in d))
cnt=collections.Counter(x[2] for x in M);print('orig addrs matched by >1 ours',sum(1 for v in cnt.values() if v>1), 'dup extra bytes',sum(x[1] for x in M if cnt[x[2]]>1)-sum(osz[a] for a,v in cnt.items() if v>1))
print('orig funcs',len(cs),sum(osz.values()),'orig unmatched',len(set(cs)-set(cnt)),sum(osz[a] for a in set(cs)-set(cnt)))
bo=collections.Counter()
for x in U: bo[x[4]]+=x[1]
for o,b in bo.most_common(25):print(hex(b),o)
print('--delta')
for a,x in sorted(d,key=lambda t:-abs(t[0]))[:25]:print(a,hex(x[2]),x[3][:60],x[4])
print('--top unmatched funcs')
for x in sorted(U,key=lambda t:-t[1])[:15]:print(hex(x[1]),x[3][:70],x[4])
json.dump({'U':U},open('C:/Users/colin/AppData/Local/Temp/claude/s/762572821501/scratchpad/u.json','w'))
print('=====DUP')
dd=collections.defaultdict(list)
for s,z,o,n,ob_ in M: dd[o].append((z,n[:50],ob_))
tops=sorted(((sum(z for z,_,_ in v)-osz[o],o,v) for o,v in dd.items() if len(v)>1),reverse=True)[:12]
for e,o,v in tops: print(e,hex(o),osz[o],[(z,n,b) for z,n,b in v][:3])
# identical-body groups (ICF candidates) ours vs orig, size>=16
import hashlib
ob,gb,obase,gbase=g['ob'],g['gb'],g['obase'],g['gbase']
def grp(im,base,starts,size):
    h=collections.defaultdict(list)
    for i,s in enumerate(starts):
        z=size(i)
        if z<8: continue
        b=bytes(im[s-base:s-base+z]).rstrip(b'\xcc')
        h[b].append(s)
    return h
# ours uses relocs so identical = bytes identical incl rel calls only if same target; fine as approx
ho=grp(ob,obase,st,lambda i:(st[i+1] if i+1<len(st) else st[i]+1)-st[i])
hg=grp(gb,gbase,cs,lambda i:osz[cs[i]])
def waste(h): return sum(len(b)*(len(v)-1) for b,v in h.items() if len(v)>1), sum(len(v)-1 for v in h.values() if len(v)>1)
print('ours identical-bytes waste',waste(ho),'orig',waste(hg))
# padding: trailing int3 bytes
def pad(im,base,starts,size):
    t=0
    for i,s in enumerate(starts):
        b=bytes(im[s-base:s-base+size(i)]); t+=len(b)-len(b.rstrip(b'\xcc'))
    return t
print('int3 pad ours',pad(ob,obase,st,lambda i:(st[i+1] if i+1<len(st) else st[i]+1)-st[i]),'orig',pad(gb,gbase,cs,lambda i:osz[cs[i]]))
