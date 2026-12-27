"""hoist.py LAYER REGEX [--show]: template members matching REGEX (Class<...>::member) leave every .cpp; the distinct bodies are printed for the shared .inl"""
import re,sys,collections;sys.path[:0]=['work/native-client/layout'];import fold
from pathlib import Path
W=Path('C:/Users/colin/AppData/Local/Temp/claude/s/058513509903/scratchpad'); OUT=W/sys.argv[1]; RX=re.compile(sys.argv[2]); show='--show' in sys.argv
D=re.compile(r'(?:^[ \t]*//[^\n]*\n)*^[ \t]*template<([^<>]*)>\n?[ \t]*(?!class|struct)([^{};=]*?)\b((?:\w+::)*\w+<[^<>{};()]*>::(?:Creator::)?~?\w+)\s*\(',re.M)
def close(t,i,a,b):
    d=0
    for j in range(i,len(t)):
        d+={a:1,b:-1}.get(t[j],0)
        if d==0: return j+1
S=collections.defaultdict(list); n=0
for p in sorted((fold.L/'client').rglob('*.cpp')):
    if p.name.startswith('ABSORB_'): continue
    r=p.relative_to(fold.L/'client').as_posix(); s=p.read_bytes().decode('latin-1').replace('\r\n','\n'); t=s; k=0; cut=[]
    for m in D.finditer(s):
        if not m[1].strip() or not RX.search(m[3]): continue
        e=close(s,m.end()-1,'(',')'); q=re.match(r'[^;{]*',s[e:]); e2=e+q.end()
        if s[e2]!='{': continue
        e3=close(s,e2,'{','}'); d=s[s.index('template',m.start()):e3]; S[re.sub(r'\s+','',re.sub(r'\b(typename|class) ','',re.sub(r'//[^\n]*','',d)))].append((r,m[3],d)); cut.append((m.start(),e3))
    for a,b in reversed(cut): t=t[:a]+t[b:].lstrip('\n')
    if t!=s:
        t=re.sub(r'\n{3,}','\n\n',t); t=re.sub(r'\n*namespace \w+\n?\s*\{\s*\}\n','\n',t); f=r.replace('/','__'); n+=1
        if not show: (OUT/'base').mkdir(parents=True,exist_ok=True); (OUT/f).write_text(t,encoding='latin-1',newline='\n'); (OUT/'base'/f).write_text(s,encoding='latin-1',newline='\n')
for k,v in sorted(S.items(),key=lambda x:x[1][0][1]): print('=====',v[0][1],[x[0] for x in v]); print(v[0][2])
print(n,'files')
