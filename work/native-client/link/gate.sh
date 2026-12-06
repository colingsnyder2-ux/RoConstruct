# gate.sh NAME RSP : link + undefs + walk + probe
cd /c/Users/colin/RoConstruct; L=out/one-build/link; N=$1
python work/donorfree-route/auto_link_triage.py gate $N $2 --probe-secs 1 2>&1 | grep -E '"undefs"|fix_gate'
python work/native-client/link/live_undefs.py $L/$N.link.log out/one-build/run/$N.map 2>&1 | tail -1
P=$(pwd -W)/out/one-build/extracted-zip-maps/map-2006e-bulding-room__map.rbxl
python work/donorfree-route/walk_test.py out/one-build/run/$N.exe $P 2>&1 | tail -1 | cut -c1-160
python work/donorfree-route/test_play_solo_character.py out/one-build/run/$N.exe $P 2>&1 | grep -o 'EXEC_PROBE steps.*' | cut -c1-160
