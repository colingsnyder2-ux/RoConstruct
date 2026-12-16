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
        c = {a for n in names[t] if n in by_name for a in by_name[n]} | {int(m[1], 16) for n in names[t] for m in [re.search(r'func_([0-9a-f]{8})', n)] if m}
        return c or None  # set of acceptable orig addrs
    sy = symof(t)
    if sy and sy[0] in vmap and sy[0] not in conflict: return {vmap[sy[0]] + t - sy[0]}
BD = {}
R0Q = {}
GIX = {}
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
    return R0Q.get(da) == db
def sameguid(da, db):  # 12-07: pointer to a GUID/IID: the 16 bytes at both targets are equal
    if not names.get(da, ['?'])[0].startswith(('__GUID_', '_IID_', '_CLSID_')) or not secof(gsec, db): return False
    return ob[da - obase:da - obase + 16] == gb[db - gbase:db - gbase + 16]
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
qc = collections.Counter(vmap[s] for s in vmap if s not in conflict)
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
                    if o and n0.startswith(('??_7', '??_S')) and b_ not in grel and db == 0: break  # 12-07: original vtable ends (zero pad); ours runs into a neighbour
                    if (a_ in orel) != (b_ in grel): status = 'reloc-differ at +%x' % o
                    else:
                        ex = expect(da)
                        if ex is not None and db not in ex and not samebody(da, db) and not sameguid(da, db): status = 'reloc-differ at +%x' % o
                        elif ex is None and status == 'exact': unv += 1
                    continue
                if o % 4 and (a_ - o % 4 in orel): continue
                if ob[a_ - obase] != gb[b_ - gbase]: status = 'bytes-differ +%x' % o
    if (status.startswith(('bytes-differ', 'reloc-differ')) or status == 'unmapped') and size >= 8 and not any(s + w in orel for w in range(0, size, 4)):  # 12-07: vote pairing landed on a neighbour; content (no relocs) unique in the same original section
        lo, hi = [(l, h) for l, h, n in gsec if n == sec][0]; blob = ob[s - obase:s - obase + size]; seg = gb[lo - gbase:hi - gbase]; k = seg.find(blob)
        if k >= 0 and seg.find(blob, k + 1) < 0: status, q = 'exact-moved', lo + k
    if (status.startswith(('bytes-differ', 'reloc-differ')) or status == 'unmapped') and r0 and size > 9:  # type descriptor: vptr reloc +0, spare +4, unique decorated name +8
        lo, hi = [(l, h) for l, h, n in gsec if n == sec][0]; blob = ob[s - obase + 8:s - obase + size]; seg = gb[lo - gbase:hi - gbase]; k = seg.find(blob)
        if k >= 8 and seg.find(blob, k + 1) < 0: status, q = 'exact-moved', lo + k - 8
    if status.startswith(('bytes-differ', 'reloc-differ')) and size % 4 == 0 and size <= 64 and not r0 and any(s + w in orel for w in range(0, size, 4)):  # 12-07: vote pairing landed on a neighbour; find the unique original record with equal bytes, equal reloc layout and every pointer target proven equivalent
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
    if status == 'exact' and unv: status = 'exact-unverified-relocs'
    rows.append((names[s][0][:80], objof.get(s, ''), '%08x' % q if q else '', str(size), status, '%08x' % s))
    k = status.split()[0]; tot[sec][k] += 1
    if k in ('bytes-differ', 'reloc-differ'): bad[objof.get(s, '')] += size
with open(H / ('rounds/datascan-%s.tsv' % nm if os.environ.get('DS_GATE') else 'rounds/datascan.tsv'), 'w', encoding='utf-8') as f:
    for r in rows: f.write('\t'.join(r) + '\n')
print({k: dict(v) for k, v in tot.items()})
print('top objs by differing bytes:', bad.most_common(5))
