# gate_diff.sh A B : unique-unresolved and live-undef differences between two gated links (playsoloNN names)
cd /c/Users/colin/RoConstruct/out/one-build; f(){ grep -o 'unresolved external symbol [^ ]*' link/$1.link.log | sort -u | cut -d' ' -f4; }
l(){ python ../../work/native-client/link/live_undefs.py link/$1.link.log run/$1.map -v | tail -n +2 | cut -d' ' -f1 | sort; }
echo "== unresolved (< $1 only, > $2 only)"; diff <(f $1) <(f $2) | grep '^[<>]' | cut -c1-140
echo "== live"; diff <(l $1) <(l $2) | grep '^[<>]' | cut -c1-140
