# bisect_link.sh NAME PREFIX... : apply props + link only (no probe/walk); prints usyms and new unresolved symbols vs canonical's link
cd /c/Users/colin/RoConstruct/work/native-client/link; N=$1; shift
python apply_props.py canonical.rsp ../../../out/one-build/link/$N.in.rsp "$@" >/dev/null || exit 1
cd /c/Users/colin/RoConstruct; python work/donorfree-route/auto_link_triage.py gate $N out/one-build/link/$N.in.rsp --probe-secs 1 > out/one-build/link/$N.triage.txt 2>&1
echo "$N [$*] usyms=$(python work/native-client/link/usyms.py out/one-build/link/$N.link.log)"
