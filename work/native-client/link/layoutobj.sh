# layoutobj.sh TAG FILTER : compile ONE layout unit the canonical way (compile_layout --keep-snapshot --filter FILTER, i.e.
# pinned snapshot + overlay from native-classes) into cand/TAG/<obj>, then restore the canonical obj so nothing else
# changes. Writes rounds-TAG-swaps.txt (canonical obj -> candidate). Then: bash quick.sh TAG rounds-TAG.
# 12-07 lessons: cl_unit's include setup differs (bdiff +15); --live builds the excluded live tree (differs from the pin);
# edits in layout-overlay are wiped (robocopy /MIR): edit the native-classes source the unit is exported from.
cd /c/Users/colin/RoConstruct/work/native-client; T=$1; F=$2; O=layout/gates/compile-layout/obj
C=../../out/one-build/native-sources/cand/$T; mkdir -p $C
u=client_$(echo "$F" | sed 's#^client/##; s#\.cpp$##; s#/#_#g').cpp.obj; [ -f $O/$u ] || u=$(ls $O | grep -i "_$(basename $F .cpp).cpp.obj$" | head -1)
[ -f "$O/$u" ] || { echo "no canonical obj for $F"; exit 1; }
cp "$O/$u" $C/canon_$u; r=$(python layout/compile_layout.py --keep-snapshot --filter "$F" 2>&1 | tail -1); echo "$r"; case "$r" in "ok 0 /"*) echo "filter matched 0 units (drop app/ prefix?)"; exit 1;; esac
cp "$O/$u" $C/$u; cp $C/canon_$u "$O/$u"
r=$(grep -F "$u" link/canonical.rsp | tr -d '"\r' | head -1); echo "$r=out/one-build/native-sources/cand/$T/$u" > link/rounds-$T-swaps.txt
: > link/rounds-$T-objs.txt; echo "candidate cand/$T/$u; rounds-$T-swaps.txt written"
python link/coffsyms.py "$C/canon_$u" "$C/$u"   # 12-07: review every only-new symbol (stand-in pieces) before quick
