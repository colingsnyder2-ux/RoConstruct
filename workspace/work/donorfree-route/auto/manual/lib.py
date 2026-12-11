import json,re,subprocess,sys,time,os,shutil
from pathlib import Path
M=Path(__file__).resolve().parent; A=M.parent; W=A.parent; R=W.parent.parent
NC=R/'rebuild/2008-06/native-classes'
sys.path.insert(0,str(M))
def load_inv():
    return {x['addr']:x for x in json.loads((M/'inventory.json').read_text())}
def excluded(a,inv):
    x=inv.get(a); n=int(a,16)
    return (x is None) or x['init'] or 0x7c0000<=n<0x800000
def parse(lines):
    """exact_check output -> {addr: (score, exact)}  (score 100 when every function exact; -1 compile fail)"""
    out={}
    for l in lines:
        m=re.match(r'AutoRecover_(\w{8})(?:__\w+)?\.cpp\s+exact (\d+)/(\d+) (.*)',l)
        if m:
            a=m.group(1)
            if m.group(2)==m.group(3) and m.group(3)!='0': out[(a,l.split()[0])]=(100.0,True)
            else:
                v=re.findall(r"'%s', '[^']*', ([0-9.]+)\)"%a,m.group(4))
                # target exact but helper not -> treat as 99 (partial)
                out[(a,l.split()[0])]=(float(v[0]) if v else 99.0,False)
        elif l.startswith('COMPILE FAIL'):
            m=re.search(r'AutoRecover_(\w{8})(?:__\w+)?\.cpp',l)
            if m: out[(m.group(1),m.group(0))]=(-1.0,False,'inputs changed' in l)
    return out
def score_files(paths):
    """paths: list of Path. returns {filename: (score,exact)} retrying 'inputs changed' once."""
    res={}
    todo=[str(p).replace(chr(92),'/') for p in paths]
    for att in range(3):
        nxt=[]
        for i in range(0,len(todo),60):
            p=subprocess.run([sys.executable,str(W/'exact_check.py')]+todo[i:i+60],cwd=R,capture_output=True,text=True)
            got=parse((p.stdout+p.stderr).splitlines())
            for (a,fn),v in got.items():
                if len(v)==3 and v[2]: nxt.append(next(t for t in todo[i:i+60] if t.endswith('/'+fn)))
                else: res[fn]=v[:2]
        todo=nxt
        if not todo: break
    return res
HDR=None
def hdr_classes():
    global HDR
    if HDR is None:
        HDR=set()
        for f in (R/'rebuild/2008-06/native-headers').rglob('*.h'):
            try: HDR|=set(re.findall(r'^\s*(?:class|struct)\s+(?:__declspec\([^)]*\)\s*)?([A-Za-z_]\w*)\s*(?::[^;{]*)?\{',f.read_text(errors='replace'),re.M))
            except OSError: pass
    return HDR
def own_class(src):
    return bool(re.search(r'^\s*(?:struct|class)\s+\w+\s*(?::[^;{]*)?\{',src,re.M))
def fake_names(src):
    return [n for n in re.findall(r'^\s*(?:struct|class)\s+(\w+)\s*(?::[^;{]*)?\{',src,re.M) if n in hdr_classes()]
def old(f,mins=5): return time.time()-os.path.getmtime(f)>mins*60
def backup(a):
    f=NC/('AutoRecover_%s.cpp'%a); d=M/'backup'
    n=0
    while True:
        t=d/('AutoRecover_%s.p%d.cpp'%(a,n))
        if not t.exists(): shutil.copy2(f,t); return t
        n+=1
