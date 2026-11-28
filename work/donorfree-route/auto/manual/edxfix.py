"""Pre-compile fix: callee `extern "C" T __fastcall fn_X(A self, int unusedEdx);` called as fn_X(p, 0) makes MSVC emit `xor edx,edx`
that the original lacks (19/63 diff-failed drafts). Drops the dummy edx parameter of 2-param callees (declared, not defined) and the 0 at call sites.
python edxfix.py OUTDIR FILE...   (writes copies; prints which files changed)"""
import re,sys
from pathlib import Path
out=Path(sys.argv[1]); out.mkdir(exist_ok=True)
DECL=re.compile(r'(extern "C"[^;{()]*__fastcall\s+(fn_[0-9a-f]{8}))\(([^(),]+),\s*int\s+\w*\)\s*;')
def split_args(s,i):   # s[i] is just after '(' ; returns list of arg strings and index after ')'
    d=0;a=[];st=i
    for k in range(i,len(s)):
        c=s[k]
        if c in '([': d+=1
        elif c in ')]':
            if d==0: a.append(s[st:k]); return a,k+1
            d-=1
        elif c==',' and d==0: a.append(s[st:k]); st=k+1
    return None,i
for f in sys.argv[2:]:
    s=Path(f).read_text(encoding='utf8',errors='replace'); names=[]
    def d(m): names.append(m.group(2)); return '%s(%s);'%(m.group(1),m.group(3))
    s2=DECL.sub(d,s)
    for n in names:
        o=0;res=''
        for m in re.finditer(r'\b%s\s*\('%n,s2):
            pass
        pos=0;buf=[]
        for m in re.finditer(r'(?<![\w"])%s\s*\('%n,s2):
            if m.start()<pos: continue
            a,e=split_args(s2,m.end())
            if a and len(a)==2 and a[1].strip()=='0':
                buf.append(s2[pos:m.end()]+a[0]+')'); pos=e
        buf.append(s2[pos:]); s2=''.join(buf)
    if s2!=s: (out/Path(f).name).write_text(s2,encoding='utf8',newline='\n'); print('changed',Path(f).name,names)
