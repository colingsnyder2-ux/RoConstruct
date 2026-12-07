"""dataref_check.py EXE MAP [OBJ_SUBSTR]: per paired function (map name -> original addr via registry), walk instructions in lockstep (same mnemonic sequence);
for absolute operands (imm/mem disp inside the image data range) compare our symbol name (map, any section) to the original registry name; print named-vs-named mismatches."""
import sys, re, json, bisect, collections
from pathlib import Path
import pefile, capstone
from capstone.x86 import X86_OP_MEM, X86_OP_IMM
H = Path(__file__).resolve().parent; R = H.parents[2]
exe, mp = Path(sys.argv[1]), Path(sys.argv[2]); filt = sys.argv[3] if len(sys.argv) > 3 else ''
reg = json.load(open(R / 'work/2008-06/identity-registry.json'))
by_name = {}; codes = []
for a, v in reg.items():
    if v.get('kind') == 'code': codes.append(int(a, 16))
    if v.get('name') and not v.get('placeholder') and v.get('kind') == 'code': by_name.setdefault(v['name'], set()).add(int(a, 16))
codes.sort()
rn = {int(a, 16): v['name'] for a, v in reg.items() if v.get('name')}
names = collections.defaultdict(list); starts = set(); objof = {}
for l in open(mp, errors='ignore'):
    m = re.match(r'\s*000[1-4]:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(f?)\s*i?\s*(\S*)', l)
    if m:
        va = int(m[2], 16); names[va].append(m[1]); objof[va] = m[4]
        if m[3] == 'f': starts.add(va)
st = sorted(starts)
def img(p):
    pe = pefile.PE(str(p), fast_load=True); return pe.get_memory_mapped_image(), pe.OPTIONAL_HEADER.ImageBase, pe.OPTIONAL_HEADER.SizeOfImage
ob, obase, osz_ = img(exe); gb, gbase, gsz = img(R / 'clients/2008-06/Roblox.exe')
def iat(p):
    pe = pefile.PE(str(p)); return {i.address: '%s!%s' % (e.dll.decode().lower(), i.name.decode() if i.name else '#%d' % i.ordinal) for e in pe.DIRECTORY_ENTRY_IMPORT for i in e.imports}
OI, GI = iat(exe), iat(R / 'clients/2008-06/Roblox.exe')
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
def oname(va):
    for d in range(0, 1):
        n = rn.get(va)
        if n: return n
def orig_addr(ns):
    for n in ns:
        if n in by_name: return min(by_name[n])
        m = re.search(r'func_([0-9a-f]{8})', n)
        if m: return int(m[1], 16)
rows = []; nf = 0
for k, s in enumerate(st):
    if filt and filt not in objof.get(s, ''): continue
    oa = orig_addr(names[s])
    if oa is None: continue
    e = min(st[k + 1] if k + 1 < len(st) else s + 0x400, s + 0x2000)
    j = bisect.bisect_right(codes, oa); oe = min(codes[j] if j < len(codes) else oa + 0x400, oa + 0x2000)
    try: a = ins(ob, obase, s, e); b = ins(gb, gbase, oa, oe)
    except Exception: continue
    if len(a) < len(b) - 2 or len(a) > len(b) + 2 or [x.mnemonic for x in a[:len(b)]] != [x.mnemonic for x in b[:len(a)]]: continue
    nf += 1
    for x, y in zip(a, b):
        for p, q in zip(absops(x, obase, osz_), absops(y, gbase, gsz)):
            if p in OI or q in GI:  # IAT slot: compare dll!name (map labels of slots can be toy alias names)
                if OI.get(p) != GI.get(q): rows.append((names[s][0][:60], '%08x+%x' % (s, x.address - s), OI.get(p, '?')[:70], GI.get(q, '?')[:70], objof.get(s, '')))
                continue
            on = names.get(p); gn = rn.get(q)
            if on and gn and on[0].startswith('__ehhandler$') and gn.startswith('__ehhandler$'): continue  # ICF-folded handler twins: code, bodydiff covers
            if on and orig_addr(on) == q: continue  # code ref to the paired function
            if on and gn and gn not in on and not any(gn == n for n in on):
                rows.append((names[s][0][:60], '%08x+%x' % (s, x.address - s), on[0][:70], gn[:70], objof.get(s, '')))
with open(H / 'dataref.tsv', 'w', encoding='utf-8') as f:
    for r in rows: f.write('\t'.join(r) + '\n')
print(nf, 'functions compared;', len(rows), 'data-ref name mismatches -> dataref.tsv')
