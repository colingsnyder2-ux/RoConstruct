# quick.sh NAME [PREFIX...] : measure-only link (~40 s, no probe/walk, never ships, never touches canonical): apply_props
# canonical+PREFIXes -> link -> one line: undefs, bdiff, imports missing/extra, .text size. Run several in parallel (distinct NAMEs)
# to compare variants; ship the winners together with one try.sh/autobisect gate.
cd /c/Users/colin/RoConstruct/work/native-client/link; N=$1; shift
python apply_props.py canonical.rsp ../../../out/one-build/link/$N.in.rsp "$@" >/dev/null || exit 1
cd /c/Users/colin/RoConstruct; L=out/one-build/link
python work/donorfree-route/auto_link_triage.py gate $N $L/$N.in.rsp --probe-secs 1 > $L/$N.triage.txt 2>&1
u=$(grep -c "LNK2001\|LNK2019" $L/$N.link.log 2>/dev/null)
b=$(python work/native-client/link/bodydiff_check.py out/one-build/run/$N.exe out/one-build/run/$N.map 2>&1 >/dev/null | grep -o '^[0-9]*')
i=$(python work/native-client/link/stage5.py $N 2>/dev/null | head -1 | grep -o 'missing [0-9]* extra [0-9]*')
t=$(python work/native-client/link/stage5.py $N 2>/dev/null | sed -n 5p | grep -o '\.text:[0-9a-f]*')
echo "QUICK $N unresolved=$u bdiff=$b $i $t"
