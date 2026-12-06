"""stale_objs.py RSP HEADER TOKEN : objs in RSP older than HEADER whose bytes mention TOKEN (missed rebuilds after a header change).
e.g. python stale_objs.py ../../../out/one-build/link/canonical.rsp ../../../rebuild/2008-06/native-headers/reflection/reflection.h EnumPropDescriptor"""
import os, sys
rsp, hdr, tok = sys.argv[1], sys.argv[2], sys.argv[3].encode()
h = os.path.getmtime(hdr); n = 0
for l in open(rsp):
    p = l.strip().strip('"')
    if p.lower().endswith('.obj') and os.path.exists(p) and os.path.getmtime(p) < h:
        c = open(p, 'rb').read().count(tok)
        if c: n += 1; print(c, p)
print('stale', n)
