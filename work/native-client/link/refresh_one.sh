#!/bin/bash
# 12-07: a reused prove object has no compile.log (counts as OK)
# refresh_one.sh SRC: compile one native source (its native-flags) -> out/one-build/fresh/STEM.obj, log status
s=$1; st=$(basename $s .cpp)
timeout 400 python work/native-client/prove.py $s --rounds 1 --quiet --no-register > /dev/null 2>&1
o=$(ls -t work/native-client/prove-out/prove-$st/objects/*/candidate.obj 2>/dev/null | head -1)
# 12-07 (bd1): prove reuses its cached obj when only a header changed -> stale code linked. Older than SRC or any native header: rebuild.
if [ -n "$o" ] && { [ $s -nt $o ] || [ -n "$(find rebuild/2008-06/native-headers -name '*.h' -newer $o -print -quit)" ]; }; then
  rm -rf work/native-client/prove-out/prove-$st/objects; timeout 400 python work/native-client/prove.py $s --rounds 1 --quiet --no-register > /dev/null 2>&1
  o=$(ls -t work/native-client/prove-out/prove-$st/objects/*/candidate.obj 2>/dev/null | head -1); fi
# 12-07: never overwrite an obj canonical links in place (n10 picked up a lane edit via fresh/): write fresh/next instead
D=out/one-build/fresh; grep -qiE "fresh[\\/]$st\.obj" work/native-client/link/canonical.rsp && { D=out/one-build/fresh/next; mkdir -p $D; }
if [ -n "$o" ] && { [ ! -f $(dirname $o)/compile.log ] || [ "$(grep -c 'error C' $(dirname $o)/compile.log)" = "0" ]; }; then cp $o $D/$st.obj; echo "OK $st"; else echo "FAIL $st"; fi
