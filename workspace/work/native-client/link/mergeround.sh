# mergeround.sh OUT SRC... : merge rounds-SRC-{swaps,objs,aliases,remove,drops,droplines,inserts}.txt into rounds-OUT-*.txt (12-07 audit: was a hand loop per gate)
# 12-07: gate precheck needs absolute TO paths (out/... -> C:/Users/colin/RoConstruct/out/...); repeated lines dropped
cd /c/Users/colin/RoConstruct/work/native-client/link; o=$1; shift
for k in swaps objs aliases remove drops droplines inserts; do
  for s in "$@"; do cat rounds-$s-$k.txt 2>/dev/null; done | tr -d '\r' | sed 's#=out/#=C:/Users/colin/RoConstruct/out/#' | awk '!s[$0]++' > rounds-$o-$k.txt
  [ -s rounds-$o-$k.txt ] || rm rounds-$o-$k.txt
done
wc -l rounds-$o-*.txt | tail -1
