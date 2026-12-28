"""autopair.py MISSING.TXT: finds shipped functions from missing.py that one of our unpaired functions already matches exactly.
Prints pairs.json lines; relocations are compared by position only, so check callers before trusting short functions."""
import sys,re; sys.path.insert(0,'work/native-client/layout')
import fold,exact,trysrc
miss={}
for l in open(sys.argv[1]):
    m=re.match(r'([0-9a-f]{6})\t(\d+)\t',l)
    if m and int(m[1],16)<0x7c0000: miss[int(m[1],16)]=int(m[2])
E,B=exact.EXE[0],exact.EXE[1]
found={}
for o in fold.OBJ.glob('client_*.obj'):
    c=fold.Coff(o)
    for n in c.defs:
        if exact.ADDR.get(n) or n.startswith(('__','??_7','??_S','??_R','??_C')): continue
        try:
            b,rl=trysrc.body(c,n); k,v=c.defs[n]
            if len(c.bysec[k])>1: lo,hi=c.slice(k,v); b=b[lo:hi]; rl=[(r[0]-lo,r[1]) for r in rl if lo<=r[0]<hi]
        except Exception: continue
        b=bytes(b).rstrip(b'\xcc')
        if len(b)<24 or len(b)-4*len(rl)<len(b)*.4: continue
        skip={r[0]+i for r in rl for i in range(4)}
        for a,size in miss.items():
            if abs(size-len(b))>16: continue
            if all(i in skip or E[a-B+i]==x for i,x in enumerate(b)): found.setdefault((a,size),{})[n]=o.name
for (a,size),ns in sorted(found.items()):
    for n,o in ns.items(): print(' "%s": "%08x",'%(n,a),'//',size,o)
