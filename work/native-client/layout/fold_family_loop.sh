W=C:/Users/colin/AppData/Local/Temp/claude/s/058513509903/scratchpad; cd /c/Users/colin/RoConstruct; g=$1
for i in 1 2 3 4 5; do
  python work/native-client/layout/fold_family.py $W/fam.json "$W/fold_f*/fail.json" "$W/fold_gatebad/fail.json" | cut -c1-60
  python work/native-client/layout/fold.py try $W/fam.json $W/fold_f$g | tail -1; n=$(python $W/famgate.py $W fold_f$g bf$g.json | tee /dev/stderr | awk '{print $2}')
  [ "${n:-0}" -eq 0 ] && break
  rmdir /tmp/roc_walk.lock 2>/dev/null; python work/native-client/layout/layout_auto.py $W/bf$g.json n$g "layout: join name families that have no file of their own" --rounds 6 > $W/n$g.log 2>&1; grep -a "SRCGATE\|done\|gave" $W/n$g.log | cut -c1-140
  python - "$W" $g <<'P'
import json,sys,os
W,g=sys.argv[1:]; p=W+'/fold_gatebad/fail.json'; d=json.load(open(p))
for o in json.load(open(W+'/bf%s.json'%g)):
    for f in o.get('from',[]) if o['op']=='fold' else []:
        if os.path.exists('rebuild/2008-06/layout/'+f): d[f]=[o['into'],'','gate reverted']
json.dump(d,open(p,'w'))
P
  g=$((g+10))
done; echo FAMLOOP END; git ls-tree -r --name-only layout/2008-06 rebuild/2008-06/layout/client | grep -c '\.cpp$'
