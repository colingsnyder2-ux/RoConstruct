# layoutbatch.sh TAG FILTER... : layoutobj.sh for several layout units (serial: they share the canonical obj dir), collecting all
# swaps into rounds-TAG-swaps.txt. Use after a layout HEADER patch (compile_layout only rebuilds units whose own text changed). 12-07.
cd /c/Users/colin/RoConstruct/work/native-client/link; T=$1; shift; acc=$(mktemp)
for F; do echo "== $F: $(bash layoutobj.sh $T "$F" 2>&1 | tail -1)"; cat rounds-$T-swaps.txt >> $acc; done
sort -u $acc > rounds-$T-swaps.txt; rm -f $acc; echo "$(wc -l < rounds-$T-swaps.txt) swaps -> rounds-$T-swaps.txt"
