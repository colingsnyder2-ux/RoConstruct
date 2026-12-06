"""Auto-match remaining DataZero vtable stand-ins to ??_7 symbols of playsolo40 by RTTI COL (TypeDescriptor name + subobject offset), then per-slot verify.
Usage: python vtable_auto_match.py   -> datazero5-aliases.txt, vtable-auto-match.tsv, vtable-recheck.tsv (COL test on existing dz2+dz4b aliases)"""
import re, json, collections, bisect, pefile
R = '../../../'
ORIG = R + 'clients/2008-06/Roblox.exe'; OUR = R + 'out/one-build/run/playsolo40.exe'
MAP = R + 'out/one-build/run/playsolo40.map'; REG = '../../2008-06/identity-registry.json'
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
def u32(pe, b, va):
    try: return int.from_bytes(pe.get_data(va - b, 4), 'little')
    except Exception: return None
def col(pe, b, va):
    """(TypeDescriptor name, offset) from vtable[-1], or None"""
    c = u32(pe, b, va - 4)
    if not c or u32(pe, b, c) != 0: return None
    off, td = u32(pe, b, c + 4), u32(pe, b, c + 12)
    if td is None: return None
    try: nm = pe.get_data(td + 8 - b, 200).split(b'\0')[0].decode('latin1')
    except Exception: return None
    return (nm, off) if nm.startswith('.?A') else None
def slots(pe, base, ex, va, cap=300):
    out = []
    while len(out) < cap:
        v = u32(pe, base, va + 4 * len(out))
        if v is None or not any(a <= v < e for a, e in ex): break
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
    return 'unk' if re.match(r'(fn|func|Unit|sub|thunk|data)_[0-9a-f]{8}', on) or not on else 'diff'
def verify(ova, uva):
    so, su = slots(po, bo, exo, ova), slots(pu, bu, exu, uva)
    c = collections.Counter(agree(so[i], su[i], syms.get(su[i], [])) for i in range(min(len(so), len(su))))
    return c['ok'], c['diff'], c['unk'], '%d/%d' % (len(so), len(su))
# index our vtables by COL
ours = collections.defaultdict(list)
for n, a in byname.items():
    if n.startswith('??_7'):
        k = col(pu, bu, a)
        if k: ours[k].append(n)
print('our vtables with COL:', sum(map(len, ours.values())), 'keys', len(ours))
def vaof(sym, va=''):
    if va: return int(va, 16)
    h = re.search(r'([0-9a-f]{6,8})(?=[=@]|$)', sym); return int(h[1], 16) if h else None

# existing aliases recheck
rc = []
for f in ('datazero2-aliases.txt', 'datazero4b-aliases.txt'):
    for line in open(f):
        m = re.match(r'"?/alternatename:([^=]+)=(.+?)"?\s*$', line)
        if not m: continue
        ova = vaof(m[1]); uva = byname.get(m[2])
        ko = col(po, bo, ova); ku = col(pu, bu, uva) if uva else None
        v = 'COL_OK' if ko and ko == ku else 'NO_ORIG_COL' if not ko else 'NO_OUR_COL' if not ku else 'COL_MISMATCH'
        rc.append((f, m[1], m[2], v, ko, ku))
with open('vtable-recheck.tsv', 'w', encoding='utf-8') as o:
    for r in rc: o.write('\t'.join(map(str, r)) + '\n')
print('recheck', collections.Counter(r[3] for r in rc))
for r in rc:
    if r[3] != 'COL_OK': print('  ', r[3], r[1], r[2], r[4], r[5])

# remaining stand-ins
done = set()
for f in ('datazero2-aliases.txt', 'datazero4b-aliases.txt', 'datazero4-aliases.txt'):
    for line in open(f):
        m = re.match(r'"?/alternatename:([^=]+)=', line)
        if m: done.add(m[1])
wrong = {l.strip() for l in open('datazero4-wrong.txt')}
deny = set(json.load(open('../one-build-extras/datazero-deny-symbols.json')))
out, rows = [], []
for l in list(open('datazero-classify.tsv', encoding='utf-8'))[1:]:
    p = l.rstrip('\n').split('\t')
    if p[7] != 'vtable' or p[0] in done or p[0] in deny: continue
    ova = vaof(p[0], p[2]); reason = ''; tgt = ''; v = (0, 0, 0, '')
    ko = col(po, bo, ova) if ova else None
    if ova is None: reason = 'no_va'
    elif not ko: reason = 'no_orig_col'
    else:
        c = ours.get(ko, [])
        if not c: reason = 'no_our_vtable_with_col %s+%d' % ko
        elif len(c) > 1: reason = 'ambiguous_col(%d): %s' % (len(c), ','.join(c[:3]))
        else:
            tgt = c[0]; v = verify(ova, byname[tgt])
            if v[1]: reason = 'slots_differ'
            elif not v[0] and len(set(v[3].split('/'))) > 1: reason = 'weak_no_agreeing_slot_count_differs'
    ok = not reason
    if ok: out.append('"/alternatename:%s=%s"' % (p[0], tgt))
    rows.append((p[0], '%08x' % ova if ova else '', ko, tgt, 'OK' if ok else reason, v))
open('datazero5-aliases.txt', 'w').write(''.join(x + '\n' for x in out))
with open('vtable-auto-match.tsv', 'w', encoding='utf-8') as o:
    for r in rows: o.write('\t'.join(map(str, r)) + '\n')
print('remaining', len(rows), 'matched', len(out))
print(collections.Counter(r[4].split(' ')[0].split('(')[0] for r in rows))
