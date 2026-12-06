# pending.sh : proposal lines (rounds*-inserts/-objs) whose obj is not in canonical.rsp and not held/parked -> ship candidates. One line each.
cd /c/Users/colin/RoConstruct/work/native-client/link
for f in rounds*-inserts.txt rounds*-objs.txt; do [ -f "$f" ] || continue
  while IFS= read -r l; do [ -n "$l" ] || continue; o=${l##*=}; o=${o//\"/}; b=$(basename "$o"); a=${b#Fn_}; a=${a%.obj}
    grep -qF "$b" canonical.rsp && continue; grep -qsF "$b" *.hold.txt && continue
    head -3 ../../../rebuild/2008-06/native-classes/Fn_$a.cpp 2>/dev/null | grep -q PARKED && continue
    echo "$f $b"; done < "$f"; done | sort -u
