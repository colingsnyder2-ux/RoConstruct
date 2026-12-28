"""triage.py ALL.TXT: compile the mined source of every differing function with the flags of its layout file (and with its own flags).
EXACT = our text or file context is wrong, copy the mined body; otherwise the mined count is printed next to ours."""
import sys,re; sys.path[:0]=[sys.path[0],'work/native-client/layout','.']; import fold,exact,mined,sd
from concurrent.futures import ThreadPoolExecutor
R=fold.L; C=fold.comp(); names={p.relative_to(R/'client').as_posix().replace('/','_'):p.relative_to(R).as_posix() for p in (R/'client').rglob('*.cpp')}
def job(l):
    p=l.rstrip('\n').split('\t'); a,x,nm,o=p[0].strip(),p[1],p[4],p[5]
    h=names.get(o[:-4]); r=mined.find(a)
    if not h: return None
    if not r or not r[3]: return a,x,'no mined text',nm[:60],h
    out=[]
    d='/I{headers}/../../../'; inc=d+r[2].rsplit('/',1)[0]+' '+' '.join(d+'tools/rbxgs/Client/App/'+s for s in ('','include','v8datamodel','util','script'))
    for tag,fl in (('home',C.flags(h)),('home+inc',C.flags(h)+' '+inc),('mined',(r[1] or '')+' /D_MBCS /DNDEBUG /I{headers} '+inc)):
        m,e=C(h,r[3],fl)
        if not m: out.append(tag+' ERR '+re.sub(r'.*?error ','',e.split('\n')[0])[:70] if e else 'ERR'); continue
        sd.statics(m); c=[]
        for n in m.defs:
            if not m.secs[m.defs[n][0]][0].startswith('.text'): continue
            try: c.append((len(exact.diff(m,n,int(a,16))),n[:70]))
            except Exception: pass
        c=min(c) if c else (999,''); out.append('%s %d %s'%(tag,c[0],c[1]))
        if c[0]==0: break
    return a,x,' | '.join(out),nm[:60],h,r[0]
with ThreadPoolExecutor(5) as ex:
    for r in ex.map(job,[l for l in open(sys.argv[1]) if 'KeyError' not in l]):
        if r: print(*r,sep='\t',flush=True)
