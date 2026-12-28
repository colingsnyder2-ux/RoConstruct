"""dupdata.py [EXE]: named read-only data of our client that shipped holds fewer copies of (a constant or table defined in several units).
Reads the linker map beside EXE; prints shipped copies, our copies and the symbols."""
import sys, re, glob, os, collections
sys.path[:0] = ['work/native-client/layout']; import initplace as I, fold
e = sys.argv[1] if len(sys.argv) > 1 else max(glob.glob('out/one-build/run/srcgate-n*.exe'), key=os.path.getmtime)
S, O = I.Img(fold.ROOT / 'clients/2008-06/Roblox.exe'), I.Img(e); at = {}
for l in open(e[:-4] + '.map', errors='ignore'):
    m = re.match(r'\s*\w{4}:\w{8}\s+(\S+)\s+(\w{8})\s.*?(\S+)\s*$', l)
    if m: at.setdefault(int(m[2], 16), (m[1], m[3]))
a = sorted(at); g = collections.defaultdict(list)
for x, y in zip(a, a[1:]):
    n, u = at[x]
    if O.text(x) or not u.startswith('client_') or n.startswith(('??_C', '__real', '??_7', '??_R', '$')) or not 12 <= y - x <= 4096: continue
    b = bytes(O.m[x - O.b:y - O.b]).rstrip(b'\0')
    if len(b) >= 12 and not any(O.b <= int.from_bytes(b[k:k + 4], 'little') < O.b + len(O.m) for k in range(0, len(b) - 3, 4)): g[b].append((n, u))      # tables of addresses always differ
s, o = bytes(S.m), bytes(O.m)
for b, v in g.items():
    i, j = s.count(b), o.count(b)
    if j > i: print(i, j, [f'{n[:60]} <{u[7:-4]}>' for n, u in v][:4])
