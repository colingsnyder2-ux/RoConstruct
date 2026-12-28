"""datascan.py [OBJ_SUBSTR]: content-based data comparison, canonical exe vs original. Writes rounds/datascan.tsv."""
import os, sys, re, json, bisect, collections, struct
from pathlib import Path
import pefile, capstone
from capstone.x86 import X86_OP_MEM, X86_OP_IMM
H = Path(__file__).resolve().parent; R = H.parents[2]
filt = sys.argv[1] if len(sys.argv) > 1 else ''
nm = os.environ.get('DS_GATE') or open(H / 'canonical.gate').read().split()[1]  # 12-07: DS_GATE=playsoloN to scan another gate (writes rounds/datascan-<gate>.tsv)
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
        va = int(m[2], 16); names[va].append((m[1], m[4]))
        if m[3] == 'f': starts.add(va)
for va, es in names.items():  # 12-13 (owner B): a vtable/vbtable name beats an alias at the same VA; name and obj come from the same map entry
    es.sort(key=lambda e: not e[0].startswith(('??_7', '??_8'))); objof[va] = es[0][1]; names[va] = [e[0] for e in es]
st = sorted(starts); allva = sorted(names)
BIG = bytes.fromhex('c7a1bad1dbaa1b4ba53ad05e9e3a1c45')
def coffsizes(d):  # {symbol: size} for symbols in data sections: COMDAT sole symbol = raw size, else gap to next symbol in the section / section end (12-07)
    if d[:4] == b'\0\0\xff\xff' and d[12:28] == BIG: nsec, ptr, n = struct.unpack_from('<III', d, 44); sh, esz, fmt = 56, 20, '<i'
    else: nsec, = struct.unpack_from('<H', d, 2); ptr, n = struct.unpack_from('<II', d, 8); sh, esz, fmt = 20 + struct.unpack_from('<H', d, 16)[0], 18, '<h'
    secs = {i + 1: struct.unpack_from('<IIIII', d, sh + 40 * i + 8)[0:5:2][:2] + (struct.unpack_from('<I', d, sh + 40 * i + 36)[0],) for i in range(nsec)}  # vsize, rawsize, chars
    strt = ptr + n * esz; syms = collections.defaultdict(list); k = 0
    while k < n:
        e = ptr + k * esz; nm = d[e:e + 8]
        if nm[:4] == b'\0\0\0\0': o = struct.unpack_from('<I', nm, 4)[0]; nm = d[strt + o:d.index(b'\0', strt + o)]
        else: nm = nm.rstrip(b'\0')
        v, sec = struct.unpack_from('<I', d, e + 8)[0], struct.unpack_from(fmt, d, e + 12)[0]; cls = d[e + esz - 2]
        if sec in secs and cls in (2, 3) and not nm.startswith(b'.') and secs[sec][2] & 0xc0 and not secs[sec][2] & 0x20: syms[sec].append((v, nm.decode(errors='replace')))
        k += 1 + d[e + esz - 1]
    out = {}
    for sec, l in syms.items():
        vs, rs, ch = secs[sec]; end = rs or vs; l.sort()
        for i, (v, nm) in enumerate(l):
            nx = next((x for x, _ in l[i + 1:] if x > v), end)
            out.setdefault(nm, (rs - v if ch & 0x1000 and len(l) == 1 and rs else max(0, nx - v)))  # 12-07: minus the symbol offset (vtable COMDAT: COL ptr at +0, ??_7 at +4)
    return out
def objsizes():  # {(map obj name, symbol): size}; cached by path+mtime in out/one-build/datascan-coff.json
    cp = R / 'out/one-build/datascan-coff.json'
    try: cache = json.load(open(cp))
    except Exception: cache = {}
    new = {}; res = {}
    g_ = os.environ.get('DS_GATE', '')  # 12-16: a srcgate build caps sizes from its OWN objects, not canonical's (layout obj names differ)
    rsp = R / 'out/one-build/srcgate' / g_[8:] / 'srcgate.rsp' if g_.startswith('srcgate-') else H / 'canonical.rsp'
    for l in open(rsp if rsp.exists() else H / 'canonical.rsp', encoding='utf-8', errors='replace'):
        o = l.strip().strip('"')
        if not o.lower().endswith(('.obj', '.lib')) or o.startswith('/'): continue
        try: mt = Path(o).stat().st_mtime
        except OSError: continue
        c = cache.get(o)
        if not c or c[0] != mt:
            d = open(o, 'rb').read(); m = {}
            try:
                if o.lower().endswith('.obj'): m[Path(o).name] = coffsizes(d)
                elif d[:8] == b'!<arch>\n':  # lib members, map name = LIBSTEM:member
                    p = 8; ln = b''
                    while p + 60 <= len(d):
                        nm = d[p:p + 16].decode().strip(); sz = int(d[p + 48:p + 58]); b = d[p + 60:p + 60 + sz]
                        if nm == '//': ln = b
                        elif nm.startswith('/') and nm[1:].isdigit(): nm = ln[int(nm[1:]):].split(b'\0')[0].decode().replace('\\', '/').rsplit('/', 1)[-1]
                        else: nm = nm.rstrip('/')
                        if nm and not nm.startswith('/') and b[:2] in (b'\x4c\x01', b'\0\0'): m[Path(o).stem + ':' + nm] = coffsizes(b)
                        p += 60 + sz + sz % 2
            except Exception: pass
            c = new[o] = [mt, m]
        else: new[o] = c
        for k, v in c[1].items(): res.update({(k, n): z for n, z in v.items()})
    json.dump(new, open(cp, 'w'))
    return res
CSZ = objsizes()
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
def absops(i, base, size, rel=None, im=None):
    """absolute operands; with rel/im (base-relocation set + image) only operands held by a relocated dword inside the instruction
    (12-20: RGB immediates such as 0x808080 next to a relocated displacement are not pointers)"""
    r = []
    if rel is not None:
        held = {struct.unpack_from('<I', im, a - base)[0] for a in range(i.address, i.address + i.size - 3) if a in rel}
    for o in i.operands:
        if o.type == X86_OP_MEM and o.mem.base == 0 and o.mem.index == 0 and base <= o.mem.disp < base + size:
            if rel is None or o.mem.disp in held: r.append(o.mem.disp)
        elif o.type == X86_OP_IMM and base + 0x100000 <= o.imm < base + size and i.mnemonic in ('push', 'mov'):
            if rel is None or o.imm in held: r.append(o.imm)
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
        # 12-20: an operand is a pointer only if its own bytes carry a base relocation in both exes (RGB immediates such as
        # XTP's 0x947c7c voted keyodf); a ref past the symbol's COFF size points at unnamed static data, not at the symbol
        for p, q in zip(absops(x, obase, osz, orel, ob), absops(y, gbase, gsz, grel, gb)):
            if p in OI or q in GI or p < 0x410000 or q < 0x402000: continue
            sy = symof(p)
            if sy and p - sy[0] >= (CSZ.get((objof.get(sy[0], ''), names[sy[0]][0])) or 1 << 30): continue
            if sy: votes[sy[0]][q - (p - sy[0])] += 1
vmap = {}; conflict = set()
for s, c in votes.items():
    t = c.most_common(2)
    if len(t) > 1 and t[0][1] < 2 * t[1][1]: conflict.add(s)
    vmap[s] = t[0][0]
def expect(t):  # our pointer target -> expected original VA or None
    if t in names and t in starts:
        c = {a for n in names[t] if n in by_name for a in by_name[n]} | {int(m[1], 16) for n in names[t] for m in [re.search(r'func_([0-9a-f]{8})', n)] if m}
        return c or None  # set of acceptable orig addrs
    sy = symof(t)
    if sy and sy[0] in vmap and sy[0] not in conflict: return {vmap[sy[0]] + t - sy[0]}
BD = {}
R0Q = {}
GIX = {}
PT = {}
def equiv(da, db):  # 12-07: our pointer target da proven equivalent to original target db (registry/vote map, folded body, GUID content, or R0 name content)
    ex = expect(da)
    if ex is not None: return db in ex or samebody(da, db) or sameguid(da, db)
    if not R0Q:
        lo, hi = [(l, h) for l, h, n in gsec if n == '.data'][0]; seg = gb[lo - gbase:hi - gbase]
        for a_ in names:
            if names[a_][0].startswith('??_R0') and secof(osec, a_) == '.data':
                blob = ob[a_ - obase + 8:ob.find(b'\x00', a_ - obase + 8) + 1]; k = seg.find(blob)
                if k >= 8 and seg.find(blob, k + 1) < 0: R0Q[a_] = lo + k - 8
        R0Q[0] = 0
    return R0Q.get(da) == db or sameguid(da, db) or samepointee(da, db)
def sameguid(da, db):  # 12-07: pointer to a GUID/IID: the 16 bytes at both targets are equal (12-17: no name requirement; 16 equal bytes is proof enough)
    try: return bool(secof(gsec, db)) and ob[da - obase:da - obase + 16] == gb[db - gbase:db - gbase + 16]
    except Exception: return False
def bss_zero(va, b=None, base=None):  # 12-17: pointer to a zeroed BSS object (dynamic-init node): its address cannot be verified statically
    try: return va and not any((b or gb)[va - (base if base is not None else gbase):va - (base if base is not None else gbase) + 16])
    except Exception: return False
def samecreate(da, db):  # 12-17: XTP CRuntimeClass CreateObject fields may point at a sibling class's ICF twin: accept identical bodies ignoring immediates
    if not (names.get(da, ['?'])[0].startswith('?CreateObject@') and (reg.get('%08x' % db, {}) or {}).get('name', '').startswith('?CreateObject@')): return False
    if da not in starts: return False
    try:
        if not BD:
            sv = sys.argv; sys.argv = [sv[0], str(exe), str(mp), '^$']; g = {'__file__': str(H / 'bodydiff_check.py')}
            exec(open(H / 'bodydiff_check.py').read().split('rows = []')[0], g); sys.argv = sv; BD.update(g)
        e = lambda arr, a: arr[bisect.bisect_right(arr, a)]
        na = BD['norm'](BD['ob'], BD['obase'], da, e(BD['st'], da)); nb = BD['norm'](BD['gb'], BD['gbase'], db, e(BD['codes'], db))
        mask = lambda xs: [re.sub(r'0x[0-9a-f]{5,8}\b', 'ADDR', x) for x in xs]
        return mask(na) == mask(nb)
    except Exception: return False
def samepointee(da, db):  # 12-17: pointer statics (chatPromptText, sep strings): both targets hold equal content
    try:
        a_ = ob[da - obase:ob.find(b'\x00', da - obase)]; b_ = gb[db - gbase:gb.find(b'\x00', db - gbase)]
        if len(a_) >= 4 and a_ == b_: return True
        return ob[da - obase:da - obase + 16] == gb[db - gbase:db - gbase + 16] and any(ob[da - obase:da - obase + 16])
    except Exception: return False
def samecatch(da, db):  # 12-28: __CTA arrays: same count, and each entry catches the same type at the same place (the copy constructors are compared by the __CT rows)
    try:
        n = struct.unpack_from('<I', ob, da - obase)[0]
        if not 0 < n < 16 or struct.unpack_from('<I', gb, db - gbase)[0] != n: return False
        for i in range(1, n + 1):
            x, y = (struct.unpack_from('<7I', b, struct.unpack_from('<I', b, d - s + 4 * i)[0] - s) for b, s, d in ((ob, obase, da), (gb, gbase, db)))
            tx, ty = (b[v - s + 8:b.index(b'\0', v - s + 8)] for b, s, v in ((ob, obase, x[1]), (gb, gbase, y[1])))
            if tx != ty or not tx.startswith((b'.?A', b'.P')) or (x[0], x[2:6]) != (y[0], y[2:6]): return False
        return True
    except Exception: return False
def samebody(da, db):  # 12-07: ICF/fold choice: our target's body equals the original body at db (bodydiff normalization, as exactof.py)
    if da not in starts: return False
    if not BD:
        sv = sys.argv; sys.argv = [sv[0], str(exe), str(mp), '^$']; g = {'__file__': str(H / 'bodydiff_check.py')}
        exec(open(H / 'bodydiff_check.py').read().split('rows = []')[0], g); sys.argv = sv; BD.update(g)
    e = lambda arr, a: arr[bisect.bisect_right(arr, a)]
    try: return BD['norm'](BD['gb'], BD['gbase'], db, e(BD['codes'], db)) == BD['norm'](BD['ob'], BD['obase'], da, e(BD['st'], da))
    except Exception: return False
def rttikeys(b, base, rel, secs):  # 12-07: {vtable va: (type name, offset, cd offset)} from the COL pointer just before each vtable
    out = {}
    for r in rel:
        if secof(secs, r) != '.rdata': continue
        c = struct.unpack_from('<I', b, r - base)[0]
        if secof(secs, c) != '.rdata': continue
        try:
            sig, off, cdo, td = struct.unpack_from('<IIII', b, c - base)
            if sig or secof(secs, td) != '.data' or b[td - base + 8:td - base + 11] != b'.?A': continue
            out[r + 4] = (b[td - base + 8:b.find(b'\x00', td - base + 8)], off, cdo)
        except struct.error: pass
    return out
ok_, gk_ = rttikeys(ob, obase, orel, osec), rttikeys(gb, gbase, grel, gsec)
gi_ = collections.Counter(gk_.values()); gby = {k: v for v, k in gk_.items() if gi_[k] == 1}
for va, k in ok_.items():  # RTTI pairing overrides votes (votes rotated same-shape vtables across classes)
    if va in names and k in gby: vmap[va] = gby[k]; conflict.discard(va); votes.setdefault(va, collections.Counter())[gby[k]] += 1
def dw(b, base, va): return struct.unpack_from('<I', b, va - base)[0]
def rpair(o, g):  # pair one of our RTTI/data symbols with the original address (only symbol starts, first pairing wins)
    if o in names and o not in RP: RP[o] = g; vmap[o] = g; conflict.discard(o); votes.setdefault(o, collections.Counter())[g] += 1; return True
RP = {}; R2N = {}
for va in list(ok_):  # 12-07: walk the RTTI graph from each RTTI-paired vtable: COL -> R0 / R3 -> R2 -> R1 -> R0, R3
    if vmap.get(va) is None or va not in names or vmap[va] - 4 not in grel: continue
    try:
        co, cg = dw(ob, obase, va - 4), dw(gb, gbase, vmap[va] - 4)
        if not rpair(co, cg) and RP.get(co) != cg: continue
        rpair(dw(ob, obase, co + 12), dw(gb, gbase, cg + 12)); ho, hg = dw(ob, obase, co + 16), dw(gb, gbase, cg + 16)
        rpair(ho, hg); n_ = dw(ob, obase, ho + 8)
        if n_ != dw(gb, gbase, hg + 8) or n_ > 64: continue
        ao, ag = dw(ob, obase, ho + 12), dw(gb, gbase, hg + 12); rpair(ao, ag); R2N[ao] = 4 * n_
        for i in range(n_):
            bo, bg = dw(ob, obase, ao + 4 * i), dw(gb, gbase, ag + 4 * i); rpair(bo, bg)
            rpair(dw(ob, obase, bo), dw(gb, gbase, bg)); rpair(dw(ob, obase, bo + 24), dw(gb, gbase, bg + 24))
    except struct.error: pass
for s in list(names):  # 12-07: pointers inside an already-paired record pair the pointee (vote noise paired bss 1-byte AFX_CLASSINIT objects / entry counts wrongly)
    if s in conflict or s not in vmap: continue
    n0, q = names[s][0], vmap[s]
    try:
        if n0.startswith('?class') and n0[-20:-1] == '@@2UCRuntimeClass@@' and s + 0x18 in orel and q + 0x18 in grel:
            t_ = dw(ob, obase, s + 0x18)
            if names.get(t_, ['?'])[0].startswith('?_init_'): rpair(t_, dw(gb, gbase, q + 0x18))
        elif n0.startswith('?eventsinkMap@') and s + 8 in orel and q + 8 in grel:
            t_ = dw(ob, obase, s + 8)
            if names.get(t_, ['?'])[0].startswith('?_eventsinkEntryCount'): rpair(t_, dw(gb, gbase, q + 8))
    except struct.error: pass
def ehrecords(b, base, rel, secs):  # 12-17: {va: (R0 decorated name, sizeOrOffset)} for CatchableType records (relocs at +4 pType and +0x18 copy fn)
    out = {}
    try: lo, hi = [(l, h) for l, h, n in secs if n == '.rdata'][0]
    except IndexError: return out
    for va in range(lo, hi - 0x1c, 4):
        if va + 4 in rel and va + 0x18 in rel:
            pt = dw(b, base, va + 4)
            if b[pt - base + 8:pt - base + 9] != b'.' or dw(b, base, pt + 4): continue  # any decorated type name (.?A class, .P pointer, .U struct)
            out[va] = (b[pt - base + 8:b.find(b'\x00', pt - base + 8)], dw(b, base, va + 0xc))
    return out
def r0records(b, base, secs):  # 12-17: {decorated name: [va]} TypeDescriptor records (vptr, spare 0, name at +8)
    out = collections.defaultdict(list)
    for sec in ('.data', '.rdata'):
        try: lo, hi = [(l, h) for l, h, n in secs if n == sec][0]
        except IndexError: continue
        for va in range(lo, hi - 0xc, 4):
            if b[va - base + 8:va - base + 11] == b'.?A' and dw(b, base, va + 4) == 0:
                out[b[va - base + 8:b.find(b'\x00', va - base + 8)]].append(va)
    return out
# 12-17: pair EH/RTTI records by TYPE IDENTITY, not by votes: ehhandler funclets reference unwind tables, not these records,
# so their abs-operand votes land on neighbours (a __CT pair was proven to point at the record AFTER the true one).
def assign(o, g):  # type identity overrides an earlier vote/graph pairing
    if o % 4 == 0 and g % 4 and not names.get(o, ['??_C@'])[0].startswith('??_C@'): return  # 12-23: aligned data has no odd-address original
    if o in names: RP[o] = g; vmap[o] = g; conflict.discard(o); votes.setdefault(o, collections.Counter())[g] += 1
g0 = r0records(gb, gbase, gsec)
for nm_, l in r0records(ob, obase, osec).items():
    if len(l) == 1 and len(g0.get(nm_, [])) == 1: assign(l[0], g0[nm_][0])
def content_ok(s, t):  # 12-17: a vote pairs a symbol with a target only when the target really holds that record (name/bytes), not a neighbour
    try:
        n0 = names[s][0]
        if n0.startswith('??_R0') or r0_like(s): return ob[s - obase + 8:ob.find(b'\x00', s - obase + 8)] == gb[t - gbase + 8:gb.find(b'\x00', t - gbase + 8)]
        if n0.startswith('__CT'):
            po, pg = dw(ob, obase, s + 4), dw(gb, gbase, t + 4)
            return ob[po - obase + 8:ob.find(b'\x00', po - obase + 8)] == gb[pg - gbase + 8:gb.find(b'\x00', pg - gbase + 8)]
        if n0.startswith('??_C@'):
            so = ob[s - obase:ob.find(b'\x00', s - obase)]; sg = gb[t - gbase:gb.find(b'\x00', t - gbase)]
            return so == sg or so.startswith(sg) or sg.startswith(so)
        if n0.startswith('__real@'): return ob[s - obase:s - obase + len(n0[7:]) // 2] == gb[t - gbase:t - gbase + len(n0[7:]) // 2]
        if n0.startswith('?class') and '2UCRuntimeClass@@' in n0:  # CRuntimeClass: name pointer's pointee + object size
            po, pt = dw(ob, obase, s), dw(gb, gbase, t)
            no, nt = ob[po - obase:ob.find(b'\x00', po - obase)], gb[pt - gbase:gb.find(b'\x00', pt - gbase)]
            return no == nt and dw(ob, obase, s + 4) == dw(gb, gbase, t + 4)
        if n0.startswith('?eventsinkMap@'):  # all-pointer record: every one of our pointer slots must be a pointer slot there
            run = 0
            while run < 0x100 and s + run in orel: run += 4
            return run >= 8 and all(t + o in grel for o in range(0, run, 4))
        sz = CSZ.get((objof.get(s, ''), n0))  # 12-17: plain data with no relocations must match byte for byte
        if sz and s not in orel: return ob[s - obase:s - obase + sz] == gb[t - gbase:t - gbase + sz]
    except Exception: return True
    return True
def r0_like(s):
    try: return ob[s - obase + 8:s - obase + 11] == b'.?A'
    except Exception: return False
def _guardkey(nm):  # shared 'fn@class@@SAAB' prefix of a function-local static and its guard variable
    i = nm.find('?1??')
    if i < 0: return None
    nm = nm[i + 4:]; j = nm.find('@@SA')
    return nm[:j + 6] if j >= 0 else None
_stby = {_guardkey(names[va][0]): va for va in sorted(vmap, key=lambda x: x not in RP) if names[va][0].startswith('?v@?1??') and va not in conflict}  # identity pairings first
for s in sorted(names):  # 12-17: a guard variable lives at a fixed delta from its static: pair it where the static is paired
    if names[s][0].startswith('??_B?1??'):
        st_ = _stby.get(_guardkey(names[s][0]))
        if st_ is not None: assign(s, vmap[st_] + (s - st_))
used0 = set(vmap.values())
for nm_, l in sorted(r0records(ob, obase, osec).items()):  # 12-18: duplicates: rescue only records whose current mapping does not hold their name
    for o in sorted(l):
        if o in RP: continue
        t = vmap.get(o)
        if t and content_ok(o, t): continue
        cand = [x for x in g0.get(nm_, []) if x not in used0]
        if len(cand) == 1: assign(o, cand[0]); used0.add(cand[0])
def ctx_ok(s, t, n=48):  # 12-17: identical strings: the bytes after the terminator differ per occurrence and disambiguate
    try:
        i = ob.find(b'\x00', s - obase) - (s - obase) + 1; j = gb.find(b'\x00', t - gbase) - (t - gbase) + 1
        return i == j and ob[s - obase + i:s - obase + i + n] == gb[t - gbase + j:t - gbase + j + n]
    except Exception: return False
for s in sorted(names):  # 12-17: CRuntimeClass records pair by (class name, size, schema, reloc pattern, BSS init target) — every field verified, else no assignment
    if '2UCRuntimeClass@@' not in names[s][0] or s not in orel: continue
    try:
        nm_o = ob[dw(ob, obase, s) - obase:ob.find(b'\x00', dw(ob, obase, s) - obase)]
        cands = []
        for lo2, hi2, n2 in gsec:
            for p in range(lo2, hi2 - 0x1c, 4):
                if p not in grel: continue
                try:
                    if gb[dw(gb, gbase, p) - gbase:gb.find(b'\x00', dw(gb, gbase, p) - gbase)] != nm_o: continue
                except Exception: continue
                if dw(gb, gbase, p + 4) != dw(ob, obase, s + 4) or dw(gb, gbase, p + 8) != dw(ob, obase, s + 8): continue
                if dw(gb, gbase, p + 0x14) != dw(ob, obase, s + 0x14): continue
                if [o for o in range(0, 0x1c, 4) if s + o in orel] != [o for o in range(0, 0x1c, 4) if p + o in grel]: continue
                if s + 0x18 in orel and not (bss_zero(dw(ob, obase, s + 0x18), ob, obase) and bss_zero(dw(gb, gbase, p + 0x18))): continue
                cands.append(p)
        if len(cands) == 1: assign(s, cands[0])
    except Exception: continue
for s in list(conflict):  # 12-17: split votes: accept the one candidate whose target content really matches (still ambiguous if several do)
    c = votes.get(s)
    if not c: continue
    keep = [t for t in c if content_ok(s, t)]
    if len(keep) > 1:
        ck = [t for t in keep if ctx_ok(s, t)]
        if ck: keep = ck
    if len(keep) > 1:  # 12-17: several original occurrences with identical bytes: interchangeable, take the lowest
        try:
            if len({gb[t - gbase:t - gbase + 8] for t in keep}) == 1: keep = keep[:1]
        except Exception: pass
    if len(keep) == 1: assign(s, keep[0])
def r3key(b, base, r3):  # 12-18: class-hierarchy descriptor -> tuple of base-class type names (R3 -> R2 -> R1 -> R0)
    try:
        n = dw(b, base, r3 + 8); r2 = dw(b, base, r3 + 12)
        if n > 64: return None
        return tuple(b[dw(b, base, dw(b, base, r2 + 4 * i)) - base + 8:b.find(b'\x00', dw(b, base, dw(b, base, r2 + 4 * i)) - base + 8)] for i in range(n))
    except Exception:
        return None
if gsec:
    gcol = set()
    for r in grel:
        if secof(gsec, r) != '.rdata': continue
        try:
            c = dw(gb, gbase, r)
            sig, off, cdo, td = struct.unpack_from('<IIII', gb, c - gbase)
            if sig or secof(gsec, td) != '.data': continue
            gcol.add(c)
        except Exception: pass
    gr3 = collections.defaultdict(list)
    for c in gcol:
        r3 = dw(gb, gbase, c + 0x10)
        k = r3key(gb, gbase, r3)
        if k: gr3[k].append(r3)
    used3 = set(RP.values())
    for s in sorted(names):
        if names[s][0].startswith('??_R3'):
            k = r3key(ob, obase, s)
            l = [x for x in gr3.get(k, []) if x not in used3] if k else []
            if l: assign(s, l[0]); used3.add(l[0])
for s in sorted(names):  # 12-17: late re-derivation: the entry count is exactly what its map's +8 slot points at
    if names[s][0].startswith('?eventsinkMap@') and s in vmap and s + 8 in orel and vmap[s] + 8 in grel:
        t_ = dw(ob, obase, s + 8)
        if names.get(t_, ['?'])[0].startswith('?_eventsinkEntryCount'):
            assign(t_, dw(gb, gbase, vmap[s] + 8))
oct_, gct_ = ehrecords(ob, obase, orel, osec), ehrecords(gb, gbase, grel, gsec)
gctby = collections.defaultdict(list); used = set()
for va, k in sorted(gct_.items()): gctby[k].append(va)
for va, k in sorted(oct_.items()):  # several identical-named original records: give each of ours a distinct one (content-checked)
    l = [x for x in gctby.get(k, []) if x not in used]
    if l:
        l.sort(key=lambda x: 0 if ob[va - obase + 4:va - obase + 0x18] == gb[x - gbase + 4:x - gbase + 0x18] else 1)
        assign(va, l[0]); used.add(l[0])
gct2 = collections.defaultdict(list)  # 12-17: any CatchableType-shaped record (no copy-fn reloc requirement): key = (R0 name, properties, sizeOrOffset)
try: lo, hi = [(l, h) for l, h, n in gsec if n == '.rdata'][0]
except IndexError: lo = hi = 0
for p in range(lo, hi - 0x1c, 4):
    if p + 4 in grel:
        pt = dw(gb, gbase, p + 4)
        if gb[pt - gbase + 8:pt - gbase + 9] == b'.' and not dw(gb, gbase, pt + 4):
            gct2[(gb[pt - gbase + 8:gb.find(b'\x00', pt - gbase + 8)], dw(gb, gbase, p), dw(gb, gbase, p + 8), dw(gb, gbase, p + 0xc), dw(gb, gbase, p + 0x10), dw(gb, gbase, p + 0x14))].append(p)
used2 = set(used)
for s in sorted(names):
    if names[s][0].startswith('__CT??_R0'):
        pt = dw(ob, obase, s + 4)
        if ob[pt - obase + 8:pt - obase + 9] == b'.' and not dw(ob, obase, pt + 4):
            l = [x for x in gct2.get((ob[pt - obase + 8:ob.find(b'\x00', pt - obase + 8)], dw(ob, obase, s), dw(ob, obase, s + 8), dw(ob, obase, s + 0xc), dw(ob, obase, s + 0x10), dw(ob, obase, s + 0x14)), []) if x not in used2]
            if l: assign(s, l[0]); used2.add(l[0])  # identical-named originals: interchangeable, take a distinct one
try: lo, hi = [(l, h) for l, h, n in gsec if n == '.rdata'][0]
except IndexError: lo = hi = 0
def ctaseq(b, base, ct, va):  # CatchableTypeArray: [count][__CT ptr...] -> member type-name sequence
    n = dw(b, base, va)
    if n > 64: return None
    out = []
    for i in range(n):
        e = dw(b, base, va + 4 + 4 * i)
        if e not in ct: return None
        out.append(ct[e][0])
    return tuple(out)
gcta = collections.defaultdict(list)
if hi:
    for p in range(lo, hi - 4, 4):
        if p + 4 in grel:
            q = ctaseq(gb, gbase, gct_, p)
            if q: gcta[q].append(p)
usedc = set()
for s in sorted(names):
    if names[s][0].startswith('__CTA'):
        q = ctaseq(ob, obase, oct_, s)
        l = [x for x in gcta.get(q, []) if x not in usedc] if q else []
        if l: assign(s, l[0]); usedc.add(l[0])
gti = collections.defaultdict(list)
for p in range(lo, hi - 0x10, 4):
    if p + 0xc in grel:
        c = dw(gb, gbase, p + 0xc)
        for q, l in gcta.items():
            if c in l: gti[q].append(p); break
usedt = set()
for s in sorted(names):
    if names[s][0].startswith('__TI'):
        q = ctaseq(ob, obase, oct_, dw(ob, obase, s + 0xc))  # 12-28: our record's types (was: our address looked up among the original's addresses)
        l = [x for x in gti.get(q, []) if x not in usedt] if q else []
        if l: assign(s, l[0]); usedt.add(l[0])
qc = collections.Counter(vmap[s] for s in vmap if s not in conflict and content_ok(s, vmap[s]))
for t_ in sorted(qc):  # 12-17: identical records are interchangeable: when several of ours map to one target, give each a distinct original occurrence in its own section (only if enough exist)
    if qc[t_] < 2: continue
    cl = sorted(s for s in vmap if vmap[s] == t_ and s not in conflict and content_ok(s, t_))
    if len(cl) < 2: continue
    b0 = ob[cl[0] - obase:cl[0] - obase + 16]
    if any(ob[s - obase:s - obase + 16] != b0 for s in cl[1:]): continue
    blob = ob[cl[0] - obase:ob.find(b'\x00', cl[0] - obase) + 1]
    occs = collections.defaultdict(list)
    for lo2, hi2, n2 in gsec:
        seg = gb[lo2 - gbase:hi2 - gbase]; k = seg.find(blob)
        while k >= 0: occs[n2].append(lo2 + k); k = seg.find(blob, k + 1)
    used2 = set()
    for s in cl:
        if s in RP: continue  # a stronger identity rule already paired it
        l = [x for x in occs.get(secof(osec, s), []) if x not in used2]
        if not l: break
        assign(s, l[0]); used2.add(l[0])
rows = []; tot = collections.defaultdict(lambda: collections.Counter()); bad = collections.Counter()
for s in sorted(names):
    sec = secof(osec, s)
    if sec not in ('.rdata', '.data') or s in OI: continue
    if filt and filt not in objof.get(s, ''): continue
    end = min(symof(s)[1], [h for l, h, n in osec if l <= s < h][0]); size = end - s
    if size <= 0 or names[s][0] in ('___rtc_izz', '___rtc_tzz'): continue  # 12-07: RTC section start/end markers carry no data
    n0 = names[s][0]; ob0 = s - obase
    r0 = n0.startswith('??_R0') or ob[ob0 + 8:ob0 + 11] == b'.?A'  # 12-07: type descriptor, also when its symbol is a label (expected_type)
    cz = CSZ.get((objof.get(s, ''), n0))
    if cz: size = min(size, cz)
    if s in R2N: size = min(size, R2N[s])  # 12-07: base class array length from its ??_R3
    if not n0.startswith('??_R'):  # 12-07: a COL pointer always starts the next vtable's prefix
        for w in range(4, size, 4):
            if s + w in orel and names.get(struct.unpack_from('<I', ob, ob0 + w)[0], ['?'])[0].startswith('??_R4'): size = w; break
    if n0.startswith('??_C@_0'): size = min(size, ob.find(b'\0', ob0) - ob0 + 1)
    elif n0.startswith('??_C@_1'):
        w = ob0
        while ob[w:w + 2] != b'\0\0': w += 2
        size = min(size, w + 2 - ob0)
    elif r0: size = min(size, 8 + ob.find(b'\x00', ob0 + 8) - ob0 - 8 + 1)
    elif n0.startswith(('??_7', '??_S')):  # vtable (12-07: ??_S local vftable too): leading run of reloc dwords, up to the next vtable's COL pointer (12-07)
        w = 0
        while w + 4 <= size and s + w in orel and secof(osec, struct.unpack_from('<I', ob, ob0 + w)[0]) == '.text' and not names.get(struct.unpack_from('<I', ob, ob0 + w)[0], ['?'])[0].startswith(('??_R4', '?GetThisMessageMap@', '?GetThisEventSinkMap@')): w += 4  # slots point into .text; stop at the next COL / AFX map getter
        size = min(size, w) if w else size
    elif n0.startswith(('_IID_', '__GUID_', '_CLSID_')): size = min(size, 16)
    elif n0.startswith(('___rtc_', '___xi_', '___xc_', '___xp_', '___xt_')): size = min(size, 4)
    elif re.search(r'@@[0-3][MNHIJK][AB]$', n0): size = min(size, 8 if re.search(r'@@[0-3]N[AB]$', n0) else 4)  # 12-07: scalar static (float/double/int): gap to the next symbol over-sized scaleValue (16 B)
    elif n0.endswith('QBDB') and not n0.endswith('QBQBDB') and ob0 < len(ob): size = min(size, ob.find(b'\x00', ob0) - ob0 + 1)  # 12-17: const char array: string length, not the gap to the next symbol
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
    elif s not in RP and s not in conflict and qc.get(vmap[s], 0) > 1 and not secof(gsec, vmap[s]): status, q = 'unmapped orig-out-of-raw', vmap[s]  # 12-23: uninitialised in the original: nothing to compare
    elif s in conflict or (s not in RP and qc.get(vmap[s], 0) > 1): status, q = 'conflicting-mapping', vmap[s]  # 12-17: a proven identity pairing is not a duplicate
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
                    if o and n0.startswith(('??_7', '??_S')) and b_ not in grel and db == 0: break  # 12-07: original vtable ends (zero pad); ours runs into a neighbour
                    if (a_ in orel) != (b_ in grel): status = 'reloc-differ at +%x' % o
                    else:
                        ex = expect(da)
                        if ex is not None and db not in ex and not samebody(da, db) and not sameguid(da, db) and not samepointee(da, db) and not samecreate(da, db) and not samecatch(da, db) and not (bss_zero(da, ob, obase) and bss_zero(db)): status = 'reloc-differ at +%x' % o
                        elif ex is None and status == 'exact': unv += 1
                    continue
                if o % 4 and (a_ - o % 4 in orel): continue
                if ob[a_ - obase] != gb[b_ - gbase]: status = 'bytes-differ +%x' % o
    if (status.startswith(('bytes-differ', 'reloc-differ')) or status == 'unmapped' or (status == 'conflicting-mapping' and qc.get(vmap[s], 0) == 1)) and (size >= 8 or n0.startswith('??_C@')) and not any(s + w in orel for w in range(0, size, 4)):  # 12-07: vote pairing landed on a neighbour; content (no relocs) unique in the same original section (12-17: also split-vote rows, not duplicates)
        lo, hi = [(l, h) for l, h, n in gsec if n == sec][0]; blob = ob[s - obase:s - obase + size]; seg = gb[lo - gbase:hi - gbase]; k = seg.find(blob)
        if k >= 0 and seg.find(blob, k + 1) < 0: status, q = 'exact-moved', lo + k
    if (status.startswith(('bytes-differ', 'reloc-differ')) or status == 'unmapped') and r0 and size > 9:  # type descriptor: vptr reloc +0, spare +4, unique decorated name +8
        lo, hi = [(l, h) for l, h, n in gsec if n == sec][0]; blob = ob[s - obase + 8:s - obase + size]; seg = gb[lo - gbase:hi - gbase]; k = seg.find(blob)
        if k >= 8 and seg.find(blob, k + 1) < 0: status, q = 'exact-moved', lo + k - 8
    if status.startswith(('bytes-differ', 'reloc-differ')) and size % 4 == 0 and size <= 1024 and not r0 and any(s + w in orel for w in range(0, size, 4)):  # 12-07: vote pairing landed on a neighbour; find the unique original record with equal bytes, equal reloc layout and every pointer target proven equivalent (12-17: cap 64 -> 1024 for large pointer tables)
        lo, hi = [(l, h) for l, h, n in gsec if n == sec][0]; cand = []
        if sec not in GIX:
            GIX[sec] = collections.defaultdict(list)
            for k in range(lo, hi - 3, 4): GIX[sec][-1 if k in grel else dw(gb, gbase, k)].append(k)
        for k in GIX[sec][-1 if s in orel else dw(ob, obase, s)]:
            for o in range(0, size, 4):
                ra = s + o in orel
                if ra != (k + o in grel) or (not ra and dw(ob, obase, s + o) != dw(gb, gbase, k + o)): break
            else: cand.append(k)
        if len(cand) <= 12:  # many structural matches = all-pointer record (ambiguous); verify targets only for a short list
            cand = [k for k in cand if all(equiv(dw(ob, obase, s + o), dw(gb, gbase, k + o)) for o in range(0, size, 4) if s + o in orel)]
            if len(cand) == 1: status, q = 'exact-moved', cand[0]
    if not status.startswith('exact') and size == 4 and s not in orel:  # 12-17: context fingerprint: the unique surrounding run of plain dwords identifies a constant among neighbours
        lo, hi = [(l, h) for l, h, n in gsec if n == sec][0]
        st, en = s, s + size
        while st - 4 >= lo and st - 4 not in orel: st -= 4
        while en + 4 <= hi and en not in orel: en += 4
        if 8 <= en - st <= 128 and any(dw(ob, obase, x) for x in range(st, en, 4)):
            blob = ob[st - obase:en - obase]; seg = gb[lo - gbase:hi - gbase]; k = seg.find(blob)
            if k >= 0 and seg.find(blob, k + 1) < 0: status, q = 'exact-moved', lo + k + (s - st)
    if not status.startswith('exact') and size == 4 and s in orel:  # 12-17: one-dword pointer static: the unique original pointer whose pointee has the same content
        lo, hi = [(l, h) for l, h, n in gsec if n == sec][0]
        if sec not in PT:
            PT[sec] = collections.defaultdict(list)
            for k in range(lo, hi - 3, 4):
                if k in grel: PT[sec][dw(gb, gbase, k)].append(k)
        pv = dw(ob, obase, s); blob = ob[pv - obase:ob.find(b'\x00', pv - obase)][:32]
        if len(blob) >= 4:
            seg = gb[lo - gbase:hi - gbase]; ks = []; k = seg.find(blob)
            while k >= 0: ks += PT[sec].get(lo + k, []); k = seg.find(blob, k + 1)
            if len(ks) == 1: status, q = 'exact-moved', ks[0]
    if status == 'exact' and unv: status = 'exact-unverified-relocs'
    rows.append((names[s][0][:80], objof.get(s, ''), '%08x' % q if q else '', str(size), status, '%08x' % s))
    k = status.split()[0]; tot[sec][k] += 1
    if k in ('bytes-differ', 'reloc-differ'): bad[objof.get(s, '')] += size
with open(H / ('rounds/datascan-%s.tsv' % nm if os.environ.get('DS_GATE') else 'rounds/datascan.tsv'), 'w', encoding='utf-8') as f:
    for r in rows: f.write('\t'.join(r) + '\n')
print({k: dict(v) for k, v in tot.items()})
print('top objs by differing bytes:', bad.most_common(5))
