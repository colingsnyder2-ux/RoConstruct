"""odis.py WHAT... [--gate G] [-n N] : disassemble the original and our body side by side, call targets named (registry for the
original, map for ours). WHAT = hex addr (original; ours found via registry name) or a mangled name (ours; original via registry).
Replaces the one-off pefile/capstone snippets (12-07 audit: ~15 of them in one hour)."""
import sys, re, json, struct
from pathlib import Path
import pefile, capstone
H = Path(__file__).resolve().parent; R = H.parents[2]
a = sys.argv[1:]; n = 24; gate = None
if '-n' in a: i = a.index('-n'); n = int(a[i + 1]); del a[i:i + 2]
if '--gate' in a: i = a.index('--gate'); gate = a[i + 1]; del a[i:i + 2]
gate = gate or open(H / 'canonical.gate').read().split()[1]
reg = json.load(open(R / 'work/2008-06/identity-registry.json'))
mp = open(R / 'out/one-build/run' / (gate + '.map'), errors='ignore').read()
a2n, n2a = {}, {}
for m in re.finditer(r'^\s*\d{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})', mp, re.M):
    x = int(m[2], 16); a2n.setdefault(x, m[1]); n2a.setdefault(m[1], x)
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def load(p):
    pe = pefile.PE(str(p)); iat = {i.address: (i.name or b'#%d' % (i.ordinal or 0)).decode() for d in getattr(pe, 'DIRECTORY_ENTRY_IMPORT', []) for i in d.imports}
    return pe, iat
po, oi = load(R / 'clients/2008-06/Roblox.exe'); pg, gi = load(R / 'out/one-build/run' / (gate + '.exe'))
def lines(pe, iat, addr, nm):
    out = []
    for i in md.disasm(pe.get_data(addr - 0x400000, n * 8), addr):
        s = '%s %s' % (i.mnemonic, i.op_str); t = None
        if i.mnemonic in ('call', 'jmp') or i.mnemonic.startswith('j'):
            k = re.search(r'0x([0-9a-f]+)\]?$', i.op_str)
            if k: t = int(k[1], 16)
        if t is not None:
            if '[' in i.op_str and t in iat: s += '  <' + iat[t] + '>'
            elif i.mnemonic == 'call' or i.mnemonic == 'jmp': s += '  <' + nm(t)[:60] + '>'
        out.append(s)
        if len(out) >= n or i.mnemonic == 'ret': break
    return out
on = lambda t: reg.get('%08x' % t, {}).get('name') or '?'
gn = lambda t: a2n.get(t, '?')
for w in a:
    if re.fullmatch(r'(0x)?[0-9a-fA-F]{6,8}', w):
        oa = int(w, 16); name = on(oa); ga = n2a.get(name)
    else:
        name = w; ga = n2a.get(w); oa = next((int(k, 16) for k, v in reg.items() if v.get('name') == w), None)
    print('==', name[:100], 'orig', hex(oa) if oa else '-', 'ours', hex(ga) if ga else '-')
    L = lines(po, oi, oa, on) if oa else []; G = lines(pg, gi, ga, gn) if ga else []
    for k in range(max(len(L), len(G))):
        x = L[k] if k < len(L) else ''; y = G[k] if k < len(G) else ''
        k_ = lambda z: re.sub(r'0x[0-9a-f]{5,8}', 'A', z) if '  <' in z and '<?>' not in z else z
        print(('   ' if k_(x) == k_(y) else ' ! ') + x[:70].ljust(70) + ' | ' + y[:70])
