# layoutbatch.sh TAG FILTER... : compile several layout units the canonical way in ONE parallel compile_layout call (--filter 'a|b|c',
# --workers 8), copy each new obj to cand/TAG, restore the canonical objs, write rounds-TAG-swaps.txt. 12-07 audit: was one serial
# layoutobj per unit (68 units ~1 h). Use after a layout pin patch (compile_layout rebuilds only filtered units).
cd /c/Users/colin/RoConstruct/work/native-client; T=$1; shift; O=layout/gates/compile-layout/obj
C=../../out/one-build/native-sources/cand/$T; mkdir -p $C; : > link/rounds-$T-swaps.txt; us=()
for F; do u=client_$(echo "$F" | sed 's#^client/##; s#\.cpp$##; s#/#_#g').cpp.obj; [ -f $O/$u ] || u=$(ls $O | grep -i "_$(basename $F .cpp).cpp.obj$" | head -1)
  [ -f "$O/$u" ] && { cp "$O/$u" "$C/canon_$u"; us+=("$u"); } || echo "no canonical obj for $F"; done
f=$(IFS='|'; echo "$*"); r=$(python layout/compile_layout.py --keep-snapshot --workers 8 --filter "$f" 2>&1 | tail -1); echo "$r"
for u in "${us[@]}"; do cp "$O/$u" "$C/$u"; cp "$C/canon_$u" "$O/$u"
  cmp -s "$C/$u" "$C/canon_$u" && { echo "UNCHANGED $u (compile failed or no-op: check compile_layout log)"; continue; }  # 12-07: n10 BJ failed silently
  python link/coffsyms.py "$C/canon_$u" "$C/$u" 2>/dev/null | head -2 | sed "s#^#  $u: #" | cut -c1-160
  r=$(grep -F "$u" link/canonical.rsp | tr -d '"\r' | head -1); lb=$(echo "$r" | sed -nE "s#.*cand[/\]([^/\]+)[/\].*#\1#p"); grep -qx "$lb" link/rounds/layoutbatch-tags.txt 2>/dev/null && m="compile-layout/obj/" || m=""; [ -z "$r" ] && continue; case "$m$r$ALLOW_STAGE" in *compile-layout*obj*|*cand?l6*|*stage*1) echo "$r=out/one-build/native-sources/cand/$T/$u" >> link/rounds-$T-swaps.txt;; "") ;; *) echo "HELD $u: canonical obj is not the snapshot compile ($r); port the edit to its real source" ;; esac; done  # 12-07 audit: ldd regressed on 35 such swaps
echo $T >> link/rounds/layoutbatch-tags.txt; echo "$(wc -l < link/rounds-$T-swaps.txt) swaps -> rounds-$T-swaps.txt"
