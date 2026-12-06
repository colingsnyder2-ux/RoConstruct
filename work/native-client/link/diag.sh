# diag.sh NAME : why NAME did not ship - live diff vs canonical gate + referencer of each new live symbol.
cd /c/Users/colin/RoConstruct; L=out/one-build/link; C=$(grep -o "^GATE [^ ]*" work/native-client/link/canonical.gate | cut -d' ' -f2)
bash work/native-client/link/gate_diff.sh $C $1 2>&1 | sed -n '/== live/,$p' | grep '^>' | cut -c3- | while read s; do echo "NEW LIVE $s <- $(grep -F "$s" $L/$1.link.log | grep -o 'referenced in function [^ ]*' | head -1 | cut -c24-) [$(grep -F "$s" $L/$1.link.log | head -1 | cut -d' ' -f1)]"; done
