"""Stage 4b: classify _g_ADDR / ?g_ADDR data syms. Needs data-classify-raw.tsv (data_classify_raw.py MAP).
Writes data-classify.tsv: cat a=zero/bss, b=nonzero wrong in link, c=single-owner-class (simple type), n=nonzero ok/pinned."""
import re, sys, struct, collections, bisect
from pathlib import Path
import pefile
H = Path(__file__).resolve().parent; ROOT = H.parents[2]
sys.path.insert(0, str(H.parent)); import ob_util
pe = pefile.PE(str(ROOT / 'clients/2008-06/Roblox.exe')); B = pe.OPTIONAL_HEADER.ImageBase; img = bytes(pe.get_memory_mapped_image())
tx = [s for s in pe.sections if s.Name.startswith(b'.text')][0]; T0 = B + tx.VirtualAddress; tb = img[T0 - B:T0 - B + tx.Misc_VirtualSize]
reg = ob_util.load_registry()
code = sorted((int(a, 16), r.get('owner_class') or '?', r.get('name') or '') for a, r in reg.items() if r.get('kind') == 'code')
ca = [c[0] for c in code]
def xrefs(va):
    p = struct.pack('<I', va); out = collections.Counter(); i = tb.find(p)
    while i >= 0:
        j = bisect.bisect_right(ca, T0 + i) - 1
        out[code[j][1] if j >= 0 else '?'] += 1; i = tb.find(p, i + 1)
    return out
rows = [l.rstrip('\n').split('\t') for l in open(H / 'data-classify-raw.tsv')][1:]
out = []
for r in rows:
    n = r[0]
    if not re.search(r'g_[0-9a-fA-F]{8}', n): continue
    va, zero, sec, sz, init = r[2], r[6], r[4], r[5], r[12]
    x = xrefs(int(va, 16)) if va else {}
    cls = sorted(k for k in x if k != '?')
    if zero == 'Y': cat = 'a'
    elif init == 'wrong': cat = 'b'
    else: cat = 'n'
    own = cls[0] if len(cls) == 1 and '?' not in x else ''
    if zero == 'N' and own: cat = cat + 'c'
    out.append((n, r[1], va, sec, sz, zero, init, cat, own, ','.join(cls[:4]), sum(x.values()) if x else 0))
H2 = 'symbol obj orig_va section size orig_zero link_init cat owner_class xref_classes nxrefs'.split()
(H / 'data-classify.tsv').write_text('\n'.join('\t'.join(H2) if not i else '\t'.join(map(str, o)) for i, o in enumerate([H2] + out)) + '\n')
print(len(out), collections.Counter(o[7] for o in out))
print('a with single owner', sum(1 for o in out if o[7] == 'a' and o[8]), 'a no xref', sum(1 for o in out if o[7] == 'a' and not o[10]))
