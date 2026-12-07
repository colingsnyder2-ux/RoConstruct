# qd.sh TAG : quick link + data scan of the candidate, prints QUICK line, rows new, and non-exact data rows canonical -> TAG.
# 12-07 audit: datascan writes rounds/datascan-TAG.tsv (not datascan.tsv); reading the wrong file cost 4 calls.
cd /c/Users/colin/RoConstruct/work/native-client/link; T=$1
g=$(cut -d' ' -f2 canonical.gate)   # 12-07: baseline fixed at start (a gate finishing mid-run changed it)
bash quick.sh $T rounds-$T 2>&1 | tail -3
DS_GATE=$T python datascan.py > /dev/null 2>&1
n() { cut -f5 "$1" | grep -cv "^exact\|unmapped"; }
[ -f rounds/datascan-$g.tsv ] || DS_GATE=$g python datascan.py > /dev/null 2>&1
echo "DATA nonexact $g $(n rounds/datascan-$g.tsv) -> $T $(n rounds/datascan-$T.tsv)"
[ -n "$SMOKE" ] && cd /c/Users/colin/RoConstruct && python work/native-client/link/smoke.py $T   # 12-07: SMOKE=1 bash qd.sh TAG adds a crossroads play-solo crash check
