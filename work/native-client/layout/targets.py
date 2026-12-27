"""targets.py TAG [FILTER]: every call or function pointer in an otherwise exact function that reaches another function than the shipped code (from addr_target.json).
Prints caller (shipped address, name), position, what we reach and what the shipped code reaches. FILTER: text in the caller or callee."""
import sys, json, re, bisect, collections; from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); from addrmap import load, R, HEX; import capstone
tag = sys.argv[1]; flt = sys.argv[2] if len(sys.argv) > 2 else ''
o, s = load(R / ('out/one-build/run/srcgate-%s.exe' % tag)), load(R / 'clients/2008-06/Roblox.exe'); at, nm = {}, collections.defaultdict(list)
for l in open(R / ('out/one-build/run/srcgate-%s.map' % tag), errors='ignore'):
    m = re.match(r'\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+f\s*i?\s*(\S*)', l)
    if m and not m[1].startswith('__catch$'): at[m[1]] = int(m[2], 16); nm[int(m[2], 16)].append(m[1])
A = json.loads((R / 'out/one-build/addr.json').read_text()); who = collections.defaultdict(list); starts = sorted(nm); cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
for n, (a, _) in A.items(): who[int(a, 16)].append(n)
def dis(im, a, n): return [(i.mnemonic, i.op_str) for i in cs.disasm(bytes(im[0][a - im[1]:a - im[1] + n]), a)]
bad = {(x[0][0], int(x[2], 16)) for x in json.loads((R / 'out/one-build/addr_target.json').read_text())}; seen = set()
for n, (a, ob) in sorted(A.items(), key=lambda i: i[1]):
    if n not in at or at[n] in seen: continue
    p = at[n]; seen.add(p); q = int(a, 16); k = bisect.bisect(starts, p); e = min((starts[k] if k < len(starts) else p + 64) - p, 0x4000)
    for j, (x, y) in enumerate(zip(dis(o, p, e), dis(s, q, e))):
        if x[0] != y[0]: break
        for u, v in zip(HEX.findall(x[1]), HEX.findall(y[1])):
            u, v = int(u, 16), int(v, 16)
            if any((g, v) in bad for g in nm.get(u, [])[:1]) and (not flt or flt in n + str(nm[u]) + ob): print('%08x %s [%s] #%d %s\n    ours %s\n    shipped %08x %s' % (q, n[:90], ob.replace('client_', '')[:50], j, x[0], nm[u][0][:110], v, (who.get(v) or ['?'])[0][:110]))
