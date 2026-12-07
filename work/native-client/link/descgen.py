"""descgen.py INIT_ADDR... : draft C++ for original reflection-descriptor static initializers (descscan.py rows).
Decodes pushes (security imm, arg-name strings, name string, callback), `mov ecx, OBJ`, and the ctor's registry name
(undname -> template args). Prints one commented line per initializer to paste into the owning unit, then verify with
rc.py check SRC -c INIT '??__E<obj>' -c CALLBACK '?method@Class'. Object names are INFERRED; check every line."""
import sys, re, json, subprocess
from pathlib import Path
import pefile, capstone
H = Path(__file__).resolve().parent; R = H.parents[2]
pe = pefile.PE(str(R / 'clients/2008-06/Roblox.exe'), fast_load=True); im = pe.get_memory_mapped_image(); B = 0x400000
reg = json.load(open(R / 'work/2008-06/identity-registry.json'))
UND = R / 'tools/vc2008rtm/Program Files/Microsoft Visual Studio 9.0/VC/bin/undname.exe'
cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def s(v):
    o = v - B
    if not 0 <= o < len(im): return None
    e = im.find(b'\0', o); b = bytes(im[o:e])
    return b.decode() if 0 < len(b) < 80 and all(32 <= c < 127 for c in b) else None
def und(n):
    if not n.startswith('?'): return n
    return subprocess.run([str(UND), n], capture_output=True, text=True).stdout.split('is :- "')[-1].split('"')[0]
for a in sys.argv[1:]:
    f = int(a, 16); strs, imms, fn, obj, ctor = [], [], None, None, None
    for i in cs.disasm(bytes(im[f - B:f - B + 0x80]), f):
        v = [int(m, 16) for m in re.findall(r'0x[0-9a-f]+', i.op_str)]
        if i.mnemonic == 'push' and v:
            if v[0] < 0x100: imms.append(v[0])
            elif (t := s(v[0])) is not None: strs.append(t)
        elif i.mnemonic == 'push' and i.op_str in ('ecx', 'esi', 'ebx', 'edi') and not strs: imms.append(0)
        elif i.mnemonic == 'mov' and i.op_str.startswith('eax') and v and 0x401000 <= v[0] < 0x7f0000: fn = v[0]
        elif i.mnemonic == 'mov' and i.op_str.startswith('ecx') and v and 0x900000 <= v[0] < 0xa00000: obj = v[0]
        elif i.mnemonic == 'call' and v: ctor = v[0]; break
    cn = und(reg.get('%08x' % ctor, {}).get('name', '')) if ctor else '?'
    m = re.search(r'(\w+Desc<.*?>)::', cn); tmpl = m[1] if m else cn[:90]
    cb = reg.get('%08x' % fn, {}).get('name', '') if fn else ''
    name, args = (strs[-1], strs[-2::-1]) if strs else ('?', [])
    sec = {0: 'NeedTrustedCaller', 1: 'AnyCaller'}.get(imms[0] if imms else None, '?')
    print('// %s: %s obj %s ctor %s callback %s (%s)' % (a, tmpl, '%08x' % obj if obj else '-', '%08x' % ctor if ctor else '-',
                                                        '%08x' % fn if fn else '-', und(cb)[:80]))
    print('static Reflection::%s f_%s(&%s, %s, Reflection::FunctionDescriptor::%s);   // INFERRED: object name' % (
        re.sub(r'(?:class |struct | __cdecl|RBX::|Reflection::)', '', tmpl).replace('(void)', '()'), name[0].lower() + name[1:], (re.search(r'RBX::(\w+::\w+)\(', und(cb)) or [0, '?::' + cb])[1],
        ', '.join('"%s"' % x for x in [name] + args), sec))
