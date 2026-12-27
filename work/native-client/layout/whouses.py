"""whouses.py REGEX: which layout objects refer to (not define) a symbol, and which alias maps to it."""
import sys, re, struct, collections; from pathlib import Path
sys.path[:0] = [str(Path(__file__).parent)]; import fold
rx = re.compile(sys.argv[1]); refs = collections.defaultdict(set); defs = collections.defaultdict(set); al = collections.defaultdict(set)
for u in (fold.L / 'client').rglob('*.cpp'):
    p = fold.OBJ / fold.on('client/' + u.relative_to(fold.L / 'client').as_posix())
    if not p.exists(): continue
    b = p.read_bytes(); st, n = struct.unpack_from('<II', b, 8); tab = st + 18 * n; i = 0
    for m in re.finditer(rb'/alternatename:([^= "]+)=([^ "\0]+)', b, re.I): al[m[2].decode('latin-1')].add(m[1].decode('latin-1'))
    while i < n:
        o = st + 18 * i; nm = b[o:o + 8]
        nm = b[tab + struct.unpack('<I', nm[4:])[0]:].split(b'\0', 1)[0] if nm[:4] == b'\0\0\0\0' else nm.rstrip(b'\0')
        nm = nm.decode('latin-1')
        if b[o + 16] == 2: (defs if struct.unpack_from('<h', b, o + 12)[0] or struct.unpack_from('<I', b, o + 8)[0] else refs)[nm].add(u.stem)
        i += 1 + b[o + 17]
for s in sorted(set(refs) | set(defs)):
    if rx.search(s): print(s[:130], '\n   def', sorted(defs[s])[:6], '\n   use', sorted(refs[s])[:12], *(['\n   alias %s used by %s' % (a, sorted(refs[a])[:8]) for a in sorted(al[s])]))
