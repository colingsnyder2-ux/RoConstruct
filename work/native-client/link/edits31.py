import sys; src,dst=sys.argv[1:3]; out=[]; n=0; zn=False
for l in open(src).read().splitlines():
    t=l.strip().strip('"')
    if t.replace(chr(92),'/').rsplit('/',1)[-1] in ('004e2c80.obj','004e3720.obj','00629ac0.obj') or '/include:?update@@YAXPAUInput@@@Z' in l: n+=1; continue
    if t.replace(chr(92),'/').rsplit('/',1)[-1]=='0065a5d0.obj':
        n+=1
        if zn: continue
        l='"C:/Users/colin/RoConstruct/out/one-build/native-sources/ZN_SpatialChangeMinMax.obj"'; zn=True
    if '_notifyInput=?update@@YAXPAUInput@@@Z' in l: l=l.replace('?update@@YAXPAUInput@@@Z','?onLocalPlayerNotIdle@Player@Network@RBX@@SAXPAVServiceProvider@3@@Z'); n+=1
    if l.startswith('"/alternatename:func_0065a5d0=') and 'A65A5@@' in l: l=l.replace('A65A5@@','A65A5N@@'); n+=1
    out.append(l)
out+= open('pending-aliases.txt').read().split('\n')
out.append('"/alternatename:?f@S@@QAEXHM@Z=?click@ClickDetector@RBX@@QAEXPAVPartInstance@2@M@Z"')
open(dst,'w').write('\n'.join(x for x in out if x.strip())+'\n'); print('edits',n)
