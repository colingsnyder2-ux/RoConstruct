#!/bin/sh
# final link with the current stubs.obj (no replanning) + File->New probe; prints exception / stubs / Ogre state
cd /c/Users/colin/RoConstruct
[ -n "$SKIP_LINK" ] || python - <<'P'
import os,subprocess,sys,shutil,json
H='work/donorfree-route/'
objs=sorted(set(l.strip() for l in open(H+'extra/objs.txt') if l.strip()))+[os.path.abspath(H+'link/stubs.obj')]
env=dict(os.environ,EXTRA_OBJS=';'.join(objs),DROP_SOURCES=';'.join(sorted(set(l.strip() for l in open(H+'extra/sources.txt') if l.strip()))))
r=subprocess.run([sys.executable,H+'donorfree_link.py'],env=env,capture_output=True,text=True)
d=json.loads(r.stdout[r.stdout.index('{'):]) if '{' in r.stdout else {}
print('link exit',d.get('exit'),'unresolved',d.get('unresolved'))
shutil.copy(H+'link/donorfree.exe',H+'run/RobloxDonorFree.exe')
P
cd work/donorfree-route && FASTFWD=20 ROC_IE_ALLOW=1 ROC_PROBE_VISIBLE=1 SECOND_CHANCE_ONLY=1 PEEK=esp POSTCMD=0xE100 BPSTUBS=1 BPIMP=_invalid_parameter_noinfo,_invalid_parameter,_amsg_exit,abort,_purecall python ../native-client/shortcut/crashsite.py run/RobloxDonorFree.exe link/donorfree.map ${1:-45} > auto/probe_last.txt 2>&1
grep -m1 "^exception" auto/probe_last.txt | cut -c1-120 || true
grep -qE "^exception|^ENTRY hit|^process exited [1-9]" auto/probe_last.txt || echo "NO CRASH"; grep -m1 -E "^process exited|^ENTRY hit" auto/probe_last.txt
grep "^STUB" auto/probe_last.txt | grep -v "hasStringValue\|isReadOnly\|raisePropertyChanged\|convertToString\|InitializeAllIcons\|loadBrowserIcons" | head -4 | cut -c1-140
grep "^  stack" auto/probe_last.txt | grep -v "__TI\|__CT\|ehhandler\|unwind" | head -6 | cut -c1-140
L="$LOCALAPPDATA/Roblox/logs/$(ls -t $LOCALAPPDATA/Roblox/logs | grep gfx | head -1)"; echo "gfx: $(grep -c 'Failed to create' "$L") devfail | $(tail -1 "$L" | cut -c1-90)"
# acceptance (no debugger): File->New, screenshot, responsiveness, view not flat
if ! grep -qE "^exception|^ENTRY hit|^process exited [1-9]" auto/probe_last.txt; then
  python snap.py run/RobloxDonorFree.exe auto/accept.png 30 2>&1 | tail -3
fi
