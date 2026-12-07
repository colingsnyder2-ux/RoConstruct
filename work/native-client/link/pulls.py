"""pulls.py GATE [LIBSUBSTR] : relink GATE's native-link.rsp with /VERBOSE into out/one-build/pulls/ (never touches the gate exe)
and write rounds/pulls-GATE.tsv: lib(member) <TAB> symbol that pulled it <TAB> referencing obj. Default LIBSUBSTR 'unplaced'.
Use: why a donor lib member is linked (drop its stage obj and the member comes back to satisfy these symbols). 12-07."""
import os, re, subprocess, sys
from pathlib import Path
H = Path(__file__).resolve().parent; R = H.parents[2]
sys.path.insert(0, str(R / 'work/donorfree-route')); import auto_link_triage as T
gate, sub = sys.argv[1], (sys.argv[2] if len(sys.argv) > 2 else 'unplaced').lower()
od = R / 'out/one-build/pulls'; od.mkdir(parents=True, exist_ok=True)
rsp = []
for l in (R / 'out/one-build/link' / (gate + '.native-link.rsp')).read_text(errors='replace').splitlines():
    u = l.strip().strip('"').upper()
    rsp.append('"/OUT:%s"' % (od / (gate + '.exe')) if u.startswith('/OUT:') else '"/MAP:%s"' % (od / (gate + '.map')) if u.startswith('/MAP:') else l)
rsp.append('/VERBOSE')
(od / (gate + '.rsp')).write_text('\n'.join(rsp) + '\n')
env = dict(os.environ, PATH='%s;%s;%s' % (T.VC_IDE, T.VC_BIN, os.environ.get('PATH', '')), LIB=';'.join(str(p) for p in T.LIB_DIRS))
log = subprocess.run([str(T.VC_BIN / 'link.exe'), '@%s' % (od / (gate + '.rsp'))], capture_output=True, text=True, errors='replace', env=env, cwd=R).stdout
(od / (gate + '.verbose.log')).write_text(log)
out, sym, ref = [], None, None
for l in log.splitlines():
    s = l.strip()
    if s.startswith('Found '): sym, ref = s[6:], None
    elif s.startswith('Referenced in '): ref = ref or s[14:]
    elif s.startswith('Loaded ') and sym and sub in s.lower(): out.append('%s\t%s\t%s\n' % (s[7:].rstrip('.'), sym, ref))
(H / 'rounds' / ('pulls-%s.tsv' % gate)).write_text(''.join(out))
print(len(out), 'pulls of *%s* members ->' % sub, 'rounds/pulls-%s.tsv' % gate)
