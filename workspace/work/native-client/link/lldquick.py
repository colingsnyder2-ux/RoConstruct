"""lldquick.py TAG : link out/one-build/link/TAG.native-link.rsp with LLVM lld-link (fast) into out/one-build/lld/.
Prints unresolved / duplicate counts and the unresolved symbol set (for NEW-unresolved / dup checks only).
lld lays code out differently from link.exe: never use its exe for bodydiff, probe, walk or the gate. 12-07."""
import os, re, subprocess, sys, time
from pathlib import Path
R = Path(__file__).resolve().parents[3]; sys.path.insert(0, str(R / 'work/donorfree-route'))
import auto_link_triage as alt
T = sys.argv[1]; src = R / f'out/one-build/link/{T}.native-link.rsp'; O = R / 'out/one-build/lld'; O.mkdir(exist_ok=True)
import struct, json
def drectve_alts(p):  # /alternatename FROM names in a COFF obj's .drectve sections
    b = open(p, 'rb').read(); n = struct.unpack_from('<H', b, 2)[0]; o = 20 + struct.unpack_from('<H', b, 16)[0]; out = []
    for i in range(n):
        h = b[o + 40 * i: o + 40 * i + 40]
        if h[:8].rstrip(b'\0') == b'.drectve':
            sz, ptr = struct.unpack_from('<II', h, 16)
            out += re.findall(r'/alternatename:"?([^=" ]+)=', b[ptr:ptr + sz].decode('latin-1'), re.I)
    return out
CA = O / '_drectve.cache.json'; cache = json.loads(CA.read_text()) if CA.exists() else {}; objalt = set()
for l in src.read_text(errors='replace').splitlines():
    f = l.strip().strip('"')
    if f.lower().endswith('.obj') and os.path.exists(f):
        k = f'{f}|{os.path.getmtime(f)}'
        if k not in cache: cache[k] = drectve_alts(f)
        objalt.update(cache[k])
CA.write_text(json.dumps(cache))
lines = []; seen = {}; conf = []
for l in src.read_text(errors='replace').splitlines():
    if l.strip().strip('"').startswith('/alternatename:') and l.strip().strip('"')[15:].partition('=')[0] in objalt:
        conf.append(l.strip().strip('"')[15:] + ' (rsp alias dropped: an obj .drectve aliases the same name)'); continue
    u = l.strip().strip('"').upper()
    if u.startswith(('/OUT:', '/MAP:', '/ERRORLIMIT', '/FIXED:NO')): continue  # lld: own out/map; errorlimit -> /errorlimit:0 below
    if u.startswith('/ALTERNATENAME:'):  # lld rejects a 2nd alias of one name; link.exe takes the first one -> keep first, report
        a, _, b = l.strip().strip('"')[15:].partition('=')
        if a in seen:
            if seen[a] != b: conf.append(f'{a}={b} (kept {seen[a]})')
            continue
        seen[a] = b
    lines.append(l)
lines += [f'"/OUT:{O / (T + ".exe")}"', '/errorlimit:0']
rsp = O / f'{T}.rsp'; rsp.write_text('\n'.join(lines) + '\n')
env = dict(os.environ, LIB=';'.join(str(p) for p in alt.LIB_DIRS))
t = time.time()
for _ in range(1):  # obj-obj .drectve alias conflicts are fatal in lld: fix them (objaliasconf.py GATE) instead of retrying
    p = subprocess.run([r'C:\Program Files\LLVM\bin\lld-link.exe', f'@{rsp}'], capture_output=True, text=True, errors='replace', env=env, cwd=str(R / 'out/one-build/link'))
    log = p.stdout + p.stderr; m = re.search(r'/alternatename: conflicts: (\S+?)=', log)
    if not m: break
    conf.append(f'{m.group(1)} rsp alias dropped (obj directive conflicts)')
    lines = [l for l in lines if not l.strip().strip('"').startswith(f'/alternatename:{m.group(1)}=')]; rsp.write_text('\n'.join(lines) + '\n')
(O / f'{T}.log').write_text(log)
und = sorted(set(re.findall(r'undefined symbol: (.+)', log)))
dup = len(re.findall(r'duplicate symbol: ', log))
(O / f'{T}.undef.txt').write_text('\n'.join(und) + '\n'); (O / f'{T}.aliasconflicts.txt').write_text('\n'.join(conf) + '\n')
if conf: print(f'ALIAS CONFLICTS {len(conf)} -> {O / (T + ".aliasconflicts.txt")}')
print(f'LLD {T} rc={p.returncode} {time.time() - t:.1f}s undefined={len(und)} duplicate={dup} log={O / (T + ".log")}')
