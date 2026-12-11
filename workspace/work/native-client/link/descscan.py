"""descscan.py OUR_EXE : original dynamic initializers (007f0000-0080e000) whose name strings our exe lacks.
Each row: init addr, descriptor object (mov ecx, imm), strings pushed, code pointers pushed (getter/setter/function) with a
* when rounds/missing.tsv lists it. These are reflection descriptor statics our sources never define, so /OPT:REF drops their
callbacks. -> rounds/descmiss.tsv"""
import sys, re, json, bisect
from pathlib import Path
import pefile, capstone
H = Path(__file__).resolve().parent; R = H.parents[2]
pe = pefile.PE(str(R / 'clients/2008-06/Roblox.exe'), fast_load=True); im = pe.get_memory_mapped_image(); B = 0x400000
ours = open(sys.argv[1], 'rb').read()
reg = json.load(open(R / 'work/2008-06/identity-registry.json'))
codes = sorted(int(a, 16) for a, v in reg.items() if v.get('kind') == 'code')
miss = {l.split('\t')[0] for l in open(H / 'rounds/missing.tsv')}
cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def s(v):
    o = v - B
    if not 0 <= o < len(im): return None
    e = im.find(b'\0', o); b = bytes(im[o:e])
    return b.decode() if 1 < len(b) < 80 and all(32 <= c < 127 for c in b) else None
rows = []
for k, f in enumerate(codes):
    if not 0x7f0000 <= f < 0x80e000: continue
    end = codes[k + 1] if k + 1 < len(codes) else f + 0x80
    strs, fns, obj = [], [], ''
    for i in cs.disasm(bytes(im[f - B:end - B]), f):
        for m in re.findall(r'0x[0-9a-f]{5,}', i.op_str):
            v = int(m, 16)
            if i.mnemonic == 'mov' and i.op_str.startswith('ecx') and 0x900000 <= v < 0xa00000: obj = '%08x' % v
            elif 0x401000 <= v < 0x7f0000 and i.mnemonic in ('push', 'mov') and '%08x' % v in reg: fns.append('%08x%s' % (v, '*' if '%08x' % v in miss else ''))
            elif (t := s(v)) is not None: strs.append(t)
        if i.mnemonic == 'call' and strs: break  # first descriptor ctor only
    if fns and strs and len(strs[-1]) > 2 and not any(m.start() % 4 == 0 or ours[m.start() - 1] == 0 for m in re.finditer(re.escape(strs[-1].encode()) + bytes([0]), ours)):  # descriptor name = last pushed string; literals are 4-aligned (ours may follow a float, no leading NUL)
        rows.append(('%08x' % f, obj, '|'.join(strs), ' '.join(fns)))
with open(H / 'rounds/descmiss.tsv', 'w') as o:
    for r in rows: o.write('\t'.join(r) + '\n')
print(len(rows), 'initializers whose name strings are absent;', sum(r[3].count('*') for r in rows), 'missing callbacks -> rounds/descmiss.tsv')
