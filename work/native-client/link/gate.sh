# gate.sh NAME RSP : link + undefs + dups + EXEC_PROBE + walk (2 of up to 3). Prints one verdict line; full detail in out/one-build/link/NAME.gate.txt
cd /c/Users/colin/RoConstruct; L=out/one-build/link; N=$1; G=$L/$N.gate.txt
taskkill //F //IM $N.exe >/dev/null 2>&1
P=$(pwd -W)/out/one-build/extracted-zip-maps/map-2006e-bulding-room__map.rbxl
{ b=99999; for k in 1 2 3; do python work/donorfree-route/auto_link_triage.py gate $N $2 --probe-secs 1 > $L/$N.triage.txt 2>&1; c=$(python work/native-client/link/alias_resolve_check.py out/one-build/run/$N.map $L/$N.link.log $2 2>&1 | grep -o 'target-defined: [0-9]*' | grep -o '[0-9]*$'); n=$(grep -o "unresolved external symbol [^ ]*" $L/$N.link.log | sort -u | wc -l); echo "linktry $k flapping-aliases=$c usyms=$n"; if [ $n -lt $b ]; then b=$n; for x in run/$N.exe run/$N.map link/$N.link.log link/$N.triage.txt; do cp out/one-build/$x out/one-build/$x.best; done; fi; [ "$c" = 0 ] && break; done; for x in run/$N.exe run/$N.map link/$N.link.log link/$N.triage.txt; do mv -f out/one-build/$x.best out/one-build/$x; done; echo "kept best link usyms=$b"; grep -E '"undefs"|fix_gate' $L/$N.triage.txt
  python work/native-client/link/fix_gate.py out/one-build/run/$N.map 2>&1 | tail -1
  python work/native-client/link/live_undefs.py $L/$N.link.log out/one-build/run/$N.map -v 2>&1 | head -12
  echo "dups $(grep -c LNK4006 $L/$N.link.log)"
  until mkdir /tmp/roc_walk.lock 2>/dev/null; do sleep 5; done; trap "rmdir /tmp/roc_walk.lock 2>/dev/null" EXIT; python work/donorfree-route/test_play_solo_character.py out/one-build/run/$N.exe $P 2>&1 | grep -o 'EXEC_PROBE steps.*' | head -1
   w=0; i=0; for t in 1 2 3 4 5 6; do o=$(python work/donorfree-route/walk_test.py out/one-build/run/$N.exe $P 2>&1); if echo "$o" | grep -q RUN_STALL; then echo "walkstall $t (RunService never stepped: no measurement, relaunch)"; continue; fi; i=$((i+1)); echo "$o" | grep -q "WALK_TEST PASS" && w=$((w+1)) || echo "$o" | grep -E "WALK_TICK i=8|alive=|SCRIPT" | sed "s/^/walkfail /" | cut -c1-200; { [ $w -ge 2 ] || [ $i -ge 3 ]; } && break; done; echo "walk $w/$i"; rmdir /tmp/roc_walk.lock
} > $G
u=$(grep -o '"undefs": [0-9]*' $G | grep -o '[0-9]*'); lu=$(grep -o 'live undefs [0-9]*' $G | grep -o '[0-9]*$'); d=$(grep -o 'dups [0-9]*' $G | grep -o '[0-9]*')
p=$(grep -q 'Animate_moves=true;Health_regen=true;Sound_creates_sounds=true' $G && echo ok || echo FAIL); f=$(grep -o 'fix_gate [A-Z]*' $G)
w=$(grep -o 'walk [0-9]/[0-9]' $G); v=FAIL; [ "$p" = ok ] && [ "${w:5:1}" -ge 2 ] && echo "$f" | grep -q PASS && v=PASS
us=$(grep -o "unresolved external symbol [^ ]*" $L/$N.link.log | sort -u | wc -l); fa=$(python work/native-client/link/alias_resolve_check.py out/one-build/run/$N.map $L/$N.link.log $2 2>&1 | grep -o "target-defined: [0-9]*" | grep -o "[0-9]*$"); st=$((us-${fa:-0}))
fl=$(python work/native-client/link/alias_resolve_check.py out/one-build/run/$N.map $L/$N.link.log $2 2>&1 | grep "^   " | awk '{print $1}'); ls=$(python work/native-client/link/live_undefs.py $L/$N.link.log out/one-build/run/$N.map -v 2>/dev/null | tail -n +2 | awk '{print $1}' | grep -vxF -f <(echo "$fl") | wc -l)
echo "GATE $N $v undefs=$u usyms=$us stable=$st live=$lu livestable=$ls dups=$d probe=$p $w $f" | tee -a $G
