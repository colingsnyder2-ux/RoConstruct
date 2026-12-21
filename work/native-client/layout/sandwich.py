"""sandwich.py TAG OUT.json: for each junk-named client unit, find the out-of-line ('f', not COMDAT 'f i') functions it supplies
in srcgate.map, and the nearest named-unit functions just before and after each in the image. When both neighbours come from
the same non-junk unit, the junk unit's code sat inside that unit's .obj in the original link: propose merging it there."""
import json, re, subprocess, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[2]
L = ROOT / 'rebuild/2008-06/layout'
tag, outp = sys.argv[1], sys.argv[2]
on = {re.sub(r'[^\w.]', '_', p.relative_to(L).as_posix()) + '.obj': p.relative_to(L).as_posix() for p in L.rglob('*') if p.suffix.lower() in ('.cpp', '.c')}
junk = {l.split()[-1] for l in subprocess.run([sys.executable, str(HERE / 'junk_names.py'), '--list'], capture_output=True, text=True, cwd=ROOT).stdout.splitlines()[1:]}
fs = []
for l in open(ROOT / 'out/one-build/srcgate' / tag / 'srcgate.map', errors='ignore'):
    m = re.match(r'\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(f i|f)\s+(\S+\.obj)\s*$', l)
    if m and m[4] in on:
        fs.append((int(m[2], 16), m[3], on[m[4]]))
fs.sort()
res = {}
for i, (a, k, u) in enumerate(fs):
    if u not in junk:
        continue
    prv = next((x[2] for x in reversed(fs[:i]) if x[2] != u), None)
    nxt = next((x[2] for x in fs[i + 1:] if x[2] != u), None)
    res.setdefault(u, set()).add((prv, nxt))
out = {}
for u, s in res.items():
    hosts = {p for p, n in s if p == n and p and p not in junk}
    if len(hosts) == 1 and all(p == n for p, n in s):
        out[u] = hosts.pop()
Path(outp).write_text(json.dumps(out, indent=1))
print(len(out), 'sandwiched of', len(junk), 'junk;', len(res), 'have out-of-line code')
for u, h in list(out.items())[:25]:
    print(' ', Path(u).name, '->', h)
