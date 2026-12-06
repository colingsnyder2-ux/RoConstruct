"""vt_check.py EXE MAP: data-only missing rows -> pair via vtable slots. Original dword ref R inside vtable V (registry ??_7 label,
nearest below, <0x800) at slot i; our same-named V in MAP at slot i holds our function F -> the original is present as F (virtual
reached only via vtable). Writes rounds/missing-vt.tsv (oa, verdict, vtable, slot, ours)."""
import sys, re, struct, bisect, collections
exe, mp = sys.argv[1], sys.argv[2]; sys.argv = [sys.argv[0], exe, mp, r'(?!)']
import bodydiff_check as B
vt = sorted((int(k, 16), v['name']) for k, v in B.reg.items() if v.get('name', '').startswith('??_7'))
va = [a for a, _ in vt]
ours = {}
for l in open(mp, errors='replace'):
    p = l.split()
    if len(p) > 3 and p[1].startswith('??_7') and re.match(r'^[0-9a-f]{8}$', p[2]): ours[p[1]] = int(p[2], 16)
gd = bytes(B.gb); od = bytes(B.ob)
dw = lambda im, base, a: struct.unpack_from('<I', im, a - base)[0]
CS = set(B.codes); ST = set(B.st)
miss = [l.split('\t') for l in open('rounds/missing.tsv') if l.strip()]
c = collections.Counter(); out = []
for m in miss:
    oa = int(m[0], 16); pat = struct.pack('<I', oa); hit = None; i = gd.find(pat)
    while i >= 0 and not hit:
        R = B.gbase + i; j = bisect.bisect_right(va, R) - 1
        if i % 4 == 0 and j >= 0 and R - va[j] < 0x400 and (j + 1 == len(va) or R < va[j + 1]) and vt[j][1] in ours:
            s = (R - va[j]) // 4  # every original slot before R must be a code pointer too (else R is past the vtable's end)
            if all(dw(gd, B.gbase, va[j] + 4 * k) in CS for k in range(s + 1)):
                f = dw(od, B.obase, ours[vt[j][1]] + 4 * s)
                if f in ST and all(dw(od, B.obase, ours[vt[j][1]] + 4 * k) in ST for k in range(s + 1)): hit = (vt[j][1], s, f)
        i = gd.find(pat, i + 1)
    if hit:
        n = ','.join(B.names.get(hit[2], [])) or '?'
        c['present via vtable slot'] += 1; out.append('%s\tvt\t%s\t%d\t%08x %s' % (m[0], hit[0][:60], hit[1], hit[2], n[:80]))
    else: c['no vtable pairing'] += 1
open('rounds/missing-vt.tsv', 'w').write('\n'.join(out) + '\n')
for k, n in c.items(): print(k, n)
