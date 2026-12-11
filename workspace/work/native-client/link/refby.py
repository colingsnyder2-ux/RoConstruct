"""refby.py GATE [OBJNAME ...] : for each unresolved row in rounds/unresolved-GATE.tsv (filtered to OBJNAME referencers),
name the defined function(s) in the referencing obj whose code relocates to the unresolved symbol, and whether callee/caller
exist in the original (identity registry). Writes rounds/unrtriage-GATE.tsv: kind sym obj callee_orig caller_orig callers. 12-07.
Triage: caller_orig=N -> donor-only caller, cut it from the unit; callee_orig=N + caller_orig=Y -> caller body wrong (sig/inline)."""
import struct, sys, os, collections, json, re
from pathlib import Path
H = Path(__file__).resolve().parent; R = H.parents[2]
gate, only = sys.argv[1], {a.lower() for a in sys.argv[2:]}
rsp = [l.strip().strip('"') for l in open(R / 'out/one-build/link' / (gate + '.native-link.rsp'), errors='replace') if l.strip().lower().rstrip('"').endswith('.obj')]
reg = json.load(open(R / 'work/2008-06/identity-registry.json')); names = {v.get('name') for v in reg.values()}
out = []
byname = {os.path.basename(p).lower(): p for p in rsp}
def syms(b):
    big = b[:4] == b'\x00\x00\xff\xff'
    if big: nsec = struct.unpack('<I', b[44:48])[0]; symoff, nsym = struct.unpack('<II', b[48:56]); sz, sh = 20, 56
    else: nsec = struct.unpack('<H', b[2:4])[0]; symoff, nsym = struct.unpack('<II', b[8:16]); sz, sh = 18, 20 + struct.unpack('<H', b[16:18])[0]
    secs = [struct.unpack('<8sIIIIIIHHI', b[sh + 40 * i: sh + 40 * i + 40]) for i in range(nsec)]
    strt = symoff + nsym * sz; tab = {}; i = 0
    while i < nsym:
        e = b[symoff + i * sz: symoff + (i + 1) * sz]
        n = (b[strt + struct.unpack('<I', e[4:8])[0]:].split(b'\0', 1)[0] if e[:4] == b'\0\0\0\0' else e[:8].rstrip(b'\0')).decode('latin-1')
        sec = struct.unpack('<h' if sz == 18 else '<i', e[12:14] if sz == 18 else e[12:16])[0]
        tab[i] = (n, sec, struct.unpack('<I', e[8:12])[0], e[sz - 2]); i += 1 + e[sz - 1]
    return secs, tab
uf = H / 'rounds' / ('unresolved-%s.tsv' % gate)
if not uf.exists():  # 12-07 audit: derive from the link log (kind, sym, referencing objs) instead of failing
    import re as _re, collections as _c
    d = _c.defaultdict(set)
    for ln in open(H.parents[2] / 'out/one-build/link' / (gate + '.link.log'), errors='replace'):
        m = _re.match(r'(\S+) : error LNK20(?:01|19): unresolved external symbol (?:".*?" \((\S+)\)|(\S+))', ln)
        if m: d[m[2] or m[3]].add(m[1])
    uf.write_text(''.join('unresolved\t%s\t%s\n' % (s, ' '.join(sorted(o))) for s, o in d.items()))
for l in open(uf):
    k, sym, refs = (l.rstrip('\n').split('\t') + [''])[:3]
    for o in refs.split():
        if only and o.lower() not in only: continue
        if o.lower() not in byname: out.append(chr(9).join((k, sym, o, "?", "?", "lib-member")) + chr(10)); continue
        b = open(byname[o.lower()], 'rb').read(); secs, tab = syms(b)
        idx = {i for i, t in tab.items() if t[0] == sym}
        funcs = collections.defaultdict(list)
        for i, t in tab.items():
            if t[1] > 0 and t[3] == 2: funcs[t[1]].append((t[2], t[0]))
        hit = set()
        for s, sec in enumerate(secs, 1):
            relptr, nrel = sec[5], sec[7]
            for r in range(nrel):
                off, si = struct.unpack('<II', b[relptr + 10 * r: relptr + 10 * r + 8])
                if si in idx:
                    c = [n for v, n in sorted(funcs[s]) if v <= off]; hit.add(c[-1] if c else '<sec%d>' % s)
        yn = lambda s: 'Y' if s in names else ('A' if any(a in reg for a in re.findall(r'(?:fn|sub|Local)_([0-9a-f]{8})', s)) else 'N')
        row = (k, sym, o, yn(sym), ''.join(yn(h) for h in sorted(hit)) or '-', ' | '.join(sorted(hit)))
        out.append(chr(9).join(row) + chr(10)); print(k, row[3], row[4], sym[:60], o, '<-', row[5][:120])
(H / 'rounds' / ('unrtriage-%s.tsv' % gate)).write_text(''.join(out))
