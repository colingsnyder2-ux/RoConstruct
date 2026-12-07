"""missroots.py : for each missing function (rounds/missing.tsv, run missing_check.py first) list its ORIGINAL referrers
(rel32 call/jmp sites, absolute pointers in data such as vtables) and whether each referrer is missing too. Roots = missing
functions with a non-missing referrer: the place our build calls something else (fix there first); the rest are only
reachable through other missing functions (writing them alone links nothing: /OPT:REF drops them)."""
import json, struct, bisect
from pathlib import Path
import pefile
H = Path(__file__).resolve().parent; R = H.parents[2]
reg = json.load(open(R / 'work/2008-06/identity-registry.json'))
codes = sorted(int(a, 16) for a, v in reg.items() if v.get('kind') == 'code')
miss = {int(l.split('\t')[0], 16): l.split('\t') for l in open(H / 'rounds/missing.tsv') if l.split('\t')[1].startswith('missing-') and l.split('\t')[1] != 'missing-funclet'}
pe = pefile.PE(str(R / 'clients/2008-06/Roblox.exe'), fast_load=True); im = bytes(pe.get_memory_mapped_image()); B = 0x400000
tx = next(s for s in pe.sections if s.Name.startswith(b'.text')); t0, t1 = tx.VirtualAddress, tx.VirtualAddress + tx.Misc_VirtualSize
refs = {m: [] for m in miss}
for k in range(t0, t1 - 5):
    if im[k] in (0xe8, 0xe9):
        t = (k + 5 + struct.unpack_from('<i', im, k + 1)[0] + B) & 0xffffffff
        if t in refs:
            f = codes[bisect.bisect_right(codes, k + B) - 1]
            if f != t: refs[t].append(('code', f))
for k in range(0, len(im) - 4, 4):
    if k + B in range(t0 + B, t1 + B): continue
    t = struct.unpack_from('<I', im, k)[0]
    if t in refs: refs[t].append(('data', k + B))
vts = sorted((int(a, 16), v['name']) for a, v in reg.items() if (v.get('name') or '').startswith('??_7'))
def dref(x):
    j = bisect.bisect_right(vts, (x, '~')) - 1
    return '%s+%d' % (vts[j][1][:45], (x - vts[j][0]) // 4) if j >= 0 and x - vts[j][0] < 0x400 else '%08x' % x
out = []
for m, rs in refs.items():
    live = [r for r in rs if not (r[0] == 'code' and r[1] in miss)]
    kind = 'ROOT' if live else ('INNER' if rs else 'UNREF')
    out.append((kind, '%08x' % m, miss[m][2], (reg.get('%08x' % m, {}).get('name') or '')[:70],
                ' '.join(('vt:' + dref(b)) if a == 'data' else 'code:%08x' % b for a, b in (live or rs)[:3])))
out.sort()
open(H / 'rounds/missroots.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in out))
import collections; print(collections.Counter(x[0] for x in out), '-> rounds/missroots.tsv')
