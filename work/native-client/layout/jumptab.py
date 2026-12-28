"""jumptab.py TAG: switch jump tables of ours that send a case to other code than the shipped client's (exact.py and differ.py do not compare tables)"""
import re, struct, sys
import exact
from addrmap import load, R
TAG = sys.argv[1]; G = R / 'out/one-build/srcgate' / TAG; O, S = load(G / 'srcgate.exe'), exact.EXE
names = {}
for l in open(G / 'srcgate.map', errors='ignore'):
    m = re.match(r'\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(.*)', l)
    if m and exact.ADDR.get(m[1]) and not m[1].startswith(('__catch$', '__ehhandler', '__unwind', '$', '??_C')): names.setdefault(int(m[2], 16), []).append((int(exact.ADDR[m[1]], 16), m[1], m[3].split()[-1]))
u32 = lambda im, a: struct.unpack_from('<I', im[0], a - im[1])[0]


def tables(im, a):
    """[(kind, entries)] in code order; jump targets relative to the function start"""
    out, lim, stop = [], None, a + 60000
    for i in exact.CS.disasm(bytes(im[0][a - im[1]:stop - im[1]]), a):
        if i.address >= stop or i.mnemonic == 'int3': break
        if i.mnemonic == 'cmp' and (m := re.search(r', (0x[0-9a-f]+|\d+)$', i.op_str)): lim = int(m[1], 0)
        if m := re.fullmatch(r'dword ptr \[\w+\*4 (?:\+ (0x[0-9a-f]+))\]', i.op_str) if i.mnemonic == 'jmp' else None:
            t = int(m[1], 16); e = []; stop = min(stop, t) if t > i.address else stop
            while a <= (x := u32(im, t + 4 * len(e))) < t + 60000 and x - a < 60000 and len(e) < 1024: e.append(x - a)
            out.append(('jmp', e))
        elif i.mnemonic == 'movzx' and lim is not None and lim < 256 and (m := re.search(r'byte ptr \[\w+ \+ (0x[0-9a-f]{6,})\]$', i.op_str)):
            t = int(m[1], 16)
            if im[2] <= t < im[3]: out.append(('idx', list(im[0][t - im[1]:t - im[1] + lim + 1])))
    return out


n = 0
for a, t in sorted(names.items()):
    x = tables(O, a)
    if not x: continue
    n += 1; bad = None
    for v, nm, o in t:
        y = tables(S, v)
        k = [j for j, (p, q) in enumerate(zip(x, y)) if p[0] != q[0] or p[1][:min(len(p[1]), len(q[1]))] != q[1][:min(len(p[1]), len(q[1]))]] or ([-1] if len(x) != len(y) else [])
        if not k: bad = None; break
        bad = bad or (v, nm, o, k, x, y)
    if bad: print('%08x' % bad[0], bad[1][:110], bad[2], 'tables', bad[3], len(bad[4]), len(bad[5]), sep='\t')
print(n, 'functions with tables', file=sys.stderr)
