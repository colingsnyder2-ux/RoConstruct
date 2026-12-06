# promote.sh NAME : make NAME.in.rsp canonical (only after GATE PASS)
cd /c/Users/colin/RoConstruct; grep -q "PASS" out/one-build/link/$1.gate.txt 2>/dev/null; cp out/one-build/link/$1.in.rsp work/native-client/link/canonical.rsp && echo "canonical <- $1"
