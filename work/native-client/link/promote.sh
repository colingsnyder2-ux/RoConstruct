# promote.sh NAME : make NAME.in.rsp canonical (only after GATE PASS)
cd /c/Users/colin/RoConstruct; grep -q "^GATE $1 PASS" out/one-build/link/$1.gate.txt || { echo "REFUSE $1: no GATE PASS"; exit 1; }; cp out/one-build/link/$1.in.rsp work/native-client/link/canonical.rsp && echo "canonical <- $1"
