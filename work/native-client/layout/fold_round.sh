# round.sh N GATE "msg": plan, untried pairs + sibling groups, fold try, gate
W=C:/Users/colin/AppData/Local/Temp/claude/s/058513509903/scratchpad; cd /c/Users/colin/RoConstruct
python work/native-client/layout/fold.py plan $W/plan6.json; python $W/curate.py $W
python - "$W" "$1" <<'P'
import json,sys,glob,os
W,n=sys.argv[1:]; bad={}
for d in glob.glob(W+'/fold*/fail.json'):
    for f,(h,w,r) in json.load(open(d)).items(): bad[f,h]=r
pl=json.load(open(W+'/plan7.json')); tk={x['from'] for x in pl}; rows=[]
for x in pl:
    h=next((y for y in x['homes'] if y[0] not in tk),None)
    if h and (x['from'],h[0]) not in bad: rows.append(dict(x,homes=[h]))
used={r['from'] for r in rows}|{r['homes'][0][0] for r in rows}; import collections; g=collections.defaultdict(list); L='rebuild/2008-06/layout/'
for x in pl:
    h=next((y[0] for y in x['homes'] if y[0] not in tk),None)
    if h and x['from'] not in used: g[h].append(x['from'])
s=0
for h,fs in g.items():
    fs.sort(key=lambda f:-os.path.getsize(L+f)); done=set()
    for b in fs:
        if b in done: continue
        m=[f for f in fs if f!=b and f not in done and (f,b) not in bad and (b,f) not in bad]
        if m: rows+=[{'from':f,'class':'','n':0,'homes':[[b,'sibling of '+h.split('/')[-1]]]} for f in m]; done|=set(m)|{b}; s+=len(m)
json.dump(rows,open(W+'/r%s.json'%n,'w')); print(len(rows),'pairs,',s,'sibling')
P
python work/native-client/layout/fold.py try $W/r$1.json $W/fold_r$1 | tail -1
rmdir /tmp/roc_walk.lock 2>/dev/null
[ -s $W/fold_r$1/ops.json ] && python work/native-client/layout/layout_auto.py $W/fold_r$1/ops.json $2 "$3" --rounds 6 > $W/$2.log 2>&1; cut -c1-230 $W/$2.log
python - "$W" "$1" <<'P'
import json,sys,os
W,n=sys.argv[1:]; L='rebuild/2008-06/layout/'; p=W+'/fold_gatebad/fail.json'; os.makedirs(W+'/fold_gatebad',exist_ok=True); d=json.load(open(p)) if os.path.exists(p) else {}
for o in json.load(open(W+'/fold_r%s/ops.json'%n)):
    for f in o['from']:
        if os.path.exists(L+f): d[f]=[o['into'],'','gate reverted']; print('gate rejected',f.split('/')[-1],'->',o['into'].split('/')[-1])
json.dump(d,open(p,'w'))
P
