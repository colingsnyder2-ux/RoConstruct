# try.sh NAME [PREFIX...] [-- "commit msg"] : apply_props canonical+PREFIXes -> NAME.in.rsp, gate; with -- msg and GATE PASS: promote, commit canonical, push.
cd /c/Users/colin/RoConstruct/work/native-client/link; N=$1; shift; P=(); M=
while [ $# -gt 0 ]; do [ "$1" = -- ] && { M=$2; break; }; P+=("$1"); shift; done
H0=$(sha1sum canonical.rsp | cut -c1-40)
python apply_props.py canonical.rsp ../../../out/one-build/link/$N.in.rsp "${P[@]}" || exit 1
python proposal_check.py "${P[@]}"
pc=$(python precheck_pending.py "${P[@]}"); r=$?; echo "$pc" | tail -4; [ $r = 0 ] || [ -n "$FORCE" ] || { echo "NOT SHIPPED: precheck_pending (unresolved own symbols; FORCE=1 to link anyway)"; exit 1; }
python drop_check.py canonical.rsp ../../../out/one-build/link/$N.in.rsp > ../../../out/one-build/link/$N.dropcheck.txt; r=$?; tail -3 ../../../out/one-build/link/$N.dropcheck.txt; [ $r = 0 ] || [ -n "$FORCE" ] || { echo "NOT SHIPPED: drop_check (FORCE=1 to link anyway)"; exit 1; }
python objguard.py check || [ -n "$FORCE" ] || { echo "NOT SHIPPED: canonical objs changed in place (python objguard.py check --restore)"; exit 1; }
cd /c/Users/colin/RoConstruct; bash work/native-client/link/gate.sh $N out/one-build/link/$N.in.rsp
[ -n "$M" ] || exit 0
grep -q "^GATE $N PASS" out/one-build/link/$N.gate.txt || { echo "NOT SHIPPED: gate failed"; bash work/native-client/link/diag.sh $N; exit 1; }
g=$(grep "^GATE $N PASS" out/one-build/link/$N.gate.txt | tail -1); c=$(cat work/native-client/link/canonical.gate 2>/dev/null)
for k in stable livestable; do a=$(echo "$g" | grep -o " $k=[0-9]*" | cut -d= -f2); b=$(echo "$c" | grep -o " $k=[0-9]*" | cut -d= -f2); [ -n "$b" ] && [ "$a" -gt "$b" ] && { echo "NOT SHIPPED: $k $a > canonical $b"; bash work/native-client/link/diag.sh $N; exit 1; }; done
[ "$(sha1sum work/native-client/link/canonical.rsp | cut -c1-40)" = "$H0" ] || { echo "NOT SHIPPED: canonical.rsp changed since $N was built (stale base) - rerun try.sh"; exit 1; }
bash work/native-client/link/promote.sh $N && git add -f work/native-client/link/canonical.rsp work/native-client/link/canonical.gate >/dev/null 2>&1 && git commit -qm "$M ($(grep "^GATE $N" out/one-build/link/$N.gate.txt | cut -d' ' -f4-))

Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>" -- work/native-client/link/canonical.rsp work/native-client/link/canonical.gate && git push -q origin codex/native-partial-search-20261029 && echo "SHIPPED $N $(git log --oneline -1 | cut -c1-10)"
# post-ship sweep: unshipped exact proposals + stopgap re-sweep (stg_pipeline remembers done addrs; new exacts land in rounds-sweep-inserts.txt)
python work/native-client/link/objguard.py save; echo "pending:"; bash work/native-client/link/pending.sh | head -20; (cd work/native-client/link && nohup python stg_pipeline.py --out rounds-sweep > rounds/sweep.log 2>&1 &)
