"""Pilot: vtable stand-ins (zero-stub in OneBuildDataZero) whose class already has a real vtable in the link -> alias stand-in to the real ??_7 symbol.
Verifies slot count (consecutive .text pointers) real-vs-original. Writes datazero1-{aliases,drops,objs,deny}.txt (next to this file)."""
import csv, re, sys, struct
from pathlib import Path
import pefile
H = Path(__file__).resolve().parent; ROOT = H.parents[2]
def load(p):
    pe = pefile.PE(str(p)); B = pe.OPTIONAL_HEADER.ImageBase
    t = [(B + s.VirtualAddress, B + s.VirtualAddress + s.Misc_VirtualSize) for s in pe.sections if s.Characteristics & 0x20000000]
    return B, pe.get_memory_mapped_image(), t
Bo, io, to = load(ROOT / 'clients/2008-06/Roblox.exe'); Bn, inn, tn = load(ROOT / 'out/one-build/run/playsolo33.exe')
def nslots(B, img, t, va):
    n = 0
    while True:
        o = va - B + 4 * n
        if o + 4 > len(img): break
        w = struct.unpack_from('<I', img, o)[0]
        if not any(lo <= w < hi for lo, hi in t): break
        n += 1
    return n
R = list(csv.DictReader(open(H / 'datazero-classify.tsv'), delimiter='\t'))
syms = {}
for l in open(ROOT / 'out/one-build/run/playsolo33.map', errors='replace'):
    m = re.match(r'\s*(\w+:\w+)\s+(\S+)\s+([0-9a-f]{8})\s+(?:f\s+)?(?:i\s+)?(\S+)\s*$', l)
    if m and m.group(2).startswith('??_7'): syms[m.group(2)] = (int(m.group(3), 16), m.group(4))
vt = {}
for i, l in enumerate(open(H / 'rtti-vtables.tsv')):
    if i:
        p = l.rstrip('\n').split('\t')
        if p[2] == '0' and p[4] == '0': vt[p[0]] = p[1]
good = []
for r in R:
    if r['kind'] != 'vtable' or r['link_init'] != 'zero-stub': continue
    c = vt.get(r['orig_va'])
    if not c or '?' in c or '$' in c: continue
    mang = '??_7' + '@'.join(reversed(c.split('::'))) + '@@6B@'
    if mang not in syms: continue
    va, obj = syms[mang]
    a, b = nslots(Bo, io, to, int(r['orig_va'], 16)), nslots(Bn, inn, tn, va)
    print('%-14s %-60s orig=%d real=%d %s %s' % (r['symbol'], c[:60], a, b, 'OK' if a == b else '--', obj))
    if a == b and a > 0 and not obj.startswith('Stopgap'): good.append((r['symbol'], mang, obj, c))
good = good[:10]
(H / 'datazero1-aliases.txt').write_text(''.join('"/alternatename:%s=%s"\n' % (s, m) for s, m, _, _ in good))
(H / 'datazero1-drops.txt').write_text(''.join('%s=%s\n' % (s, m) for s, m, _, _ in good))
(H / 'datazero1-objs.txt').write_text('')   # no new objects: real vtables already come from the owning class objs
print(len(good), 'pilot ->', sorted({o for _, _, o, _ in good}))
