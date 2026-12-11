# quick.sh NAME [PREFIX...] : measure-only link (~40 s, no probe/walk, never ships, never touches canonical): apply_props
# canonical+PREFIXes -> link -> one line: undefs, bdiff, imports missing/extra, .text size; then vs canonical: new unresolved
# symbols, bodydiff rows gone/new (known flappers in rounds/flappers.txt dropped). Run several in parallel (distinct NAMEs)
# to compare variants; ship the winners together with one try.sh/autobisect gate.
cd /c/Users/colin/RoConstruct/work/native-client/link; N=$1; shift
C=$(awk '{print $2; exit}' canonical.gate); RD=rounds/quick; mkdir -p $RD
python apply_props.py canonical.rsp ../../../out/one-build/link/$N.in.rsp "$@" | grep WARN; [ ${PIPESTATUS[0]} = 0 ] || exit 1  # show stale swaps (12-07: vt167b swap keyed on a renamed canonical obj silently did nothing)
cd /c/Users/colin/RoConstruct; L=out/one-build/link; R=out/one-build/run; K=work/native-client/link
python work/donorfree-route/auto_link_triage.py gate $N $L/$N.in.rsp --probe-secs 1 > $L/$N.triage.txt 2>&1
u=$(grep -c "LNK2001\|LNK2019" $L/$N.link.log 2>/dev/null)
bd() { [ -s $K/$RD/$1.bd ] && [ $K/$RD/$1.bd -nt $R/$1.exe ] || python $K/bodydiff_check.py $R/$1.exe $R/$1.map 2>/dev/null | cut -f3 | sort -u > $K/$RD/$1.bd; }
bd $C & bd $N; wait
s5=$(python $K/stage5.py $N 2>/dev/null)
i=$(echo "$s5" | head -1 | grep -o 'missing [0-9]* extra [0-9]*'); t=$(echo "$s5" | sed -n 5p | grep -o '\.text:[0-9a-f]*')
uc=$(grep -c "LNK2001\|LNK2019" $L/$C.link.log 2>/dev/null); echo "QUICK $N unresolved=$u(canon $uc) bdiff=$(wc -l < $K/$RD/$N.bd) $i $t (canon $C)"
fl() { grep -v -x -f $K/rounds/flappers.txt; }
echo "  rows gone: $(comm -23 $K/$RD/$C.bd $K/$RD/$N.bd | fl | tr '\n' ' ')"
echo "  rows new:  $(comm -13 $K/$RD/$C.bd $K/$RD/$N.bd | fl | tr '\n' ' ')"
nu=$(comm -13 <(grep -o 'symbol .*(\S*)' $L/$C.link.log | sort -u) <(grep -o 'symbol .*(\S*)' $L/$N.link.log | sort -u))
[ -z "$nu" ] || echo "  NEW unresolved: $(echo "$nu" | grep -o '([^ ]*)$' | head -5 | tr '\n' ' ')"
