"""Attribute our .text surplus: unpaired map functions per obj, plus duplicated bodies. Read-only."""
import json, re, struct, sys, collections
from pathlib import Path
R = Path(__file__).resolve().parents[3]
name = (R / 'work/native-client/link/canonical.gate').read_text().split()[1]
run = R / 'out/one-build/run'
reg = json.load(open(R / 'work/2008-06/identity-registry.json'))
code = {k: v for k, v in reg.items() if v.get('kind') == 'code'}
n2a = collections.defaultdict(set)
for a, v in code.items(): n2a[v['name']].add(a)
CAP = 0x4000
def paired(sym):
    if sym in n2a: return n2a[sym]
    m = re.fullmatch(r'(?:fn|func|handle|sub)_([0-9a-fA-F]{8})', sym)
    if m and m.group(1).lower() in code: return {m.group(1).lower()}
    return set()
mp = open(run / f'{name}.map', errors='replace').read().splitlines()
syms = []; textend = None
for ln in mp:
    m = re.match(r'\s*0001:([0-9a-f]{8})\s+(\S+)\s+([0-9a-f]{8})\s+(f?)\s*i?\s*(\S+)\s*$', ln)
    if m: syms.append((int(m[1], 16), int(m[3], 16), m[2], m[5], m[4] == 'f'))
    m = re.match(r' 0001:([0-9a-f]{8}) ([0-9a-f]{8})H \.text\$yd', ln)
    if m: textend = int(m[1], 16) + int(m[2], 16)
exe = (run / f'{name}.exe').read_bytes()
pe = struct.unpack_from('<I', exe, 0x3c)[0]
nsec = struct.unpack_from('<H', exe, pe + 6)[0]; opt = struct.unpack_from('<H', exe, pe + 20)[0]
base = struct.unpack_from('<I', exe, pe + 52)[0]
for i in range(nsec):
    o = pe + 24 + opt + 40 * i
    if exe[o:o+8].rstrip(b'\0') == b'.text':
        tva, tfile = struct.unpack_from('<I', exe, o + 12)[0], struct.unpack_from('<I', exe, o + 20)[0]
by = {}
for s in sorted(syms, key=lambda s: s[0]): by.setdefault(s[0], []).append(s)
offs = sorted(by)
rows = []
for i, o in enumerate(offs):
    g = by[o]
    if not any(s[4] for s in g): continue  # only 'f' symbols start a function
    nxt = offs[i + 1] if i + 1 < len(offs) else textend
    pa = set()
    for s in g: pa |= paired(s[2])
    rows.append((o, g[0][1], min(nxt - o, CAP), g, pa))
IMG = (0xa1,0xa3,0x68,0xb8,0xb9,0xba,0xbb,0xbe,0xbf,0x8b,0x89,0x8d)
def norm(rva, size):  # mask call/jmp rel32 and absolute image addresses (heuristic)
    b = bytearray(exe[tfile + rva - tva: tfile + rva - tva + size]); i = 0
    while i < len(b) - 4:
        if b[i] in (0xe8, 0xe9): b[i+1:i+5] = bytes(4); i += 5; continue
        if b[i] in IMG and base <= struct.unpack_from('<I', b, i + 1)[0] < base + 0x800000:
            b[i+1:i+5] = bytes(4); i += 5; continue
        i += 1
    return bytes(b).rstrip(bytes([0xcc, 0x90, 0]))
agg = collections.defaultdict(lambda: [0, 0, []])
tot = unp = 0
groups = collections.defaultdict(list)
for o, rva, size, g, pa in rows:
    tot += size; obj = g[0][3]
    if not pa:
        unp += size; a = agg[obj]; a[0] += size; a[1] += 1; a[2].append((size, g[0][2]))
    nb = norm(rva, size)
    if len(nb) >= 8 and nb.count(0) * 3 < len(nb): groups[nb].append((len(nb), pa, obj))
dup = 0; dobj = collections.Counter()
for v in groups.values():
    if len(v) < 2: continue
    orig = set().union(*[p for _, p, _ in v]); extra = len(v) - max(1, len(orig))
    if extra > 0:  # charge the unpaired copies first
        dup += extra * v[0][0]
        for s, p, ob in sorted(v, key=lambda x: bool(x[1]))[:extra]: dobj[ob] += s
out = sorted(agg.items(), key=lambda x: -x[1][0])
with open(Path(__file__).resolve().parent / 'rounds/text-surplus.tsv', 'w', encoding='utf-8') as f:
    f.write('obj\tunpaired_bytes\tn_funcs\ttop3\tdup_extra_bytes\n')
    for ob, (b, n, l) in out:
        f.write(f"{ob}\t{b}\t{n}\t{'; '.join(x[1][:60] for x in sorted(l, reverse=True)[:3])}\t{dobj.get(ob,0)}\n")
print(f'map {name}: funcs {len(rows)}, func bytes {tot:#x}, unpaired {unp:#x} ({unp}), dup-extra {dup:#x} ({dup}), text end {textend:#x}')
for ob, (b, n, l) in out[:25]:
    print(f'{b:8d} {n:5d} dup{dobj.get(ob,0):6d} {ob[:44]:44s} {sorted(l, reverse=True)[0][1][:40]}')
