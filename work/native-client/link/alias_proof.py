"""alias_proof.py GATE: prove live /alternatename aliases of a gate link hit the function the original exe calls there.
Live = FROM undefined-referenced by a linked obj and defined by none. For each caller (function in an obj referencing FROM) that
calls/jmps rel32 to TO's address and pairs to an original function, decode the original at the same offset: proven if its
target is TO's original address, wrong if not, unproven if unpaired/misaligned. Run from anywhere: python alias_proof.py l6
Writes rounds/alias-proof-GATE.tsv."""
import sys, os, re, json, bisect, collections
from pathlib import Path
import pefile, capstone
H = Path(__file__).resolve().parent; R = H.parents[2]; sys.path.insert(0, str(H))
from alias_audit import coff, ALT
gate = sys.argv[1] if len(sys.argv) > 1 else open(H / 'canonical.gate').read().split()[1]
rsp = R / f'out/one-build/link/{gate}.native-link.rsp'; mp = R / f'out/one-build/run/{gate}.map'; exe = R / f'out/one-build/run/{gate}.exe'
os.chdir(R)
pairs, files, defined, undef, refobjs = {}, [], set(), set(), collections.defaultdict(set)
for ln in open(rsp, encoding='utf-8', errors='replace'):
    ln = ln.strip().strip('"')
    if ln.startswith('/alternatename:'): f, t = ln[15:].split('=', 1); pairs[f] = t
    elif ln and not ln.startswith('/'): files.append(ln)
for p in dict.fromkeys(files):
    if not p.lower().endswith('.obj') or not os.path.isfile(p): continue
    d = open(p, 'rb').read(); de, un = coff(d); defined |= de; undef |= un
    for x in un: refobjs[x].add(os.path.basename(p))
    if p.lower().endswith('_alias.obj'):
        for m in ALT.finditer(d): pairs.setdefault(m.group(1).decode(), m.group(2).decode())
live = {f: t for f, t in pairs.items() if f in undef and f not in defined}
reg = json.load(open(R / 'work/2008-06/identity-registry.json')); by = collections.defaultdict(set); codes = []
for a, v in reg.items():
    if v.get('kind') == 'code': codes.append(int(a, 16))
    if v.get('name') and not v.get('placeholder') and v.get('kind') == 'code': by[v['name']].add(int(a, 16))
codes.sort(); byaddr = {a: n for n, s in by.items() for a in s}
sym, objof, fs = {}, {}, set()
for l in open(mp, errors='ignore'):
    m = re.match(r'\s*(000[0-9]):[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(f?)\s*i?\s*(\S*)', l)
    if not m: continue
    va = int(m[3], 16); sym.setdefault(m[2], va)
    if m[1] == '0001' and m[4] == 'f' and not m[2].startswith('__catch$'): fs.add(va); objof[va] = m[5]
fs = sorted(fs); names_at = collections.defaultdict(list)
for n, a in sym.items(): names_at[a].append(n)
def img(p):
    pe = pefile.PE(str(p), fast_load=True); return pe.get_memory_mapped_image(), pe.OPTIONAL_HEADER.ImageBase
ob, obase = img(exe); gb, gbase = img(R / 'clients/2008-06/Roblox.exe')
cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def dis(im, base, lo, hi):
    out = []
    for i in cs.disasm(bytes(im[lo - base:hi - base]), lo):
        if i.mnemonic == 'int3': break
        out.append(i)
    return out
def tgt(i): return int.from_bytes(i.bytes[1:5], 'little', signed=True) + i.address + 5 if i.bytes[0] in (0xe8, 0xe9) and i.size == 5 else None
fcache = {}
def ourf(s):
    if s not in fcache:
        k = bisect.bisect_right(fs, s); fcache[s] = dis(ob, obase, s, min(fs[k] if k < len(fs) else s + 0x400, s + 0x1500))
    return fcache[s]
def pair(s):
    """our fn start -> orig (addr, ins) candidates"""
    r = []
    for n in names_at[s]:
        for oa in by.get(n, ()):
            j = bisect.bisect_right(codes, oa); oe = min(codes[j] if j < len(codes) else oa + 0x400, oa + 0x1500)
            r.append((oa, dis(gb, gbase, oa, oe)))
    return r
import struct
def sites_of(d, want):
    """(FROM, caller fn name, offset in fn) for REL32 relocs to symbols in want"""
    ns = struct.unpack_from('<H', d, 2)[0]; po, nsym = struct.unpack_from('<II', d, 8); osz = struct.unpack_from('<H', d, 16)[0]
    st = po + 18 * nsym
    def nm(o):
        if d[o:o + 4] == b'\0\0\0\0': q = st + struct.unpack_from('<I', d, o + 4)[0]; return d[q:d.index(b'\0', q)].decode('latin1')
        return d[o:o + 8].split(b'\0')[0].decode('latin1')
    syms, i, fnsec = [], 0, collections.defaultdict(list)
    while i < nsym:
        o = po + 18 * i; v, sec, ty, sc, na = struct.unpack_from('<IhHBB', d, o + 8)
        n = nm(o); syms.append((i, n)); 
        if sec > 0 and ty & 0xf0 == 0x20: fnsec[sec].append((v, n))
        i += 1 + na
    nmof = dict(syms); out = []; sp = 20 + osz
    for k in range(ns):
        so = sp + 40 * k; rp = struct.unpack_from('<I', d, so + 24)[0]; nr = struct.unpack_from('<H', d, so + 32)[0]
        for j in range(nr):
            va, si, ty = struct.unpack_from('<IIH', d, rp + 10 * j)
            if ty != 0x14 or nmof.get(si) not in want: continue
            c = [x for x in fnsec.get(k + 1, ()) if x[0] <= va]
            if c: v, n = max(c); out.append((nmof[si], n, va - v))
    return out
S = collections.defaultdict(set)  # FROM -> {(caller, off)}
for p in dict.fromkeys(files):
    if p.lower().endswith('.obj') and os.path.isfile(p) and any(os.path.basename(p) in refobjs[f] for f in live):
        for f, c, o in sites_of(open(p, 'rb').read(), live): S[f].add((c, o))
codeset = set(codes)
def verdict(oa, oi, off, ordk, ocnt, ncnt, toa, t):
    """orig verdict at fn oa for site at offset off (field at off, opcode off-1) / call ordinal ordk"""
    r = []
    def chk(i):
        ot = tgt(i)
        if ot is None: return 'un'
        if ot in toa or (not toa and byaddr.get(ot) == t): return 'ok'
        if ot in codeset: BAD[:] = [byaddr.get(ot, '%08x' % ot)]; return 'bad'
        return 'un'
    m = [i for i in oi if i.address - oa == off - 1]
    if m: r.append(chk(m[0]))
    ec = [i for i in oi if tgt(i) is not None]
    if ncnt == len(ec) and ordk is not None: r.append(chk(ec[ordk]))
    return 'ok' if 'ok' in r else 'bad' if 'bad' in r else 'un'
BAD = []
rows = []
for f, t in sorted(live.items()):
    ta = sym.get(t); toa = by.get(t, set())
    if ta is None or ta not in fs: rows.append(('data/undef', f, t, '%08x' % (ta or 0), 0, 'TO not a mapped code fn')); continue
    pr = wr = un = nc = 0; note = ''
    for c, off in sorted(S.get(f, ())):
        s = sym.get(c)
        if s is None or s not in fs: continue
        ins = ourf(s); site = [i for i in ins if i.address - s == off - 1 and tgt(i) == ta]
        if not site: continue  # reloc site not an alias call in our exe (e.g. resolved elsewhere)
        nc += 1; cands = pair(s); ec = [i for i in ins if tgt(i) is not None]; ordk = ec.index(site[0])
        if not cands: un += 1; note = note or '%s unpaired' % c; continue
        res = 'un'
        for oa, oi in cands:
            v = verdict(oa, oi, off, ordk, len(ec), len(ec), toa, t)
            if v == 'ok': res = 'ok'; break
            if v == 'bad': res = 'bad'
        if res == 'ok': pr += 1
        elif res == 'bad': wr += 1; note = note or '%s+%x orig->%s' % (c, off, BAD[0] if BAD else '?')
        else: un += 1; note = note or '%s+%x misaligned' % (c, off)
    v = 'wrong' if wr else 'proven' if pr else 'unproven'
    rows.append((v, f, t, '%08x' % ta, nc, '%s proven=%d wrong=%d unproven=%d' % (note, pr, wr, un) if nc else 'no reloc alias sites'))
order = {'wrong': 0, 'unproven': 1, 'data/undef': 2, 'proven': 3}; rows.sort(key=lambda r: order[r[0]])
out = H / f'rounds/alias-proof-{gate}.tsv'
with open(out, 'w', encoding='utf-8') as o:
    o.write('verdict\tfrom\tto\tto_addr_ours\tcallers\tnote\n')
    for r in rows: o.write('\t'.join(map(str, r)) + '\n')
print('live=%d/%d %s -> %s' % (len(live), len(pairs), dict(collections.Counter(r[0] for r in rows)), out))
for r in [r for r in rows if r[0] in ('wrong', 'unproven')][:30]: print('\t'.join(str(x)[:90] for x in r))
assert not live or rows, 'no rows'; assert any(r[0] == 'proven' for r in rows) or not live, 'self-check: no proven alias'
