import sys,re; sys.path[:0]=['work/native-client/layout']; import fold,exact
from pathlib import Path
R=Path('.'); W=Path(sys.argv[1]); d=[l.split('\t') for l in open(W/'diff.txt').read().splitlines()]
objs={p.name:p for p in fold.OBJ.glob('*.obj')}; C={}; n=0
for a,p,l,nm,o,w in d:
    if ':' in o:
        lib,m=o.split(':'); c=sorted((R/"out/one-build/srcgate/libs/cache"/lib).glob("layer-*/"+m),key=lambda p:("native0" in p.parent.name)); f=c[0] if c else None
    else: f=objs.get(o)
    if not f: continue
    full=next((n_ for n_ in exact.ADDR if n_.startswith(nm) and exact.ADDR[n_]==a),None)
    if f not in C: C[f]=fold.Coff(f)
    try: x=len(exact.diff(C[f],full,int(a,16)))
    except Exception as e: x='err '+type(e).__name__
    if x: print(a,x,l,p.strip(),nm[:95],o.replace('client_',''),w,sep='\t')
