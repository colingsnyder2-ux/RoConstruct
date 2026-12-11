"""descwhere.py NAME... : where is a reflection descriptor named NAME (e.g. AmbientReverb, MoveTo)?
Prints: is the name string in the original / our canonical exe; the original initializer(s) pushing it (007f..-080e..) and
their neighbours' names (=> which unit, which order); every rebuild/2008-06 source quoting "NAME" and whether that source's
obj is in canonical.rsp (linked) or not. Replaces ~8 manual greps per descriptor (12-06 audit)."""
import sys, re, json
from pathlib import Path
import pefile, capstone
H = Path(__file__).resolve().parent; R = H.parents[2]
pe = pefile.PE(str(R / 'clients/2008-06/Roblox.exe'), fast_load=True); im = bytes(pe.get_memory_mapped_image()); B = 0x400000
gate = open(H / 'canonical.gate').read().split()[1]
ours = open(R / 'out/one-build/run' / (gate + '.exe'), 'rb').read()
rsp = open(H / 'canonical.rsp').read()
reg = json.load(open(R / 'work/2008-06/identity-registry.json'))
inits = sorted(int(a, 16) for a, v in reg.items() if v.get('kind') == 'code' and 0x7f0000 <= int(a, 16) < 0x80e000)
cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def strs(f):
    out = []
    for i in cs.disasm(im[f - B:f - B + 0x40], f):
        for m in re.findall(r'0x[0-9a-f]{6}\b', i.op_str):
            o = int(m, 16) - B
            if 0 <= o < len(im):
                e = im.find(b'\0', o); b = im[o:e]
                if 1 < len(b) < 40 and all(32 <= c < 127 for c in b): out.append(b.decode())
        if i.mnemonic == 'call': break
    return out
srcs = list((R / 'rebuild/2008-06/native-classes').glob('*.cpp')) + list((R / 'rebuild/2008-06/layout').rglob('*.cpp'))
for name in sys.argv[1:]:
    z = name.encode() + b'\0'
    print('== %s  orig:%s ours(%s):%s' % (name, z in im, gate, z in ours))
    for k, f in enumerate(inits):
        if strs(f)[-1:] == [name]:
            nb = ['%08x:%s' % (g, (strs(g) or ['?'])[-1]) for g in inits[max(0, k - 3):k + 4]]
            print('  init %08x  neighbours %s' % (f, ' '.join(nb)))
    q = '"%s"' % name
    for s in srcs:
        t = s.read_text(errors='ignore')
        if q in t:
            rel = s.relative_to(R / 'rebuild/2008-06').as_posix()
            stem = rel.replace('layout/', '').replace('/', '_') if rel.startswith('layout/') else s.stem
            print('  %-70s %s' % (rel, 'LINKED' if (stem + '.obj') in rsp or ('\\' + s.stem + '.obj') in rsp else 'unlinked'))
