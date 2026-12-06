"""Per-slot verify of /alternatename vtable stand-in aliases. Static.
Usage: python vtable_alias_verify.py [alias files]
Per slot: agree if normalized names equal (or placeholder ADDR encoded in our names), else
masked code bytes compared (rel32/abs addrs zeroed, length = next symbol, trailing cc/90 stripped).
Writes vtable-alias-verify.tsv and datazero4-wrong.txt (real WRONG stand-ins only)."""
import re, sys, json, collections, bisect, pefile
R = '../../../'
ORIG = R + 'clients/2008-06/Roblox.exe'; OUR = R + 'out/one-build/run/playsolo38.exe'
MAP = R + 'out/one-build/run/playsolo38.map'; REG = '../../2008-06/identity-registry.json'
files = sys.argv[1:] or ['datazero4-aliases.txt', 'datazero2-aliases.txt']
reg = json.load(open(REG))
syms = collections.defaultdict(list); byname = {}
for l in open(MAP, errors='replace'):
    m = re.match(r'\s+[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})(?:\s+[fi]){0,2}\s+(?:\S+:)?(\S+)\s*$', l)
    if m: syms[int(m[2], 16)].append((m[1], m[3])); byname[m[1]] = int(m[2], 16)
def load(p):
    pe = pefile.PE(p, fast_load=True); b = pe.OPTIONAL_HEADER.ImageBase
    ex = [(b + s.VirtualAddress, b + s.VirtualAddress + max(s.Misc_VirtualSize, s.SizeOfRawData)) for s in pe.sections if s.Characteristics & 0x20000000]
    return pe, b, ex
po, bo, exo = load(ORIG); pu, bu, exu = load(OUR)
def slots(pe, base, ex, va, cap=300):
    out = []
    while len(out) < cap:
        try: v = int.from_bytes(pe.get_data(va - base + 4 * len(out), 4), 'little')
        except Exception: break
        if not any(a <= v < e for a, e in ex): break
        out.append(v)
    return out
codeaddrs = sorted(int(k, 16) for k, v in reg.items() if v.get('kind') == 'code')
symaddrs = sorted(a for a in syms if any(x[0] <= a < x[1] for x in exu))
def norm(n): return re.sub(r'(@@)[QUMEIACKSY][AB]E', r'\1_E', n)
def fbytes(pe, base, va, nx):
    ln = min(max(nx - va, 1), 4096)
    try: d = bytearray(pe.get_data(va - base, ln))
    except Exception: return None
    hi = base + pe.OPTIONAL_HEADER.SizeOfImage; i = 0
    while i + 4 <= len(d):
        if d[i] in (0xE8, 0xE9): d[i+1:i+5] = bytes(4); i += 5; continue
        if base <= int.from_bytes(d[i:i+4], 'little') < hi: d[i:i+4] = bytes(4); i += 4; continue
        i += 1
    return bytes(d).rstrip(b'\xcc\x90')
def nxt(lst, a, default):
    i = bisect.bisect_right(lst, a); return lst[i] if i < len(lst) else default
def agree(oa, ua, ent):
    r = reg.get('%08x' % oa); on = r['name'] if r else ''
    hx = '%08x' % oa
    if any(hx in n.lower() or hx in o.lower() for n, o in ent): return 'ok'
    if on and any(norm(n) == norm(on) for n, o in ent): return 'ok'
    x = fbytes(po, bo, oa, nxt(codeaddrs, oa, oa + 256)); y = fbytes(pu, bu, ua, nxt(symaddrs, ua, ua + 256))
    if x is None or y is None or not x: return 'unk'
    if x == y: return 'ok'
    # orig placeholder + differing bytes is ambiguous (our recovered code need not be byte-exact)
    return 'unk' if re.match(r'(fn|func|Unit|sub|thunk|data)_[0-9a-f]{8}', on) or not on else 'diff'
rows = []; wrong = []
for f in files:
    for line in open(f):
        m = re.match(r'"?/alternatename:([^=]+)=(.+?)"?\s*$', line)
        if not m: continue
        st, tg = m[1], m[2]; h = re.search(r'([0-9a-f]{6,8})(?=[=@]|$)', st)
        ova = int(h[1], 16); uva = byname.get(tg)
        if uva is None: rows.append((f, st, tg, 'NOTFOUND', 0, 0, 0, 0, '')); continue
        so, su = slots(po, bo, exo, ova), slots(pu, bu, exu, uva)
        n = min(len(so), len(su)); c = collections.Counter(); dd = []
        for i in range(n):
            r = agree(so[i], su[i], syms.get(su[i], []))
            c[r] += 1
            if r == 'diff': dd.append('%d:%s!=%s' % (i, (reg.get('%08x' % so[i]) or {}).get('name'), syms[su[i]][0][0] if syms.get(su[i]) else '?'))
        v = 'WRONG' if c['diff'] else 'OK' if c['ok'] else 'WEAK'
        rows.append((f, st, tg, v, c['ok'], c['diff'], c['unk'], '%d/%d' % (len(so), len(su)), ' '.join(dd[:3])))
        if v == 'WRONG': wrong.append(st)
with open('vtable-alias-verify.tsv', 'w', encoding='utf-8') as o:
    o.write('file\tstandin\ttarget\tverdict\tagree\tdiffer\tunknown\torig/our_slots\tfirst_diffs\n')
    for r in rows: o.write('\t'.join(map(str, r)) + '\n')
open('datazero4-wrong.txt', 'w', encoding='utf-8').write(''.join(w + '\n' for w in wrong))
cnt = collections.Counter((r[0], r[3]) for r in rows)
for k in sorted(cnt): print(k, cnt[k])
