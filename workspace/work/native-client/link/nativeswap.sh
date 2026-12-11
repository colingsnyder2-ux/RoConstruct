# nativeswap.sh TAG SRC.cpp : recompile one native source (refresh_one) and write rounds-TAG-swaps.txt replacing the canonical obj
# with the same stem. 12-07 audit: was mkdir+cp+echo by hand per header fix. Then: bash qd.sh TAG
cd /c/Users/colin/RoConstruct; T=$1; S=$2; st=$(basename $S .cpp)
bash work/native-client/link/refresh_one.sh $S | grep -q "^OK" || { echo "FAIL compile $st"; exit 1; }
c=$(grep -i "[/\]$st.obj\"" work/native-client/link/canonical.rsp | tr -d '"\r' | head -1); [ -n "$c" ] || { echo "no canonical obj for $st"; exit 1; }
mkdir -p out/one-build/native-sources/cand/$T && f=out/one-build/fresh/$st.obj; [ out/one-build/fresh/next/$st.obj -nt $f ] && f=out/one-build/fresh/next/$st.obj; cp $f out/one-build/native-sources/cand/$T/
echo "$c=C:/Users/colin/RoConstruct/out/one-build/native-sources/cand/$T/$st.obj" >> work/native-client/link/rounds-$T-swaps.txt; touch work/native-client/link/rounds-$T-objs.txt; echo "swap $st -> cand/$T"
