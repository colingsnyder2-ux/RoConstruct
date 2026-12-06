"""Static MSVC RTTI harvest: TypeDescriptors -> COLs -> vtables -> slot funcs.
usage: python rtti_names.py [exe] [outdir]   (defaults: clients/2008-06/Roblox.exe, this dir)
emits rtti-vtables.tsv (vtable_va,class,slot,func_va,col_offset) and
rtti-func-names.tsv (func_va,class,slot,n_vtables,all_classes)."""
import struct, sys, os, re
from collections import defaultdict
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
exe = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'clients', '2008-06', 'Roblox.exe')
out = sys.argv[2] if len(sys.argv) > 2 else HERE
d = open(exe, 'rb').read()
pe = struct.unpack_from('<I', d, 0x3c)[0]
nsec = struct.unpack_from('<H', d, pe + 6)[0]
opt = struct.unpack_from('<H', d, pe + 20)[0]
base = struct.unpack_from('<I', d, pe + 24 + 28)[0]
secs = []  # (va, vsize, rawptr, rawsize, flags)
for i in range(nsec):
    o = pe + 24 + opt + i * 40
    vs, va, rs, rp = struct.unpack_from('<IIII', d, o + 8)
    fl = struct.unpack_from('<I', d, o + 36)[0]
    secs.append((base + va, vs, rp, rs, fl))
def off(va):
    for sva, vs, rp, rs, fl in secs:
        if sva <= va < sva + min(vs, rs) or (sva <= va < sva + vs and va - sva < rs):
            return rp + va - sva
    return None
def is_code(va):
    for sva, vs, rp, rs, fl in secs:
        if sva <= va < sva + vs:
            return bool(fl & 0x20000000)
    return False
def undec(n):  # ".?AVFoo@Bar@@" -> Bar::Foo ; templates left decorated
    m = n[4:]
    m = m[:-2] if m.endswith('@@') else m
    if '?' in m:
        return m
    return '::'.join(reversed(m.split('@')))
# 1. TypeDescriptors: name string at td+8
tds = {}
for m in re.finditer(rb'\.\?A[VU][^\x00]{1,300}@@\x00', d):
    s = m.start()
    va = None
    for sva, vs, rp, rs, fl in secs:
        if rp <= s < rp + rs:
            va = sva + s - rp; break
    if va is None: continue
    tds[va - 8] = undec(m.group()[:-1].decode('latin1'))
# 2. COLs: sig(0|1) off cdoff pTD pCHD(, pSelf)
cols = {}
for sva, vs, rp, rs, fl in secs:
    if fl & 0x20000000: continue
    for p in range(rp, rp + min(rs, vs) - 20, 4):
        sig, o, cd, td = struct.unpack_from('<IIII', d, p)
        if sig == 0 and td in tds and o < 0x10000:
            chd = struct.unpack_from('<I', d, p + 16)[0]; co = off(chd); nb = struct.unpack_from('<I', d, co + 8)[0] if co else 99
            cols[sva + p - rp] = (td, o, nb)
# 3. vtables: dword == COL va, vtable starts after it
vt = []  # (va, class, off, [funcs])
colset = cols
for sva, vs, rp, rs, fl in secs:
    if fl & 0x20000000: continue
    for p in range(rp, rp + min(rs, vs) - 3, 4):
        v = struct.unpack_from('<I', d, p)[0]
        if v in colset:
            a = sva + p - rp + 4
            fs = []
            q = p + 4
            while q + 4 <= rp + rs:
                f = struct.unpack_from('<I', d, q)[0]
                if not is_code(f): break
                fs.append(f); q += 4
            td, o, nb = colset[v]
            vt.append((a, tds[td], o, fs, nb))
vt.sort()
with open(os.path.join(out, 'rtti-vtables.tsv'), 'w') as f:
    f.write('vtable_va\tclass\tslot\tfunc_va\tcol_offset\n')
    for a, c, o, fs, nb in vt:
        for i, fn in enumerate(fs):
            f.write('%08x\t%s\t%d\t%08x\t%d\n' % (a, c, i, fn, o))
byf = defaultdict(list)
for a, c, o, fs, nb in vt:
    for i, fn in enumerate(fs):
        byf[fn].append((nb if o == 0 else 98, c, i))
with open(os.path.join(out, 'rtti-func-names.tsv'), 'w') as f:
    f.write('func_va\tclass\tslot\tn_vtables\tall_classes\n')
    for fn in sorted(byf):
        l = sorted(byf[fn])  # owner guess = fewest base classes (most-base), primary vtable only
        # primary = first vtable's class (most-derived shares funcs w/ bases; base-class slot is usually lowest-offset ctor-like owner)
        f.write('%08x\t%s\t%d\t%d\t%s\n' % (fn, l[0][1], l[0][2], len(l), ','.join(sorted({c for _, c, _ in l}))))
print('tds=%d cols=%d vtables=%d classes=%d funcs=%d' % (len(tds), len(cols), len(vt), len({v[1] for v in vt}), len(byf)))

# ---- join: placeholder symbols in native-classes sources -> RTTI class identity
import json, glob
PH = re.compile(r'\b((?:S_|_)?(?:fn|sub|func|FUN|AutoRecover)_)([0-9A-Fa-f]{8})\b')
srcdir = os.path.join(ROOT, 'rebuild', '2008-06', 'native-classes')
ph = defaultdict(lambda: {'names': set(), 'files': set()})
for p in glob.glob(os.path.join(srcdir, '*.cpp')) + glob.glob(os.path.join(srcdir, '*.h')):
    t = open(p, encoding='latin1').read()
    for m in PH.finditer(t):
        e = ph[int(m.group(2), 16)]
        e['names'].add(m.group(1) + m.group(2).lower()); e['files'].add(os.path.basename(p))
try:
    named = {int(k, 16): v for k, v in json.load(open(os.path.join(HERE, 'names.json'))).items()}
except Exception:
    named = {}
rows = []; coll = []
for a in sorted(ph):
    if a not in byf: continue
    l = sorted(byf[a]); n = len(l); cls = sorted({c for _, c, _ in l})
    conf = 'high' if n == 1 else ('medium' if len(cls) <= 3 else 'low')
    if len(cls) > 3:
        coll.append((a, len(cls)))
    cur = named.get(a)
    rows.append('%08x\t%s\t%s\t%s::<slot %d>\t%s\t%d\t%s' % (
        a, '|'.join(sorted(ph[a]['names'])), '|'.join(sorted(ph[a]['files'])[:3]),
        l[0][1], l[0][2], conf, n, cur or ''))
with open(os.path.join(out, 'rtti-rename-candidates.tsv'), 'w') as f:
    f.write('address\tplaceholder\tsource_files\tinferred\tconfidence\tn_vtables\texisting_mangled_name\n')
    f.write('\n'.join(rows) + '\n')
with open(os.path.join(out, 'rtti-collisions.tsv'), 'w') as f:
    f.write('address\tplaceholders\tn_classes\tclasses\n')
    for a, k in sorted(coll, key=lambda x: -x[1]):
        f.write('%08x\t%s\t%d\t%s\n' % (a, '|'.join(sorted(ph[a]['names'])), k, ','.join(sorted({c for _, c, _ in byf[a]})[:8])))
print('placeholder addrs in sources=%d, with RTTI identity=%d (high=%d), collisions(>3 classes)=%d' % (
    len(ph), len(rows), sum('\thigh\t' in r for r in rows), len(coll)))
