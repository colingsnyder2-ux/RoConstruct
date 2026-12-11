# bdcmp.sh GATE_A GATE_B : bodydiff row ids gone/new between two linked exes (out/one-build/run/*.exe), flappers removed (rounds/flappers.txt).
cd /c/Users/colin/RoConstruct/work/native-client/link; R=../../../out/one-build/run; mkdir -p rounds/quick
for g in $1 $2; do [ -s rounds/quick/$g.bd ] && [ rounds/quick/$g.bd -nt $R/$g.exe ] || python bodydiff_check.py $R/$g.exe $R/$g.map 2>/dev/null | cut -f3 | sort -u > rounds/quick/$g.bd; done
f() { grep -vxFf rounds/flappers.txt rounds/quick/$1.bd; }
echo "$1 $(f $1 | wc -l) -> $2 $(f $2 | wc -l) (flappers excluded)"; echo "gone: $(comm -23 <(f $1) <(f $2) | tr '\n' ' ')"; echo "new:  $(comm -13 <(f $1) <(f $2) | tr '\n' ' ')"
