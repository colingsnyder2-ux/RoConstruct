# gs.sh NAME : one-line gate result (GATE line, canonical or not, first culprits). Saves re-reading gate logs.
cd /c/Users/colin/RoConstruct/work/native-client/link; L=../../../out/one-build/link
g=$(grep "^GATE $1" $L/$1.gate.txt 2>/dev/null | tail -1 | cut -d' ' -f1-4,9-10,15-)
c=$(grep -h "NEW LIVE\|early-stop" $L/$1.gate.txt 2>/dev/null | sed 's/.*\[//;s/\].*//' | sort -u | head -3 | tr '\n' ' ')
s=not-canonical; grep -q "^GATE $1 " canonical.gate && s=canonical
echo "${g:-no GATE line} | $s | $c"
