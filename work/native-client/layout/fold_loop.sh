W=C:/Users/colin/AppData/Local/Temp/claude/s/058513509903/scratchpad; cd /c/Users/colin/RoConstruct; g=$1
for i in 1 2 3 4; do
  t=a$g; python $W/affin.py $W | head -1; python work/native-client/layout/fold.py try $W/aff.json $W/fold_$t | tail -1
  n=$(python -c "import json;print(sum(len(o['from']) for o in json.load(open('$W/fold_$t/ops.json'))))")
  if [ "$n" -gt 0 ]; then rmdir /tmp/roc_walk.lock 2>/dev/null; python work/native-client/layout/layout_auto.py $W/fold_$t/ops.json n$g "layout: merge name-matched class parts, byte-compared" --rounds 6 > $W/n$g.log 2>&1; grep -a "SRCGATE\|done\|gave" $W/n$g.log | cut -c1-150; fi
  python - "$W" "$t" <<'P'
import json,sys,os
W,n=sys.argv[1:]; L='rebuild/2008-06/layout/'; p=W+'/fold_gatebad/fail.json'; d=json.load(open(p))
for o in json.load(open(W+'/fold_%s/ops.json'%n)):
    for f in o['from']:
        if os.path.exists(L+f): d[f]=[o['into'],'','gate reverted']
json.dump(d,open(p,'w'))
P
  g=$((g+10)); bash $W/round.sh L$g n$g "layout: merge class fragments, byte-compared" | grep -a "FOLD\|SRCGATE\|done" | cut -c1-150
  m=$(python -c "import json;print(sum(len(o['from']) for o in json.load(open('$W/fold_rL$g/ops.json'))))"); g=$((g+10)); echo "== pass $i: $n + $m"; [ $((n+m)) -lt 3 ] && break
done; echo LOOP END
