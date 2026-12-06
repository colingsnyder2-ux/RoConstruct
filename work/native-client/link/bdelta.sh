# bdelta.sh OLD NEW : bodydiff address delta between two gate builds (new = now differ, gone = fixed). One line each.
cd /c/Users/colin/RoConstruct; S=/c/Users/colin/AppData/Local/Temp/claude/s/762572821501/scratchpad
for n in $1 $2; do python work/native-client/link/bodydiff_check.py out/one-build/run/$n.exe out/one-build/run/$n.map 2>/dev/null | grep -v "\.dll" | cut -f3 | sort > $S/bd_$n.txt; done
echo "new: $(comm -13 $S/bd_$1.txt $S/bd_$2.txt | tr '\n' ' ')"; echo "gone: $(comm -23 $S/bd_$1.txt $S/bd_$2.txt | wc -l)"
