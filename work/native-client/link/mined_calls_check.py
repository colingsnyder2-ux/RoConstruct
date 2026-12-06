"""mined_calls_check.py ADDR [SRC.cpp] : call-target guard for a mined/native source whose `roc check` says 100% (roc check ignores call targets).
Compiles src/2008-06/ADDR.cpp (or SRC), takes the call/jmp relocations of its biggest code section in order, pairs them with the original
function's out-of-function E8/E9 sites (registry names) and prints MISMATCH lines (toy/alias names with no registry identity are skipped).
Exit 1 on any mismatch. No link needed."""
import sys, re, json, bisect
from pathlib import Path
import pefile, capstone
H = Path(__file__).resolve().parent; R = H.parents[2]
sys.path.insert(0, str(R)); sys.path.insert(0, str(H))
import objdefs
from roc import match
addr = sys.argv[1].lower(); oa = int(addr, 16)
src = Path(sys.argv[2]) if len(sys.argv) > 2 else R / 'src/2008-06' / (addr + '.cpp')
reg = json.load(open(R / 'work/2008-06/identity-registry.json'))
codes = sorted(int(a, 16) for a, v in reg.items() if v.get('kind') == 'code')
oe = codes[bisect.bisect_right(codes, oa)] if bisect.bisect_right(codes, oa) < len(codes) else oa + 0x400
pe = pefile.PE(str(R / 'clients/2008-06/Roblox.exe'), fast_load=True); img = pe.get_memory_mapped_image(); base = pe.OPTIONAL_HEADER.ImageBase
def rn(va): v = reg.get('%08x' % va); return v and not v.get('placeholder') and v['name']
orig = []
for i in capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32).disasm(bytes(img[oa - base:oe - base]), oa):
    if i.bytes[0] in (0xE8, 0xE9) and len(i.bytes) == 5:
        t = int.from_bytes(i.bytes[1:], 'little', signed=True) + i.address + 5
        if i.bytes[0] == 0xE8 or not (oa <= t < oe): orig.append((i.address, t))
raw = match.compile_text('2008-06', src.read_text(encoding='utf-8'))
tmp = R / 'out/census2/_mined_calls.obj'; tmp.write_bytes(raw)
secs, syms, _ = objdefs.symtab(str(tmp)); rl = objdefs.relocs(str(tmp))
code = max((i for i, s in enumerate(secs, 1) if s[1] & 0x20), key=lambda i: secs[i - 1][4])   # biggest code section
ours = [n for o, n, t in sorted(rl.get(code, [])) if t == 0x14]   # IMAGE_REL_I386_REL32 = call/jmp displacements
if len(ours) != len(orig): print('%s: %d call relocs vs %d original sites - cannot pair' % (addr, len(ours), len(orig))); sys.exit(2)
bad = 0
names = {v.get('name') for v in reg.values() if not v.get('placeholder')}
for k, (n, (site, t)) in enumerate(zip(ours, orig)):
    want = rn(t)
    if want and n != want and n in names:
        bad += 1; print('MISMATCH site %d (%08x): source calls %s, original calls %s (%08x)' % (k, site, n[:70], want[:70], t))
print('%s: %d sites paired, %d MISMATCH' % (addr, len(orig), bad)); sys.exit(1 if bad else 0)
