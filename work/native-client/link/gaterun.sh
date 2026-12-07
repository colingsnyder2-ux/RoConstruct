# gaterun.sh TAG "msg" : try.sh gate (NOT gate.sh: try.sh calls gate.sh - 12-07 recursion) (quiet) + verdict line + gatesrc commit on PASS. 12-07 audit: try.sh tail lost the verdict (3 calls -> 1).
cd /c/Users/colin/RoConstruct/work/native-client/link; T=$1; M=$2
# 12-07 audit: n17 sat blocked in precheck ~40 min (relative/missing TO paths) -> check every swap/insert target first
for f in rounds-$T-swaps.txt rounds-$T-inserts.txt; do [ -f $f ] || continue
  tr -d '\r' < $f | while IFS='=' read -r a b; do [ -z "$b" ] || [ -f "$b" ] || echo "GATE $T BLOCK missing obj: $b ($f)"; done
done | grep . && exit 1
h=$(git rev-parse HEAD); FORCE=1 bash try.sh $T rounds-$T -- "$M" > rounds/gate-$T.log 2>&1
if [ "$(git rev-parse HEAD)" = "$h" ]; then echo "GATE $T NO COMMIT (FAIL?) see rounds/gate-$T.log"; grep -E 'FAIL|BLOCK|probe|walk' rounds/gate-$T.log | tail -3; exit 1; fi
git log -1 --format=%s | grep -oE '\(undefs.*'
bash gatesrc.sh $T "$M" 2>&1 | tail -1
