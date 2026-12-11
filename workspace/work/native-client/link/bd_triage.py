"""bd_triage.py BDIFF.txt [OUT] : classify bodydiff rows BEFORE giving them to agents (3 batches of 12 cost ~230k tokens for 0 exact,
mostly rows no agent can fix). Classes: iat-thunk, jmp-thunk, eh-stub, lib (zlib/G3D/XTP/Boost members), parked (Fn file has PARKED),
no-src (no native-classes source mentions Class::method), agent (the rest). Writes OUT (default rounds/bd-agent.txt) with agent rows only."""
import sys, os, re, collections
bd = sys.argv[1]; out = sys.argv[2] if len(sys.argv) > 2 else 'rounds/bd-agent.txt'
R = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../..'))
sys.argv = [sys.argv[0], os.path.join(R, 'out/one-build/run/x.exe'), '', r'(?!)']
import pefile, capstone
gb = pefile.PE(os.path.join(R, 'clients/2008-06/Roblox.exe'), fast_load=True); base = gb.OPTIONAL_HEADER.ImageBase; img = gb.get_memory_mapped_image()
cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
NC = os.path.join(R, 'rebuild/2008-06/native-classes')
srcs = None
def has_src(sym):
    global srcs
    m = re.match(r'\?(\w+)@(\w+)@', sym)
    if not m: return False
    if srcs is None: srcs = [open(os.path.join(NC, f), errors='replace').read() for f in os.listdir(NC) if f.endswith('.cpp') and not f.startswith('Fn_')]
    k = '%s::%s' % (m[2], m[1]); return any(k in s for s in srcs)
def x87(a, n=400):
    """>= 15% of the first n instructions are x87 (f*): 12-06 batches 0-2 parked every such row (operand order / scheduling class)"""
    ins = list(cs.disasm(bytes(img[a - base:a - base + 4 * n]), a))[:n]; ret = next((k for k, i in enumerate(ins) if i.mnemonic == 'ret'), len(ins))
    body = ins[:ret + 1] or ins; return sum(i.mnemonic.startswith('f') for i in body) >= 0.15 * len(body)
c = collections.Counter(); keep = []
for l in open(bd):
    r = l.rstrip('\n').split('\t')
    if len(r) < 4: continue
    a = int(r[2], 16); ins = list(cs.disasm(bytes(img[a - base:a - base + 16]), a))[:2]
    s = ' '.join(i.mnemonic + ' ' + i.op_str for i in ins); fn = os.path.join(NC, 'Fn_%s.cpp' % r[2])
    k = ('iat-thunk' if s.startswith('jmp dword ptr [') else 'jmp-thunk' if ins and ins[0].mnemonic == 'jmp'
         else 'eh-stub' if len(ins) > 1 and ins[0].mnemonic == 'mov' and 'eax, 0x' in ins[0].op_str and ins[1].mnemonic == 'jmp'
         else 'lib' if r[3].startswith(('zlib', 'G3D:', 'XTP', 'Boost'))
         else 'x87' if x87(a)
         else 'parked' if os.path.exists(fn) and 'PARKED' in ''.join(open(fn, errors='replace').readlines()[:3])
         else 'no-src' if not has_src(r[1]) else 'agent')
    c[k] += 1
    if k == 'agent': keep.append('%s\t%s\tbdiff %s definer %s\n' % (r[2], r[1], r[0], r[3]))
open(out, 'w').writelines(keep)
print(' '.join('%s=%d' % kv for kv in c.most_common()), '->', out)
