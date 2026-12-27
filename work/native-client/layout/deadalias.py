"""add to GATE.json's alias subst every LinkerAliases line whose name no remaining unit mentions"""
import json,re,sys; sys.path[:0]=[__import__('os').path.dirname(__import__('os').path.abspath(__file__))]; import fold
G=sys.argv[1]; g=json.load(open(G)); la='client/app/util/LinkerAliases.cpp'
dead=[o['path'] for o in g if o['op']=='delete']+[f for o in g if o['op']=='fold' for f in o['from']]; ch={o['into'] for o in g if 'into' in o}
T=(fold.L/la).read_bytes().decode('latin-1').replace('\r\n','\n'); b0=b''.join((fold.OBJ/fold.on(f)).read_bytes() for f in [*dead,*ch] if (fold.OBJ/fold.on(f)).exists())
K={l:m[1].encode() for l in T.split('\n') if (m:=re.search(r'alternatename:([^=]+)=',l)) and m[1].encode()+b'\0' in b0}; live=set()
fs=['client/'+p.relative_to(fold.L/'client').as_posix() for p in (fold.L/'client').rglob('*.cpp')]
texts={o['into']:o['text'] for o in g if 'text' in o}; fl={o['into']:o['flags'] for o in g if o.get('flags')}
for f in fs:
    p=fold.OBJ/fold.on(f)
    if f in dead or f==la or f in ch: continue
    if not p.exists(): print('no obj',f); continue
    b=p.read_bytes(); live|={l for l,k in K.items() if k in b}
seen={fold.on(f) for f in fs}|{fold.on(f) for f in [*dead,*ch]}
for p in fold.OBJ.glob('libraries_*.obj'):   # library units
    if p.name not in seen: b=p.read_bytes(); live|={l for l,k in K.items() if k in b}
C=fold.comp()
from concurrent.futures import ThreadPoolExecutor
for f,(m,e) in zip(texts,ThreadPoolExecutor(6).map(lambda i:C(i[0],open(i[1],encoding='latin-1').read(),fl.get(i[0]) or C.flags(i[0])),texts.items())):
    assert m,(f,e[:300]); live|={l for l,k in K.items() if k in m.b}
# keep what another alias points at
rm=[l for l in K if l not in live and T.count('='+K[l].decode()+'"')==0]
s=next(o for o in g if o['op']=='subst' and o['pairs'][0][1]==''); s['pairs']=[[l+'\n',''] for l in rm]
json.dump(g,open(G,'w'),indent=1); print(len(K),'candidates',len(rm),'removable'); [print(l[38:170]) for l in rm]
