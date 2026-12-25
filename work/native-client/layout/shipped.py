"""shipped.py HOME EDIT.py NAME ADDR: compile an edit and compare function NAME with the shipped code at ADDR (choices tried)"""
import sys,re,itertools,difflib; sys.path[:0]=[__import__('os').path.dirname(__import__('os').path.abspath(__file__))]; import fold,trysrc,capstone; from addrmap import load,R
h='client/%s.cpp'%sys.argv[1]; s=open(sys.argv[2]).read(); nm=sys.argv[3]; a=int(sys.argv[4],16); ex=sys.argv[5] if len(sys.argv)>5 else ''; o=load(R/'clients/2008-06/Roblox.exe'); C=fold.comp(); T=(fold.L/h).read_bytes().decode('latin-1').replace('\r\n','\n'); cs=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
mask=lambda i:(i.mnemonic,re.sub(r'0x[0-9a-f]{6,}|\[0\]|^0x[0-9a-f]+$|^0$','A',i.op_str) if i.mnemonic[0] in 'jc' and i.mnemonic!='cmp' else re.sub(r'0x[0-9a-f]{6,}|(?<=\[)0(?=\])','A',i.op_str))
best=None
for c in itertools.islice(itertools.product(*[x.split('|||') for x in re.findall(r'<<<(.*?)>>>',s,re.S)]),150):
    it=iter(c); g={'t':T}
    def rep(x,y): assert g['t'].count(x)==1,(g['t'].count(x),x[:60]); g['t']=g['t'].replace(x,y)
    def add(x): g['t']=g['t'].rstrip('\n')+'\n\n'+x+'\n'
    g.update(rep=rep,add=add); exec(re.sub(r'<<<.*?>>>',lambda m:next(it),s,flags=re.S),g); m,e=C(h,g['t'],C.flags(h)+' '+ex)
    if m is None: print('ERR',[re.sub(r'^.*?\((\d+)\) : ',r'\1: ',x)[:200] for x in e.splitlines() if 'error' in x][:4],c); continue
    f=next(y for y in m.defs if nm in y and not y.startswith(('$','_')));b=trysrc.body(m,f)[0]
    x=[mask(i) for i in cs.disasm(b,0)]; y=[mask(i) for i in cs.disasm(bytes(o[0][a-o[1]:a-o[1]+len(b)+200]),a)][:len(x)]
    d=[l for l in difflib.unified_diff([' '.join(k) for k in y],[' '.join(k) for k in x],'want','got',lineterm='',n=0) if l[:2]!='@@'][2:]
    if best is None or len(d)<best[0]: best=len(d),c,d,g['t']
    print(len(d),end=' ',flush=True)
    if not d: break
print('\nBEST',best[0],best[1]); print('\n'.join(best[2][:40])); open(sys.argv[2]+'.txt','w',encoding='latin-1').write(best[3])
