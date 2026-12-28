"""globcheck.py [FILTER] [--objs DIR]: wrong-but-exact references. Byte comparison masks addresses, so an exact function may use
another global or call another function. Walks every relocation of every exact function next to the shipped bytes.
  data-merged  one symbol of ours, two shipped addresses        data-split  one shipped variable, two symbols of ours (private copy)
  call         a call/function pointer that reaches another function than the shipped one     text  a literal with other contents
  import       another import than shipped                      noread/nowrite  a variable ours only writes / only reads, shipped does both
globals.py/targets.py do parts of this from a linked build (map); this one reads the objects, so statics, REL32 and literals count.
ponytail: a function is walked only when all its bytes outside relocations equal shipped; inexact ones are invisible."""
import bisect, collections, json, struct, sys, re
from pathlib import Path
import capstone, pefile
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold, exact

args = sys.argv[1:]; OBJ = fold.OBJ
if '--objs' in args: i = args.index('--objs'); OBJ = Path(args[i + 1]); del args[i:i + 2]
flt = args[0] if args else ''
pe = pefile.PE(str(fold.ROOT / 'clients/2008-06/Roblox.exe')); IB = pe.OPTIONAL_HEADER.ImageBase; IM = pe.get_memory_mapped_image()
SEC = [(IB + s.VirtualAddress, IB + s.VirtualAddress + s.Misc_VirtualSize, s.Characteristics) for s in pe.sections]
TEXT = SEC[0][:2]
writable = lambda a: any(x <= a < y and c & 0x80000000 for x, y, c in SEC)
intext = lambda a: TEXT[0] <= a < TEXT[1]
mapped = lambda a: IB <= a < IB + len(IM) - 8
u32 = lambda a: struct.unpack_from('<I', IM, a - IB)[0]
IMP = {i.address: (i.name or b'#%d' % i.ordinal).decode('latin-1') for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports}
ADDR = {k: int(v, 16) for k, v in exact.ADDR.items()}
CS = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); CS.detail = True


def thunk(a):      # follow jmp thunks
    for _ in range(3):
        if intext(a) and IM[a - IB] == 0xE9: a = (a + 5 + struct.unpack_from('<i', IM, a - IB + 1)[0]) & 0xffffffff
        else: break
    return a


def same_body(a, b, depth=2):
    """two shipped functions that are copies of each other (the shipped linker kept both)"""
    x, y = a, b
    for _ in range(400):
        i, j = next(CS.disasm(bytes(IM[x - IB:x - IB + 16]), x), None), next(CS.disasm(bytes(IM[y - IB:y - IB + 16]), y), None)
        if not i or not j or i.mnemonic != j.mnemonic: return False
        if i.op_str != j.op_str:
            if i.mnemonic in ('call', 'jmp') or i.mnemonic[0] == 'j':
                try: p, q = int(i.op_str, 16), int(j.op_str, 16)
                except ValueError: return False
                if p - a != q - b and p != q and not (depth and same_body(p, q, depth - 1)): return False
            else: return False
        if i.mnemonic in ('ret', 'jmp', 'int3'): return True
        x += i.size; y += j.size
    return False


def insns(buf, at):
    for i in CS.disasm(bytes(buf), at):
        yield i
        if i.mnemonic in ('ret', 'jmp', 'int3'): return


def block(a):
    """shipped basic block: instructions, addresses replaced by the literal they point at when it is a string or constant"""
    return [(i.mnemonic, re.sub(r'0x[0-9a-f]{6,}', lambda m: const(int(m[0], 16)), i.op_str) if i.mnemonic[0] not in 'jc' else '') for i in insns(IM[a - IB:a - IB + 200], a)]


def const(a):
    if not mapped(a) or writable(a) or intext(a): return 'A'
    return IM[a - IB:a - IB + 4].hex()


def ourblock(c, k, lo, off, code, rel):
    b = bytearray(code[off:off + 200])
    r = {va - lo - off: (si, ty) for va, si, ty in rel if off <= va - lo < off + 200}
    out = []
    for i in insns(b, 0):
        op = i.op_str if i.mnemonic[0] not in 'jc' else ''
        for x in range(i.address, i.address + i.size):
            if x in r:
                n, v, sec, sc = c.syms[r[x][0]]; add = struct.unpack_from('<i', b, x)[0]
                s = secbytes(c, sec - 1, v + add, 4).hex() if sec > 0 and not c.secs[sec - 1][5] & 0x80000020 else 'A'
                op = re.sub(r'0x[0-9a-f]+(?=\]|$)|(?<=\[)0(?=\])|(?<=, )0$|(?<=push )0$', s, op, count=1) if i.operands else op
        out.append((i.mnemonic, op))
    return out


objs = [fold.Coff(OBJ / n) for n in (fold.ROOT / 'work/native-client/link/srcgate-order.txt').read_text().split() if (OBJ / n).exists()]
names = [n for n in (fold.ROOT / 'work/native-client/link/srcgate-order.txt').read_text().split() if (OBJ / n).exists()]
refs = collections.defaultdict(lambda: collections.defaultdict(list))      # key -> shipped address -> [(function, offset)]
kind = {}                                                                  # key -> 'code' | 'data'
acc = collections.defaultdict(set)                                         # data key -> r w a, over all our functions
bodies = collections.defaultdict(set); issues = []; nf = [0, 0]; where = {}


def secbytes(c, k, off, n):
    s = c.secs[k]; return bytes(c.b[s[2] + off:s[2] + off + n]) if s[2] else b'\0' * min(n, max(s[1] - off, 0))


def rodata(c, k, off):
    """our literal at (section, offset), or None when it holds relocations or is writable"""
    s = c.secs[k]
    if not s[5] & 0x40 or s[5] & 0x80000000 or any(off <= va < off + 4 for va, _, _ in c.rel(k)): return None
    return secbytes(c, k, off, s[1] - off)


statics = collections.Counter(n for c in objs for n, v, sec, sc in c.syms.values() if sc == 3 and sec > 0 and c.secs[sec - 1][5] & 0x20)      # one name, many bodies: its address is one of them
for oi, (on, c) in enumerate(zip(names, objs)):
    unit = on.replace('client_', '').replace('.cpp.obj', '')
    for si, (fn, v, sec, sc) in c.syms.items():
        if sec <= 0 or sc not in (2, 3) or fn[0] in '.$' or not c.secs[sec - 1][5] & 0x20: continue
        k = sec - 1; s = c.secs[k]
        lo, hi = (0, s[1]) if s[5] & 0x1000 else c.slice(k, v)
        if v != lo: continue
        code = secbytes(c, k, lo, hi - lo); rel = [r for r in c.rel(k) if lo <= r[0] < hi]
        h = None
        if sc == 2: h = c.sechash(k) if s[5] & 0x1000 else c.sechash(k, 3, v); bodies[fn].add(h)
        # reads / writes, exact or not
        ins = None
        a = ADDR.get(fn) if sc == 2 or statics[fn] == 1 else None; ok = False
        if a and intext(a):
            m = bytearray(code); t = bytearray(IM[a - IB:a - IB + len(code)])
            for va, _, _ in rel: m[va - lo:va - lo + 4] = t[va - lo:va - lo + 4] = b'\0\0\0\0'
            # trailing switch tables and padding are part of the section: compare up to the last instruction
            end = len(m)
            while end and m[end - 1] == 0xCC: end -= 1
            ok = m[:end] == t[:end]
        nf[ok] += 1
        for va, si2, ty in rel:
            off = va - lo
            tn, tv, tsec, tsc = c.syms[si2]
            add = struct.unpack_from('<i', code, off)[0]
            if tsec == sec and not tn.startswith('?'):          # jump table / own labels: a case that lands in another block
                want = tv + (add if tn.startswith('.') or tn.startswith('$') else 0) - lo
                if ok and ty == 6 and struct.unpack_from('<I', IM, a - IB + off)[0] - a != want:
                    got = struct.unpack_from('<I', IM, a - IB + off)[0]
                    if ourblock(c, k, lo, want, code, rel) != block(got): issues.append(('switch', want, got - a, (unit, fn, off)))      # block order alone is harmless
                continue
            tsecn = c.secs[tsec - 1] if tsec > 0 else None
            code_t = bool(tsecn and tsecn[5] & 0x20) or (tsec == 0 and ty == 0x14)
            if tsc == 2 or tsec <= 0: key, sym_add = tn, add
            elif tn.startswith('.'): key, sym_add = '%s!%s#%d+%x' % (unit, tn, tsec, add), 0
            else: key, sym_add = '%s!%s' % (unit, tn), add
            # access kind
            if not code_t and ty == 6:
                if ins is None:
                    ins = {}
                    for i in CS.disasm(code, 0):
                        for b in range(i.address, i.address + i.size): ins[b] = i
                i = ins.get(off)
                if i:
                    r = 'a'
                    for n, o in enumerate(i.operands):
                        if o.type == capstone.x86.X86_OP_MEM and i.disp_offset and i.address + i.disp_offset == off and i.mnemonic != 'lea':
                            r = 'w' if o.access & capstone.CS_AC_WRITE else 'r'
                            if o.access & 3 == 3: r = 'w'      # inc/or/add on memory
                    acc[key].add(r)
            if not ok: continue
            sv = struct.unpack_from('<I', IM, a - IB + off)[0]
            if ty == 0x14: tgt = (a + off + 4 + struct.unpack_from('<i', IM, a - IB + off)[0] - add) & 0xffffffff
            elif ty == 6: tgt = (sv - sym_add) & 0xffffffff
            else: continue
            at = (unit, fn, off)
            if not mapped(tgt): continue
            if tn.startswith('__imp_'):
                want = re.sub(r'^__imp__?', '', tn); want = re.sub(r'@\d+$', '', want) if not tn.startswith('__imp_?') else tn[6:]
                got = IMP.get(tgt)
                if got and got.lstrip('_') != want.lstrip('_') and not got.startswith('#'): issues.append(('import', tn, got, at))
                continue
            if tsec > 0 and not code_t:
                lit = rodata(c, tsec - 1, tv + (add if key == tn or not tn.startswith('.') else add))
                if lit is not None and (tn.startswith(('??_C', '__real', '__xmm', '$SG', '.rdata')) or tn.startswith('??_C')):
                    size = len(lit) if len(lit) <= 4096 else 0
                    if tn.startswith(('.', '??_C', '$SG')) and size:       # up to the end of this one string
                        z = lit.find(b'\0'); size = z + 1 if z >= 0 else 4
                    if size:
                        theirs = bytes(IM[sv - IB:sv - IB + size]) if mapped(sv) else b''      # sv and lit both include the addend
                        if theirs != lit[:size]: issues.append(('text', lit[:min(size, 80)], theirs[:80], at))
                    continue
            if tn.startswith(('??_C', '__real', '__xmm', '??_R', '__ehfuncinfo', '__unwindtable', '__TI', '__CT', '___safe', '__except', '__tls')): continue
            if code_t: tgt = thunk(tgt)
            kind[key] = 'code' if code_t else 'data'
            refs[key][tgt].append(at); where[key] = (c, tsec, tv)

split = lambda l: 'x%d %s' % (len(l), ', '.join('%s %s+%x@%x' % (u, fold.undname(f)[:60], o, ADDR[f]) for u, f, o in sorted(set(l), key=lambda x: (x[1], x[2]))[:2]))
out = collections.defaultdict(list)
byaddr = collections.defaultdict(dict)
for key, m in refs.items():
    for t, l in m.items(): byaddr[t][key] = l
for key, m in sorted(refs.items()):
    if len(m) < 2: continue
    ad = sorted(m)
    if kind[key] == 'code':
        if all(same_body(ad[0], b) for b in ad[1:]): continue
    elif all(not writable(x) for x in ad) and len({bytes(IM[x - IB:x - IB + 16]) for x in ad}) == 1: continue
    out[kind[key] + '-merged'].append('%s\n' % fold.undname(key)[:200] + ''.join('      %08x x%d: %s\n' % (t, len(m[t]), split(m[t])) for t in ad))
for t, m in sorted(byaddr.items()):
    if len(m) < 2: continue
    data = all(kind[k] == 'data' for k in m)
    if data and not writable(t): continue                     # equal constants, vtables folded
    if not data:
        hs = [bodies.get(k) for k in m]
        if all(hs) and set.intersection(*hs): continue        # identical bodies folded by the shipped linker
    out['data-split' if data else 'code-split'].append('%08x\n' % t + ''.join('      %s [%s]: %s\n' % (fold.undname(k)[:150], k[:90], split(l)) for k, l in m.items()))
for key, m in sorted(refs.items()):
    if kind[key] != 'code' or key not in ADDR: continue
    want = thunk(ADDR[key])
    for t, l in m.items():
        if t != want and intext(t) and not same_body(t, want): out['call'].append('%s\n      we have it at %08x, shipped calls %08x from %s\n      there: %s\n' % (fold.undname(key)[:200], want, t, split(l), [fold.undname(k)[:90] for k, v in ADDR.items() if v == t][:2]))
for tag, x, y, (u, f, o) in issues: out[tag].append('%r != shipped %r: %s %s+%x\n' % (x, y, u, fold.undname(f)[:90], o))
# shipped accesses of one variable
TB = bytes(IM[TEXT[0] - IB:TEXT[1] - IB])


def shipped_acc(t):
    r = set(); p = struct.pack('<I', t); i = TB.find(p)
    while i >= 0:
        for back in (1, 2, 3, 4):
            ins = next(CS.disasm(TB[i - back:i + 12], TEXT[0] + i - back), None)
            if ins and ins.disp_offset == back and ins.disp == t - (1 << 32 if ins.disp >= 1 << 31 else 0):
                if ins.mnemonic == 'lea': r.add('a')
                else:
                    for o in ins.operands:
                        if o.type == capstone.x86.X86_OP_MEM: r.add('w' if o.access & capstone.CS_AC_WRITE else 'r')
                break
            if ins and ins.imm_offset == back: r.add('a'); break
        i = TB.find(p, i + 1)
    return r


for key, m in sorted(refs.items()):
    if kind[key] != 'data': continue
    a = acc.get(key, set())
    if 'a' in a or ('r' in a) == ('w' in a): continue
    miss = 'w' if 'r' in a else 'r'
    for t, l in m.items():
        if writable(t) and miss in shipped_acc(t): out['nowrite' if miss == 'w' else 'noread'].append('%08x %s [%s]: %s\n' % (t, fold.undname(key)[:150], key[:80], split(l)))
print('%d objects, %d functions exact and walked, %d not' % (len(objs), nf[1], nf[0]))
for k in ('data-split', 'data-merged', 'nowrite', 'noread', 'switch', 'import', 'text', 'call', 'code-merged', 'code-split'):
    l = [x for x in out[k] if flt in x or flt == k]
    print('\n=== %s: %d' % (k, len(l))); [print('  ' + x.rstrip()) for x in l]
