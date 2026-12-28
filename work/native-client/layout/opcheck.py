"""opcheck.py TAG: compare what the operands of matched functions point at (strings, float and integer constants, imports), ours vs
the shipped client. bodydiff only checks that both operands are addresses; a wrong string or constant behind one passes it."""
import bisect, json, re, struct, sys
import capstone, pefile
import exact
from addrmap import load, R
tag = sys.argv[1]; G = R / 'out/one-build/run' / ('srcgate-%s.exe' % tag)
def image(p):
    pe = pefile.PE(str(p), fast_load=True); pe.parse_data_directories([1, 5]); b = pe.OPTIONAL_HEADER.ImageBase
    rel = {b + e.rva for d in pe.DIRECTORY_ENTRY_BASERELOC for e in d.entries if e.type == 3}
    imp = {i.address: (i.name or b'#%d' % i.ordinal).decode() for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports}
    sec = [(b + s.VirtualAddress, b + s.VirtualAddress + s.SizeOfRawData, s.Name.rstrip(b'\0').decode()) for s in pe.sections]
    return pe.get_memory_mapped_image(), b, rel, imp, sec
O, S = image(G), image(R / 'clients/2008-06/Roblox.exe')
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def body(im, a, end):
    m, b, rel, _, _ = im; out = []
    for i in md.disasm(bytes(m[a - b:end - b]), a):
        out.append(i)
        if i.mnemonic == 'int3': break
    return out
def refs(im, i): return [(o, struct.unpack_from('<I', im[0], i.address + o - im[1])[0]) for o in range(1, i.size - 3) if i.address + o in im[2]]
def ro(im, a): return next((n for lo, hi, n in im[4] if lo <= a < hi), '')
def text(im, a):
    m, b = im[0], im[1]; e = m.find(b'\0', a - b, a - b + 400); t = bytes(m[a - b:e]) if e > 0 else b''
    return t if len(t) > 1 and all(31 < c < 127 or c in (9, 10, 13) for c in t) else None
names = {}
for l in open(G.with_suffix('.map'), errors='ignore'):
    m = re.match(r'\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(.*)', l)
    if m: names.setdefault(int(m[2], 16), []).append((m[1], m[3].split()[-1]))
st = sorted(names); so = sorted({int(v, 16) for v in exact.ADDR.values() if v}); seen = set(); n = 0
def key(im, a, e): return ' '.join(i.mnemonic + re.sub(r'0x[0-9a-f]{6,8}', 'A', '' if i.mnemonic[0] in 'jc' and i.op_str.startswith('0x') else i.op_str) for i in body(im, a, e))
free = [a for a in st if not any(exact.ADDR.get(n) for n, _ in names[a])]   # functions without a recorded address: pair by a body unique in both
ends = dict(zip(st, st[1:])); done = {int(exact.ADDR[n], 16) for v in names.values() for n, _ in v if exact.ADDR.get(n)}
fm = json.loads((R / 'docs/function-map.json').read_text(encoding='utf-8')); ship = sorted({f[0] for f in fm['functions']}); left = [(a, b) for a, b in zip(ship, ship[1:]) if a not in done]
def uniq(im, l):
    d = {}
    for a, e in l:
        k = key(im, a, min(e, a + 20000)); d.setdefault(k, []).append(a)
    return {k: v[0] for k, v in d.items() if len(v) == 1 and k.count(' ') > 12}
x, y = uniq(O, [(a, ends.get(a, a + 4096)) for a in free]), uniq(S, left); same = {x[k]: '%08x' % y[k] for k in x.keys() & y.keys()}
so = sorted(set(so) | set(ship)); print(len(free), 'functions without an address,', len(same), 'paired by body')
if '-v' in sys.argv:
    for a, b in sorted(same.items(), key=lambda q: q[1]): print('pair', b, names[a][0][0])
for k, a in enumerate(st):
    for nm, obj in names[a]:
        t = exact.ADDR.get(nm) or same.get(a)
        if not t or (a, t) in seen: continue
        t = int(t, 16); seen.add((a, t)); e = st[k + 1] if k + 1 < len(st) else a + 4096; j = bisect.bisect_right(so, t)
        x, y = body(O, a, min(e, a + 20000)), body(S, t, min(so[j] if j < len(so) else t + 4096, t + 20000))
        q = min(len(x), len(y))
        if [i.mnemonic for i in x[:q]] != [i.mnemonic for i in y[:q]] or not q: continue
        n += 1
        for i, l in zip(x[:q], y[:q]):
            for (_, p), (_, r) in zip(refs(O, i), refs(S, l)):
                u, v = O[3].get(p), S[3].get(r)
                if u != v and (u and v): print('import', nm[:80], '%x' % l.address, u, '|', v, obj); continue
                if u or v: continue
                u, v = text(O, p), text(S, r)
                if u != v and i.mnemonic in ('push', 'mov', 'lea') and (len(v or b'') > 3 and r not in S[2] or len(u or b'') > 3 and p not in O[2]): print('string', nm[:80], '%x' % l.address, (u or b'?')[:70], '|', (v or b'?')[:70], obj)
                elif i.mnemonic.startswith('f') or i.mnemonic.endswith(('ss', 'sd', 'ps')):
                    w = 8 if 'qword' in i.op_str else 4 if 'dword' in i.op_str else 16
                    if ro(O, p) == '.rdata' == ro(S, r):
                        u, v = bytes(O[0][p - O[1]:p - O[1] + w]), bytes(S[0][r - S[1]:r - S[1] + w])
                        if u != v: print('number', nm[:80], '%x' % l.address, i.op_str[:30], *[struct.unpack('<d' if w == 8 else '<f', z[:min(w, 8)])[0] if w < 16 else z.hex() for z in (u, v)], obj)
print(n, 'functions compared')
