import json,re,sys,collections,glob
from pathlib import Path
sys.path[:0]=['C:/Users/colin/RoConstruct/work/native-client/layout']; import fold
W=sys.argv[1]; us=list(fold.units()); known={Path(o.replace('\\','/')).stem.casefold() for o,_,_ in json.loads(fold.PDBMODS.read_text())}|{Path(x.replace('\\','/')).stem.casefold() for x in json.loads((fold.HERE/'pdb2007-sources.json').read_text())}
nm=lambda u: re.sub(r'^C(?=[A-Z][a-z])','',Path(u).stem)
bad={}
for d in glob.glob(W+'/fold*/fail.json'):
    for f,(h,w,r) in json.load(open(d)).items(): bad[f,h]=r
by=collections.defaultdict(list)
for u in us:
    if '/g3d/' in u or 'raknet' in u: continue
    by[u.rsplit('/',1)[0]].append(u)
size=lambda u:(fold.L/u).stat().st_size
CL=set()
for u in us:
    for x in fold.ofuncs(u)[0]:
        m=re.match(r'\?(?:\?[01]|\w+@)(\w+)@',x)
        if m: CL.add(re.sub(r'^C(?=[A-Z][a-z])','',m[1]))
DENY={'CleanStage_edgeHandlers','HumanoidStates1Leaves','HumanoidStates2','HumanoidStates3','CRobloxReportSubViews','PlayersFinder_findPlayers','Name_compare_SoundService_updateAmbientReverb'}
rows=[]; STOP={'data','globals','std','boost','stdmap','stdlist','stdvector','factoryproduct','initstatics','classstatics','notifier','propdescriptor','refpropdescriptor','enumpropdescriptor','value','fn','instance','service','event'}
for d,fs in by.items():
    for u in fs:
        if Path(u).stem.casefold() in known or Path(u).stem in DENY: continue
        s=re.sub(r'^(ClassStatics|InitStatics_?|FactoryProductCreators?_?|FactoryProduct_?|EnumPropDescriptor|Notifier_raise_)','',nm(u)) or nm(u); best=None
        for h in fs:
            if h==u: continue
            t=nm(h); 
            if len(t)<4 or t.casefold() in STOP: continue
            q=s.casefold()==t.casefold() or (s.startswith(t) and (len(s)==len(t) or s[len(t)] in '_' or s[len(t)].isupper()))
            if not q or (u,h) in bad: continue
            if s.casefold()==t.casefold() and size(h)<size(u) and Path(h).stem.casefold() not in known: continue
            k=(len(t),size(h)); best=max(best or (k,h),(k,h))
        lc=max([c for c in CL if len(c)>3 and s.startswith(c) and (len(s)==len(c) or s[len(c)]=='_' or s[len(c)].isupper())],key=len,default='')
        if best and len(lc)>best[0][0]: best=None
        if best: rows.append({'from':u,'class':'','n':0,'homes':[[best[1],'name']]})
# chains: a home that is itself merged elsewhere is fine only as a later round
fr={r['from'] for r in rows}; rows=[r for r in rows if r['homes'][0][0] not in fr]
json.dump(rows,open(W+'/aff.json','w')); print(len(rows)); 
for r in rows: print(Path(r['from']).stem,'>',Path(r['homes'][0][0]).stem,end='; ')
