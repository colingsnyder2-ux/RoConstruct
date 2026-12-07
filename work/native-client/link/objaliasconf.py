"""objaliasconf.py GATE : /alternatename FROM names given DIFFERENT targets by two linked objs' .drectve (or obj vs rsp).
link.exe silently keeps one; lld-link refuses. Each row is an alias ambiguity to resolve (alias audit). 12-07."""
import os, re, struct, sys, collections
from pathlib import Path
R = Path(__file__).resolve().parents[3]; T = sys.argv[1]
src = R / f'out/one-build/link/{T}.native-link.rsp'; A = collections.defaultdict(set)
for l in src.read_text(errors='replace').splitlines():
    f = l.strip().strip('"')
    if f.startswith('/alternatename:'): a, _, b = f[15:].partition('='); A[a].add((b, 'rsp'))
    elif f.lower().endswith('.obj') and os.path.exists(f):
        b = open(f, 'rb').read(); n = struct.unpack_from('<H', b, 2)[0]; o = 20 + struct.unpack_from('<H', b, 16)[0]
        for i in range(n):
            h = b[o + 40 * i: o + 40 * i + 40]
            if h[:8].rstrip(b'\0') == b'.drectve':
                sz, ptr = struct.unpack_from('<II', h, 16)
                for x, y in re.findall(r'/alternatename:"?([^=" ]+)=([^" ]+)', b[ptr:ptr + sz].decode('latin-1'), re.I): A[x].add((y, os.path.basename(f)))
rows = [(a, v) for a, v in A.items() if len({t for t, _ in v}) > 1]
out = R / f'work/native-client/link/rounds/objaliasconf-{T}.tsv'
out.write_text(''.join(f'{a}\t' + ' | '.join(f'{t}@{w}' for t, w in sorted(v)) + '\n' for a, v in rows))
k = collections.Counter('obj-obj' if all(w != 'rsp' for _, w in v) else 'obj-rsp' for _, v in rows)
print(len(rows), 'conflicting alias names', dict(k), '->', out)
