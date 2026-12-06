# missing_all.sh NAME : missing_check + vt_check on run/NAME, one summary line.
cd /c/Users/colin/RoConstruct/work/native-client/link; R=../../../out/one-build/run/$1
m=$(python missing_check.py $R.exe $R.map 2>&1 | grep -E "^missing" | awk '{s+=$2} END{print s}')
v=$(python vt_check.py $R.exe $R.map 2>&1 | grep "present via" | awk '{print $NF}')
echo "$1 missing=$m vt-paired=$v true-missing<=$((m-v))"
