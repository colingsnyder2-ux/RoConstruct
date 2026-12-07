"""datascan.py [OBJ_SUBSTR]: content-based data comparison, canonical exe vs original. Writes rounds/datascan.tsv."""
import sys, re, json, bisect, collections, struct
from pathlib import Path
import pefile, capstone
from capstone.x86 import X86_OP_MEM, X86_OP_IMM
H = Path(__file__).resolve().parent; R = H.parents[2]
filt = sys.argv[1] if len(sys.argv) > 1 else ''
nm = open(H / 'canonical.gate').read().split()[1]
exe, mp = R / 'out/one-build/run' / (nm + '.exe'), R / 'out/one-build/run' / (nm + '.map')
orig = R / 'clients/2008-06/Roblox.exe'
reg = json.load(open(R / 'work/2008-06/identity-registry.json'))
by_name = {}; codes = []
for a, v in reg.items():
    if v.get('kind') == 'code': codes.append(int(a, 16))
    if v.get('name') and not v.get('placeholder') and v.get('kind') == 'code': by_name.setdefault(v['name'], set()).add(int(a, 16))
codes.sort()
names = collections.defaultdict(list); starts = set(); objof = {}
for l in open(mp, errors='ignore'):
    m = re.match(r'\s*000[1-4]:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(f?)\s*i?\s*(\S*)', l)
    if m:
        va = int(m[2], 16); names[va].append(m[1]); objof[va] = m[4]
        if m[3] == 'f': starts.add(va)
st = sorted(starts); allva = sorted(names)
def img(p):
    pe = pefile.PE(str(p)); b = pe.OPTIONAL_HEADER.ImageBase
    rel = {r.rva + b for d in pe.DIRECTORY_ENTRY_BASERELOC for r in d.entries if r.type == 3}
    sec = [(s.VirtualAddress + b, s.VirtualAddress + b + min(s.Misc_VirtualSize, s.SizeOfRawData), s.Name.rstrip(b'\0').decode()) for s in pe.sections]
    iat = {i.address: '%s!%s' % (e.dll.decode().lower(), i.name.decode() if i.name else '#%d' % i.ordinal) for e in pe.DIRECTORY_ENTRY_IMPORT for i in e.imports}
    return pe.get_memory_mapped_image(), b, pe.OPTIONAL_HEADER.SizeOfImage, rel, sec, iat
ob, obase, osz, orel, osec, OI = img(exe); gb, gbase, gsz, grel, gsec, GI = img(orig)
def secof(secs, va):
    for lo, hi, n in secs:
        if lo <= va < hi: return n
cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); cs.detail = True
def ins(im, base, lo, hi):
    out = []
    for i in cs.disasm(bytes(im[lo - base:hi - base]), lo):
        out.append(i)
        if i.mnemonic == 'int3': break
    return out
def absops(i, base, size):
    r = []
    for o in i.operands:
        if o.type == X86_OP_MEM and o.mem.base == 0 and o.mem.index == 0 and base <= o.mem.disp < base + size: r.append(o.mem.disp)
        elif o.type == X86_OP_IMM and base + 0x100000 <= o.imm < base + size and i.mnemonic in ('push', 'mov'): r.append(o.imm)
    return r
def orig_addr(ns):
    for n in ns:
        if n in by_name: return min(by_name[n])
        m = re.search(r'func_([0-9a-f]{8})', n)
        if m: return int(m[1], 16)
def symof(p):  # (start, end) of our map symbol containing p
    k = bisect.bisect_right(allva, p) - 1
    return (allva[k], allva[k + 1] if k + 1 < len(allva) else p + 4) if k >= 0 else None
votes = collections.defaultdict(collections.Counter)
for k, s in enumerate(st):
    oa = orig_addr(names[s])
    if oa is None: continue
    e = min(st[k + 1] if k + 1 < len(st) else s + 0x400, s + 0x2000)
    j = bisect.bisect_right(codes, oa); oe = min(codes[j] if j < len(codes) else oa + 0x400, oa + 0x2000)
    try: a = ins(ob, obase, s, e); b = ins(gb, gbase, oa, oe)
    except Exception: continue
    if len(a) < len(b) - 2 or len(a) > len(b) + 2 or [x.mnemonic for x in a[:len(b)]] != [x.mnemonic for x in b[:len(a)]]: continue
    for x, y in zip(a, b):
        for p, q in zip(absops(x, obase, osz), absops(y, gbase, gsz)):
            if p in OI or q in GI or p < 0x410000 or q < 0x402000: continue
            sy = symof(p)
            if sy: votes[sy[0]][q - (p - sy[0])] += 1
vmap = {}; conflict = set()
for s, c in votes.items():
    t = c.most_common(2)
    if len(t) > 1 and t[0][1] < 2 * t[1][1]: conflict.add(s)
    vmap[s] = t[0][0]
def expect(t):  # our pointer target -> expected original VA or None
    if t in names and t in starts:
        c = {min(by_name[n]) for n in names[t] if n in by_name} | {int(m[1], 16) for n in names[t] for m in [re.search(r'func_([0-9a-f]{8})', n)] if m}
        return c or None  # set of acceptable orig addrs
    sy = symof(t)
    if sy and sy[0] in vmap and sy[0] not in conflict: return {vmap[sy[0]] + t - sy[0]}
qc = collections.Counter(vmap[s] for s in vmap if s not in conflict)
rows = []; tot = collections.defaultdict(lambda: collections.Counter()); bad = collections.Counter()
for s in sorted(names):
    sec = secof(osec, s)
    if sec not in ('.rdata', '.data') or s in OI: continue
    if filt and filt not in objof.get(s, ''): continue
    end = min(symof(s)[1], [h for l, h, n in osec if l <= s < h][0]); size = end - s
    if size <= 0: continue
    n0 = names[s][0]; ob0 = s - obase
    if n0.startswith('??_C@_0'): size = min(size, ob.find(b'\0', ob0) - ob0 + 1)
    elif n0.startswith('??_C@_1'):
        w = ob0
        while ob[w:w + 2] != b'\0\0': w += 2
        size = min(size, w + 2 - ob0)
    elif n0.startswith('??_R0'): size = min(size, 8 + ob.find(b'\x00', ob0 + 8) - ob0 - 8 + 1)
    elif n0.startswith('??_7'):  # vtable: leading run of reloc dwords
        w = 0
        while w + 4 <= size and s + w in orel: w += 4
        size = min(size, w) if w else size
    elif n0.startswith('__real@'): size = min(size, len(n0[7:]) // 2)
    elif n0.startswith(('__CT??', '??_R1')): size = min(size, 0x1c)  # 12-07: fixed MSVC x86 EH/RTTI record sizes (was gap to the next symbol: __CT rows 'differed' over 3 KB)
    elif n0.startswith(('__TI', '??_R3')): size = min(size, 0x10)
    elif n0.startswith('??_R4'): size = min(size, 0x14)
    elif n0.startswith('__CTA'): size = min(size, 4 + 4 * struct.unpack_from('<I', ob, ob0)[0])
    elif n0.startswith('??_R2'):  # BaseClassArray: run of reloc dwords
        w = 0
        while w + 4 <= size and s + w in orel: w += 4
        size = min(size, w) if w else size
    if s not in votes: status, q = 'unmapped', 0
    elif s in conflict or qc[vmap[s]] > 1: status, q = 'conflicting-mapping', vmap[s]
    else:
        q = vmap[s]; status = 'exact'; unv = 0
        if not secof(gsec, q) or secof(gsec, q + size - 1) != secof(gsec, q): status = 'unmapped orig-out-of-raw'
        else:
            for o in range(0, size):
                if status != 'exact': break
                a_, b_ = s + o, q + o
                if o % 4 == 0 and o + 4 <= size and (a_ in orel or b_ in grel):
                    da, db = struct.unpack_from('<I', ob, a_ - obase)[0], struct.unpack_from('<I', gb, b_ - gbase)[0]
                    if da == db and a_ in orel and b_ in grel and expect(da) is None: continue
                    if (a_ in orel) != (b_ in grel): status = 'reloc-differ at +%x' % o
                    else:
                        ex = expect(da)
                        if ex is not None and db not in ex: status = 'reloc-differ at +%x' % o
                        elif ex is None and status == 'exact': unv += 1
                    continue
                if o % 4 and (a_ - o % 4 in orel): continue
                if ob[a_ - obase] != gb[b_ - gbase]: status = 'bytes-differ +%x' % o
    if status == 'exact' and unv: status = 'exact-unverified-relocs'
    rows.append((names[s][0][:80], objof.get(s, ''), '%08x' % q if q else '', str(size), status, '%08x' % s))
    k = status.split()[0]; tot[sec][k] += 1
    if k in ('bytes-differ', 'reloc-differ'): bad[objof.get(s, '')] += size
with open(H / 'rounds/datascan.tsv', 'w', encoding='utf-8') as f:
    for r in rows: f.write('\t'.join(r) + '\n')
print({k: dict(v) for k, v in tot.items()})
print('top objs by differing bytes:', bad.most_common(5))
