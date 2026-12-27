"""findfn.py HOME EDIT.py REGEX: where in the shipped client the matching functions of an edited file are, by their bytes with relocations masked
(prints the best addresses with the number of differing bytes)."""
import sys, re; from pathlib import Path; sys.path[:0] = [str(Path(__file__).parent)]
import fold, trysrc, numpy as np; from addrmap import load, R
h = (sys.argv[1] if sys.argv[1].startswith('libraries/') else 'client/' + sys.argv[1]) + '.cpp'; o = load(R / 'clients/2008-06/Roblox.exe'); C = fold.comp()
g = {'t': (fold.L / h).read_bytes().decode('latin-1').replace('\r\n', '\n'), 're': re}; g.update(C=C, h=h); exec(open(sys.argv[2]).read(), g)
m, e = C(h, g['t'], g.get('flags') or C.flags(h)); assert m, e[-600:]
T = np.frombuffer(bytes(o[0]), np.uint8)
for f in sorted(m.funcs()):
    if not re.search(sys.argv[3], f) or f[0] in '$_': continue
    b, rl = trysrc.body(m, f); b = np.frombuffer(bytes(b), np.uint8); k = np.ones(len(b), bool)
    for v, _ in rl: k[v:v + 4] = False
    st = np.arange(0, len(T) - len(b), 16); d = np.zeros(len(st), int)
    for i in np.flatnonzero(k)[:400]: d += T[st + i] != b[i]
    print(f[:90], len(b), ['%08x:%d' % (st[i] + o[1], d[i]) for i in np.argsort(d)[:3]])
