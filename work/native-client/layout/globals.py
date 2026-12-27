"""globals.py TAG [all]: writable globals the shipped exe has once but our build has at two or more addresses (private copies made by stand-in files).
Walks every paired function next to the shipped code (needs addrmap.py TAG first). 'w' = written there. Without 'all': only variables where some copy is written."""
import sys, json, re, bisect, collections; from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); from addrmap import load, R; import capstone, pefile
tag = sys.argv[1]; HX = re.compile(r'0x[0-9a-f]{6,8}\b')
E1, E2 = R / ('out/one-build/run/srcgate-%s.exe' % tag), R / 'clients/2008-06/Roblox.exe'; o, s = load(E1), load(E2); at, nm = {}, collections.defaultdict(list)
def rw(p):
    pe = pefile.PE(str(p), fast_load=True); b = pe.OPTIONAL_HEADER.ImageBase
    return [(b + x.VirtualAddress, b + x.VirtualAddress + x.Misc_VirtualSize) for x in pe.sections if x.Characteristics & 0x80000000]
W1, W2 = rw(E1), rw(E2); inside = lambda a, w: any(x <= a < y for x, y in w); data = []
for l in open(E1.with_suffix('.map'), errors='ignore'):
    m = re.match(r'\s*([0-9a-f]{4}):[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(f?)\s*i?\s*(\S*)', l)
    if not m or m[2].startswith('__catch$'): continue
    a = int(m[3], 16)
    if m[1] == '0001' and m[4]: at[m[2]] = a; nm[a].append(m[2])
    elif m[1] != '0001': data.append((a, m[2], m[5]))
data.sort(); starts = sorted(nm); cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def dis(im, a, n): return [(i.mnemonic, i.op_str) for i in cs.disasm(bytes(im[0][a - im[1]:a - im[1] + n]), a)]
use = collections.defaultdict(lambda: collections.defaultdict(list)); seen = set()
A = json.loads((R / 'out/one-build/addr.json').read_text()); known = {int(a, 16) for a, _ in A.values()}
for n in at:  # stand-ins carry the shipped address in their name
    m = re.search(r'(?:fn_|Fn)([0-9a-f]{8})\b', n.replace('@', ' ')) if n not in A and '$' not in n else None
    if m and int(m[1], 16) not in known: A[n] = [m[1], '']
for n, (a, ob) in sorted(A.items(), key=lambda i: i[1]):
    if n not in at or at[n] in seen: continue
    p = at[n]; seen.add(p); q = int(a, 16); k = bisect.bisect(starts, p); e = min((starts[k] if k < len(starts) else p + 64) - p, 0x4000)
    for x, y in zip(dis(o, p, e), dis(s, q, e)):
        if x[0] != y[0]: break
        if x[0][0] == 'j' or x[0] == 'call' or HX.sub('X', x[1]) != HX.sub('X', y[1]): continue
        for u, v in zip(HX.findall(x[1]), HX.findall(y[1])):
            u, v = int(u, 16), int(v, 16)
            if inside(u, W1) and inside(v, W2): use[v][u].append(('w' if '[' in x[1].split(',')[0] and x[0] not in ('cmp', 'test', 'push') else 'r', q, n))
for u, n, ob in data:  # placeholder variables named after the shipped address ('n')
    m = re.search(r'(?<![0-9a-f])0?(0[0-9a-f]{7})(?![0-9a-f])', n) if not n.startswith('??_C') else None
    if m and inside(int(m[1], 16), W2): use[int(m[1], 16)][u].append(('n', 0, n))
rows = 0
for v, us in sorted(use.items()):
    if len(us) < 2 or ('all' not in sys.argv and not any(t[0] in 'wn' for l in us.values() for t in l)): continue
    rows += 1; print('%08x' % v)
    for u, l in sorted(us.items(), key=lambda i: -len(i[1])):
        k = bisect.bisect(data, (u, '\xff')) - 1; d = data[k] if k >= 0 else (u, '?', '?')
        print('    %s %-2d %s+%x [%s] in %s' % (''.join(sorted({t[0] for t in l})), len(l), d[1][:80], u - d[0], d[2].replace('client_', '')[:45], ' '.join('%08x' % x for x in sorted({t[1] for t in l})[:5])))
print(rows, 'shared variables split')
