"""vtpair.py EXE MAP : pair functions through vtable slots. For every registry vtable (??_7...) also in MAP, slot i of the
original -> slot i of ours. Where the original target's registry name differs from our slot's name (placeholder, mislabel,
ODR variant), writes rounds/vtpair.json {our_name: orig_addr} (bodydiff_check.py adds these pairs, so the rows show with a
similarity instead of hiding as 'missing') and rounds/vtpair.tsv (orig addr, registry name, vtable, slot, our name) as
relabel evidence for the owner."""
import sys, re, json, bisect, struct, collections
from pathlib import Path
import pefile
H = Path(__file__).resolve().parent; R = H.parents[2]
exe, mp = sys.argv[1], sys.argv[2]
reg = json.load(open(R / 'work/2008-06/identity-registry.json'))
keys = sorted(int(a, 16) for a in reg)
code = {int(a, 16) for a, v in reg.items() if v.get('kind') == 'code'}
names = collections.defaultdict(list); vt = {}; fstart = set()
for l in open(mp, errors='ignore'):
    m = re.match(r'\s*000[1-4]:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(f?)', l)
    if m:
        a = int(m[2], 16); names[a].append(m[1])
        if m[1].startswith('??_7'): vt[m[1]] = a
        if m[3] == 'f': fstart.add(a)
def img(p):
    pe = pefile.PE(str(p), fast_load=True); return pe.get_memory_mapped_image(), pe.OPTIONAL_HEADER.ImageBase
ob, obase = img(exe); gb, gbase = img(R / 'clients/2008-06/Roblox.exe')
pairs, rows = {}, []
for a, v in reg.items():
    n = v.get('name', '')
    if not n.startswith('??_7') or n not in vt: continue
    oa = int(a, 16); j = bisect.bisect_right(keys, oa); lim = min(keys[j] if j < len(keys) else oa + 0x400, oa + 0x400)
    for k in range((lim - oa) // 4):
        t = struct.unpack_from('<I', gb, oa - gbase + 4 * k)[0]; u = struct.unpack_from('<I', ob, vt[n] - obase + 4 * k)[0]
        if t not in code or u not in fstart: break
        on = names[u][0]; gn = reg['%08x' % t].get('name', '')
        if gn in names[u] or on.startswith('__purecall') or on.startswith('?_purecall'): continue
        pairs.setdefault(on, t); rows.append(('%08x' % t, gn[:90], n[:70], str(k), on[:110]))
json.dump(pairs, open(H / 'rounds/vtpair.json', 'w'), indent=0)
with open(H / 'rounds/vtpair.tsv', 'w') as f:
    for r in rows: f.write('\t'.join(r) + '\n')
print(len(rows), 'vtable-slot pairs whose registry name differs from ours ->', 'rounds/vtpair.json/.tsv')
