# gatesrc.sh TAG "msg" : after a PASS gate, commit the native-classes sources behind the candidate objs of rounds-TAG-{swaps,inserts,objs}.txt
# (obj stem -> rebuild/2008-06/native-classes/<stem>.cpp + .rows, tracked or untracked). 12-07: was done by hand after every gate.
cd /c/Users/colin/RoConstruct
f=$(cat work/native-client/link/rounds-$1-{swaps,inserts,objs}.txt 2>/dev/null | sed 's/.*=//' | tr -d '\r' | xargs -n1 basename 2>/dev/null | sed 's/\.obj$//' | sort -u |
  while read s; do for e in cpp rows; do p=rebuild/2008-06/native-classes/$s.$e; [ -f $p ] && [ -n "$(git status --short -- $p)" ] && echo $p; done; done)
[ -z "$f" ] && { echo "gatesrc: nothing to commit for $1"; exit 0; }
echo "$f"; git add -f $f && git commit -q -m "Sources for $2

Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>" -- $f 2>&1 | grep -v warning; git push -q origin codex/native-partial-search-20261029 2>&1 | tail -1; git log -1 --format=%h
