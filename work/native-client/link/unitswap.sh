# unitswap.sh TAG SRC [CANON_OBJ] : compile one layout unit (stdinl no-PCH flags, as canonical) to cand/stdinl/TAG.obj,
# write rounds-TAG-swaps.txt (canonical obj -> new obj; canonical obj found by unit name in canonical.rsp unless given),
# then quick.sh TAG rounds-TAG. One command instead of cl_unit + propw + quick.
cd /c/Users/colin/RoConstruct/work/native-client/link; T=$1; S=$2; C=$3
D=/c/Users/colin/RoConstruct/out/one-build/native-sources/cand/stdinl
(cd $D && python cl_unit.py $T "$S" | tail -1) || exit 1
if [ -z "$C" ]; then u=$(echo "$S" | tr '\\' / | sed 's#.*layout/##; s#/#_#g'); C=$(grep -F "$u.obj" canonical.rsp | tr -d '"' | head -1); fi
[ -n "$C" ] || { echo "no canonical obj for $S: pass CANON_OBJ"; exit 1; }
python propw.py rounds-$T swaps "$C=C:\\Users\\colin\\RoConstruct\\out\\one-build\\native-sources\\cand\\stdinl\\$T.obj"
bash quick.sh $T rounds-$T
