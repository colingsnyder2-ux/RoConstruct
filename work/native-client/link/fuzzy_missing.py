"""fuzzy_missing.py EXE MAP: for each rounds/missing.tsv row, best mnemonic-sequence similarity vs our functions of similar length.
>=0.9 = probably present (near-match under another name), not missing."""
import sys, difflib, collections
exe, mp = sys.argv[1], sys.argv[2]; sys.argv = [sys.argv[0], exe, mp, r'(?!)']
import bodydiff_check as B, bisect
def mn(im, base, lo, hi):
    try: return [x.split(' ')[0] for x in B.norm(im, base, lo, min(hi, lo + 0x1500))]
    except Exception: return None
ours = collections.defaultdict(list)
for k, s in enumerate(B.st):
    m = mn(B.ob, B.obase, s, B.st[k + 1] if k + 1 < len(B.st) else s + 0x400)
    if m and len(m) >= 3: ours[len(m)].append((s, m))
c = collections.Counter(); out = []
for l in open('rounds/missing.tsv'):
    if not l.strip(): continue
    oa = int(l.split('\t')[0], 16); j = bisect.bisect_right(B.codes, oa)
    m = mn(B.gb, B.gbase, oa, B.codes[j] if j < len(B.codes) else oa + 0x400)
    best = (0, 0)
    for n in range(int(len(m) * .85), int(len(m) * 1.15) + 2):
        for s, o in ours.get(n, ()):
            sm = difflib.SequenceMatcher(None, m, o, autojunk=False)
            if sm.real_quick_ratio() > best[0] and sm.quick_ratio() > best[0]:
                r = sm.ratio()
                if r > best[0]: best = (r, s)
    b = '>=0.95' if best[0] >= .95 else '0.85-0.95' if best[0] >= .85 else '0.7-0.85' if best[0] >= .7 else '<0.7'
    c[b] += 1; out.append('%s\t%.3f\t%08x\t%s' % (l.split('\t')[0], best[0], best[1], b))
open('rounds/missing-fuzzy.tsv', 'w').write('\n'.join(out) + '\n')
for k, n in sorted(c.items()): print(k, n)
