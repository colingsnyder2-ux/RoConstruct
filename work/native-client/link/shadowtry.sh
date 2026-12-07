# shadowtry.sh FILE... : per native file, own tag: insert its compiled obj (cand/sh/FILE.obj) before the winner, quick link,
# shadow rescan. One line per file: QUICK numbers + shadowed count + rows new. 3 in parallel. Base table = rounds/shadow-base.tsv.
cd /c/Users/colin/RoConstruct/work/native-client/link; C=../../../out/one-build/native-sources/cand
one() { t=st_$(echo $1 | tr -cd 'A-Za-z0-9' | tail -c 12); mkdir -p $C/$t; cp $C/sh/$1.obj $C/$t/; : > rounds-$t-objs.txt; : > rounds-$t-swaps.txt
  SHADOW_IN=rounds/shadow-base.tsv python shadowins.py $t $1 >/dev/null; q=$(timeout 900 bash quick.sh $t rounds-$t 2>&1 | grep -E "^QUICK|rows new|NEW unres" | tr '\n' ' ' | cut -c1-260)
  s=$(SHADOW_OUT=rounds/shadow-$t.tsv timeout 600 python shadow.py $t | tail -1); echo "$1 | $q | $s"; }
for f in "$@"; do one $f & while [ $(jobs -r | wc -l) -ge 3 ]; do sleep 5; done; done; wait
