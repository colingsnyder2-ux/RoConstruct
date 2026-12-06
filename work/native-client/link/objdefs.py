"""objdefs.py RSP -> set of external symbols DEFINED (section>0) by the rsp's objs. Cached per obj mtime in _objdefs.cache.json."""
import os, sys, json, struct
C = os.path.join(os.path.dirname(os.path.abspath(__file__)), '_objdefs.cache.json')
def syms(p, undef=False):
    b = open(p, 'rb').read()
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
