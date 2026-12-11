"""dupclass.py GATE : classify the link's duplicate definitions (LNK4006/LNK2005 in out/one-build/link/GATE.link.log).
For each (symbol, loser obj, winner obj) compare the symbol's bytes in both objects with relocated fields masked.
same = identical code: the loser copy can be dropped without changing the exe; diff = real conflict (native work).
Writes rounds/dupclass-GATE.tsv (kind, symbol, loser, winner) and prints counts + top loser objs per kind. 12-07."""
import re, struct, sys, os, collections
from pathlib import Path
H = Path(__file__).resolve().parent; R = H.parents[2]
gate = sys.argv[1]; STRICT = len(sys.argv) > 2 and sys.argv[2] == 'strict'  # strict: also compare reloc (offset, type, target symbol NAME); writes dupclass-GATE-strict.tsv
log = (R / 'out/one-build/link' / (gate + '.link.log')).read_text(errors='replace')
rsp = [l.strip().strip('"') for l in open(R / 'out/one-build/link' / (gate + '.native-link.rsp'), errors='replace') if l.strip().lower().rstrip('"').endswith(('.obj', '.lib'))]
byname = collections.defaultdict(list)
for p in rsp: byname[os.path.basename(p).lower()].append(p)

def coff(b):
    big = b[:4] == b'\x00\x00\xff\xff'
    if big: nsec, symoff, nsym = struct.unpack('<I', b[44:48])[0], *struct.unpack('<II', b[48:56]); sz, sh = 20, 56
    else: nsec = struct.unpack('<H', b[2:4])[0]; symoff, nsym = struct.unpack('<II', b[8:16]); sz, sh = 18, 20 + struct.unpack('<H', b[16:18])[0]
    secs = [struct.unpack('<8sIIIIIIHHI', b[sh + 40 * i: sh + 40 * i + 40]) for i in range(nsec)]
    strt = symoff + nsym * sz; syms = {}; names = {}; bysec = collections.defaultdict(list); i = 0
    while i < nsym:
        e = b[symoff + i * sz: symoff + (i + 1) * sz]
        n = b[strt + struct.unpack('<I', e[4:8])[0]:].split(b'\0', 1)[0] if e[:4] == b'\0\0\0\0' else e[:8].rstrip(b'\0')
        val = struct.unpack('<I', e[8:12])[0]; names[i] = n
        if sz == 18: sec = struct.unpack('<h', e[12:14])[0]; cls = e[16]; aux = e[17]
        else: sec = struct.unpack('<i', e[12:16])[0]; cls = e[18]; aux = e[19]
        if sec > 0:
            bysec[sec].append(val)
            if cls == 2: syms[n.decode('latin-1')] = (sec, val)
        i += 1 + aux
    return secs, syms, bysec, names

cache = {}
def body(objpath, sym):
    if objpath not in cache:
        try: b = open(objpath, 'rb').read(); cache[objpath] = (b, coff(b))
        except Exception: cache[objpath] = None
    c = cache[objpath]
    if not c or sym not in c[1][1]: return None
    b, (secs, syms, bysec, names) = c; sec, val = syms[sym]
    s = secs[sec - 1]; raw, rawptr, relptr, nrel = s[3], s[4], s[5], s[7]
    ends = sorted(v for v in bysec[sec] if v > val); end = ends[0] if ends else raw
    data = bytearray(b[rawptr + val: rawptr + end]); rl = []
    for k in range(nrel):
        off = struct.unpack('<I', b[relptr + 10 * k: relptr + 10 * k + 4])[0] - val
        if 0 <= off < len(data):
            data[off:off + 4] = bytes(4)
            if STRICT: rl.append((off, struct.unpack('<H', b[relptr + 10 * k + 8: relptr + 10 * k + 10])[0], names.get(struct.unpack('<I', b[relptr + 10 * k + 4: relptr + 10 * k + 8])[0])))
    return bytes(data) if not STRICT else (bytes(data), sorted(rl, key=str))

rx = re.compile(r'^(\S+?) : (?:warning LNK4006|error LNK2005): (?:".*?" )?\((\S+)\) already defined in (\S+?)(?:;|$)|^(\S+?) : (?:warning LNK4006|error LNK2005): (\S+) already defined in (\S+?)(?:;|$)')
rows = []; kinds = collections.Counter(); top = collections.defaultdict(collections.Counter)
for l in log.splitlines():
    m = rx.match(l)
    if not m: continue
    loser, sym, winner = (m[1], m[2], m[3]) if m[1] else (m[4], m[5], m[6])
    if '(' in loser or '(' in winner: k = 'lib'
    else:
        a = [body(p, sym) for p in byname.get(loser.lower(), [])]; c = [body(p, sym) for p in byname.get(winner.lower(), [])]
        a = next((x for x in a if x is not None), None); c = next((x for x in c if x is not None), None)
        k = 'unknown' if a is None or c is None else ('same' if a == c else 'diff')
    kinds[k] += 1; top[k][loser] += 1; rows.append((k, sym, loser, winner))
(H / 'rounds' / ('dupclass-%s%s.tsv' % (gate, '-strict' if STRICT else ''))).write_text(''.join('\t'.join(r) + '\n' for r in rows))
print(dict(kinds))
for k in kinds: print(k, top[k].most_common(6))
