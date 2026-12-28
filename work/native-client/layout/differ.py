"""differ.py TAG: linked functions of ours whose code is not the shipped function's (addresses masked), libraries included:
shipped address, percent equal, shipped size, name, object. Lines ending in LINE differ only in small constants (usually __LINE__)."""
import bisect, difflib, json, re, sys
import exact
from addrmap import load, R
TAG = sys.argv[1]; G = R / 'out/one-build/srcgate' / TAG; O, S = load(G / 'srcgate.exe'), exact.EXE
names = {}
for l in open(G / 'srcgate.map', errors='ignore'):
    m = re.match(r'\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(.*)', l)
    if m and not m[1].startswith('__catch$'): names.setdefault(int(m[2], 16), []).append((m[1], m[3].split()[-1]))
st = sorted(names); ship = sorted({f[0] for f in json.loads((R / 'docs/function-map.json').read_text(encoding='utf-8'))['functions']} | {int(v, 16) for v in exact.ADDR.values() if v})
def key(im, a, l):
    j = bisect.bisect_right(l, a); e = min(l[j] if j < len(l) else a + 4096, a + 30000); out = []
    for i in exact.CS.disasm(bytes(im[0][a - im[1]:e - im[1]]).rstrip(b'\xcc'), a):
        out.append(i.mnemonic + (' A' if i.mnemonic[0] in 'jc' and i.op_str.startswith('0x') else ' ' + re.sub(r'0x[0-9a-f]{6,8}', 'A', i.op_str)))
    return out
allk = {}
for a in ship:
    if S[2] <= a < S[3]: allk.setdefault('\n'.join(key(S, a, ship)), a)      # our body elsewhere in the client: the recorded address is wrong, not the code
num = lambda k: [re.sub(r'\b0x[0-9a-f]+|\b\d+\b', 'N', x) for x in k]; n = 0; rows = []
for a in st:
    t = sorted({(exact.ADDR[n_], n_, o) for n_, o in names[a] if exact.ADDR.get(n_) and not n_.startswith(('__ehhandler', '__unwind', '$', '??_C'))})
    if not t: continue
    n += 1; x = key(O, a, st)
    if any(key(S, int(v, 16), ship) == x for v, _, _ in t): continue
    if '\n'.join(x) in allk and len(x) > 8: print('%08x' % allk['\n'.join(x)], 'not', t[0][0], t[0][1][:110], file=sys.stderr); continue
    v, nm, o = t[0]; y = key(S, int(v, 16), ship); rows.append((o, v, 100 * difflib.SequenceMatcher(None, x, y, False).ratio(), len(y), nm, 'LINE' if num(x) == num(y) else ''))
for o, v, p, l, nm, w in sorted(rows): print(v, '%3d%%' % p, '%4d' % l, nm[:110], o, w, sep='\t')
print(n, 'functions with a known address,', len(rows), 'differ', file=sys.stderr)
