"""objdefs.py RSP -> set of external symbols DEFINED (section>0) by the rsp's objs. Cached per obj mtime in _objdefs.cache.json."""
import os, sys, json, struct
C = os.path.join(os.path.dirname(os.path.abspath(__file__)), '_objdefs.cache.json')
def syms(p, undef=False):
    b = p if isinstance(p, bytes) else open(p, 'rb').read()
    if b[:4] == b'\0\0\xff\xff':  # bigobj
        nsym, ptr, rec, off = struct.unpack_from('<I', b, 48)[0], struct.unpack_from('<I', b, 44)[0], 20, 4
    else:
        ptr, nsym, rec, off = struct.unpack_from('<I', b, 8)[0], struct.unpack_from('<I', b, 12)[0], 18, 2
    st = ptr + nsym * rec; out = []; i = 0
    while i < nsym:
        e = b[ptr + i * rec: ptr + (i + 1) * rec]
        sec = struct.unpack_from('<i' if off == 4 else '<h', e, 12)[0]
        cls = e[12 + off + 2]; aux = e[12 + off + 3]
        if cls == 2 and ((sec == 0 and struct.unpack_from('<I', e, 8)[0] == 0) if undef else sec > 0):
            if e[:4] == b'\0\0\0\0':
                o = st + struct.unpack_from('<I', e, 4)[0]; out.append(b[o:b.index(b'\0', o)].decode('latin1'))
            else: out.append(e[:8].rstrip(b'\0').decode('latin1'))
        i += 1 + aux
    return out
def defined(rsp):
    c = json.load(open(C)) if os.path.exists(C) else {}
    d = set(); ch = 0
    for l in open(rsp):
        p = l.strip().strip('"')
        if not p.lower().endswith('.obj') or not os.path.exists(p): continue
        k = '%s|%d' % (p, os.path.getmtime(p))
        if k not in c: c[k] = syms(p); ch = 1
        d.update(c[k])
    if ch: json.dump(c, open(C, 'w'))
    return d
if __name__ == '__main__':
    d = defined(sys.argv[1]); print(len(d), 'defined')
    for s in sys.argv[2:]: print(s, s in d)

def sections(p):
    """(name, raw bytes) of each section; long names (/n) resolved via string table."""
    b = open(p, 'rb').read(); big = b[:4] == b'\0\0\xff\xff'
    if big: nsec, ptr, nsym, hdr = struct.unpack_from('<I', b, 44)[0], struct.unpack_from('<I', b, 48)[0], struct.unpack_from('<I', b, 52)[0], 56
    else: nsec, ptr, nsym, hdr = struct.unpack_from('<H', b, 2)[0], struct.unpack_from('<I', b, 8)[0], struct.unpack_from('<I', b, 12)[0], 20 + struct.unpack_from('<H', b, 16)[0]
    st = ptr + nsym * (20 if big else 18); out = []
    for i in range(nsec):
        o = hdr + i * 40; n = b[o:o + 8].rstrip(b'\0')
        if n.startswith(b'/'): k = st + int(n[1:]); n = b[k:b.index(b'\0', k)]
        sz, rp = struct.unpack_from('<II', b, o + 16)
        out.append((n.decode('latin1'), b[rp:rp + sz] if rp else b''))
    return out

def symtab(p):
    """(secs, syms): secs = [(name, chars, relptr, nreloc, rawsize)], syms = list indexed by raw symbol slot of
    (name, section, class, type, value) or None for aux slots."""
    b = open(p, 'rb').read(); big = b[:4] == b'\0\0\xff\xff'
    if big: nsec, ptr, nsym, hdr, rec = struct.unpack_from('<I', b, 44)[0], struct.unpack_from('<I', b, 48)[0], struct.unpack_from('<I', b, 52)[0], 56, 20
    else: nsec, ptr, nsym, hdr, rec = struct.unpack_from('<H', b, 2)[0], struct.unpack_from('<I', b, 8)[0], struct.unpack_from('<I', b, 12)[0], 20 + struct.unpack_from('<H', b, 16)[0], 18
    st = ptr + nsym * rec
    def nm(n):
        if n[:4] == b'\0\0\0\0':
            o = st + struct.unpack_from('<I', n, 4)[0]; return b[o:b.index(b'\0', o)].decode('latin1')
        return n.rstrip(b'\0').decode('latin1')
    secs = []
    for i in range(nsec):
        o = hdr + i * 40; n = b[o:o + 8].rstrip(b'\0')
        if n.startswith(b'/'): k = st + int(n[1:]); n = b[k:b.index(b'\0', k)]
        rsz, = struct.unpack_from('<I', b, o + 16); rp, = struct.unpack_from('<I', b, o + 24)
        nr, = struct.unpack_from('<H', b, o + 32); ch, = struct.unpack_from('<I', b, o + 36)
        if ch & 0x01000000 and nr == 0xffff and rp: nr = struct.unpack_from('<I', b, rp)[0]
        secs.append((n.decode('latin1'), ch, rp, nr, rsz))
    out = [None] * nsym; i = 0
    while i < nsym:
        e = b[ptr + i * rec: ptr + (i + 1) * rec]
        val, = struct.unpack_from('<I', e, 8)
        if big: sec, typ, cls, aux = struct.unpack_from('<iH', e, 12) + (e[18], e[19])
        else: sec, typ = struct.unpack_from('<hH', e, 12); cls, aux = e[16], e[17]
        out[i] = (nm(e[:8]), sec, cls, typ, val); i += 1 + aux
    return secs, out, b

def relocs(p):
    """{section_index(1-based): [(offset, symbol name, type)]}"""
    secs, syms, b = symtab(p); r = {}
    for si, (n, ch, rp, nr, rsz) in enumerate(secs, 1):
        L = []
        for k in range(nr):
            off, idx, ty = struct.unpack_from('<IIH', b, rp + k * 10)
            if ch & 0x01000000 and k == 0: continue
            L.append((off, syms[idx][0] if syms[idx] else '?%d' % idx, ty))
        if L: r[si] = L
    return r


def lib_members(path):
    """COFF members (bytes) of a .lib archive; skips linker/longname members and import stubs."""
    b = open(path, 'rb').read(); i = 8; out = []
    while i + 60 <= len(b):
        h = b[i:i + 60]; sz = int(h[48:58]); d = b[i + 60:i + 60 + sz]; i += 60 + sz + (sz & 1)
        if d[:2] == b'\x4c\x01' or (d[:4] == b'\x00\x00\xff\xff' and d[4:6] != b'\x00\x00'): out.append(d)
    return out

def lib_undefs(rsp):
    """Undefined externals referenced by any member of any .lib in the rsp (cached per lib mtime).
    Conservative: a member that is never pulled still counts as a referencer."""
    import re as _re
    cp = os.path.join(os.path.dirname(os.path.abspath(__file__)), '_libundefs.cache.json')
    c = json.load(open(cp)) if os.path.exists(cp) else {}; u = set(); ch = 0
    for l in open(rsp):
        p = l.strip().strip('"')
        if not p.lower().endswith('.lib') or not os.path.exists(p): continue
        k = '%s|%d' % (p, os.path.getmtime(p))
        if k not in c:
            s = set()
            for m in lib_members(p):
                try: s.update(syms(m, True))
                except Exception: pass
            c[k] = sorted(s); ch = 1
        u.update(c[k])
    if ch: json.dump(c, open(cp, 'w'))
    return u


WC = os.path.join(os.path.dirname(os.path.abspath(__file__)), '_weak.cache.json')
def _weak_one(p):
    """{weak external name: default symbol name} of one COFF obj (storage class 105; syms() ignores these)."""
    b = open(p, 'rb').read()
    if b[:4] == b'\0\0\xff\xff': nsym, ptr, rec, off = struct.unpack_from('<I', b, 52)[0], struct.unpack_from('<I', b, 48)[0], 20, 4
    else: ptr, nsym, rec, off = struct.unpack_from('<I', b, 8)[0], struct.unpack_from('<I', b, 12)[0], 18, 2
    st = ptr + nsym * rec; names = {}; wk = []; i = 0
    def nm(e):
        if e[:4] == b'\0\0\0\0':
            o = st + struct.unpack_from('<I', e, 4)[0]; return b[o:b.index(b'\0', o)].decode('latin1')
        return e[:8].rstrip(b'\0').decode('latin1')
    while i < nsym:
        e = b[ptr + i * rec: ptr + (i + 1) * rec]; cls = e[12 + off + 2]; aux = e[12 + off + 3]; names[i] = nm(e)
        if cls == 105 and aux:
            a = b[ptr + (i + 1) * rec: ptr + (i + 2) * rec]; wk.append((i, struct.unpack_from('<I', a, 0)[0]))
        i += 1 + aux
    out = {}
    for i, t in wk:
        if t not in names:  # default defined later in the table
            e = b[ptr + t * rec: ptr + (t + 1) * rec]; names[t] = nm(e)
        out[names[i]] = names[t]
    return out
def weak_all(paths):
    """{path: {weak external: default}} for many objs; cache loaded once and saved once (per obj mtime)."""
    c = json.load(open(WC)) if os.path.exists(WC) else {}; ch = 0; out = {}
    for p in paths:
        k = '%s|%d' % (p, os.path.getmtime(p))
        if k not in c: c[k] = _weak_one(p); ch = 1
        out[p] = c[k]
    if ch: json.dump(c, open(WC, 'w'))
    return out
def weak(p):
    """weak(obj path) -> {weak external: default}; cached per obj mtime in _weak.cache.json. syms() semantics unchanged."""
    return weak_all([p])[p]
