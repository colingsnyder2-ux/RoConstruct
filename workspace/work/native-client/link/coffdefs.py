"""coffdefs.py SYMBOL|vt:CLASS... [--rsp RSP] : canonical objs whose COFF symbol table DEFINES (section > 0, external) any SYMBOL.
Finds every competing COMDAT definer at once (the map shows only the winner), and every /alternatename alias of SYMBOL. Plain COFF + bigobj headers."""
import sys, struct
from pathlib import Path
H = Path(__file__).resolve().parent
args = sys.argv[1:]; rsp = H / 'canonical.rsp'
if '--rsp' in args: i = args.index('--rsp'); rsp = Path(args[i + 1]); del args[i:i + 2]
vt = [a[3:] for a in args if a.startswith('vt:')]  # vt:CLASS -> every ??_7CLASS@@... in the canonical map (12-07: recompile ALL vtable definers after a header virtual change)
if vt:
    import re
    g = open(H / 'canonical.gate').read().split()[1]; m = open(H.parents[2] / 'out/one-build/run' / (g + '.map'), errors='ignore').read()
    args = [a for a in args if not a.startswith('vt:')] + sorted({x for c in vt for x in re.findall(r'\s(\?\?_7' + re.escape(c) + r'@@6B\S*)', m)})
want = set(a.encode() for a in args)
BIG = bytes.fromhex('c7a1bad1dbaa1b4ba53ad05e9e3a1c45')  # ANON_OBJECT_HEADER_BIGOBJ ClassID (bigobj)
def defs(d):
    if d[:4] == b'\0\0\xff\xff' and d[12:28] == BIG:
        nsec, ptr, n = struct.unpack_from('<III', d, 44); off0, esz, secfmt = 56, 20, '<i'
    else:
        ptr, n = struct.unpack_from('<II', d, 8); esz, secfmt = 18, '<h'
    strt = ptr + n * esz; out = []; k = 0
    while k < n:
        e = ptr + k * esz; nm = d[e:e + 8]
        if nm[:4] == b'\0\0\0\0': o = struct.unpack_from('<I', nm, 4)[0]; nm = d[strt + o:d.index(b'\0', strt + o)]
        else: nm = nm.rstrip(b'\0')
        sec = struct.unpack_from(secfmt, d, e + 12)[0]; cls = d[e + esz - 2]; aux = d[e + esz - 1]
        if sec > 0 and cls == 2 and nm in want: out.append(nm.decode())
        k += 1 + aux
    return out
for l in open(rsp):
    o = l.strip().strip('"')
    if not o.lower().endswith('.obj'): continue
    try: d = open(o, 'rb').read()
    except OSError: continue
    if not any(w in d for w in want): continue
    try: r = defs(d)
    except Exception as e: print('ERR', o, e); continue
    if r: print(len(r), o)
    for w in want:  # /alternatename:SYM=TARGET in .drectve: an alias the map shows at TARGET's address under TARGET's definer
        k = d.find(b'alternatename:' + w + b'=')
        if k >= 0: print('ALIAS', d[k + 14:d.find(b' ', k)].decode(errors='replace')[:160], o)
