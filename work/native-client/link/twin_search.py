"""twin_search.py EXE MAP : missing originals with no src/2008-06 analog -> nearest ORIGINAL function (same mnemonic shape) that has a
server-exact analog. A twin (other template instantiation / copy) source is a starting point for the missing one. -> rounds/twins.tsv"""
import sys, os, difflib, collections, bisect
exe, mp = sys.argv[1], sys.argv[2]; sys.argv = [sys.argv[0], exe, mp, r'(?!)']
import bodydiff_check as B
S = os.path.join(str(B.R), 'src', '2008-06')
def ex(a): p = os.path.join(S, '%08x.cpp' % a); return os.path.exists(p) and 'from server: 100%' in open(p, errors='replace').read(200)
def mn(a):
    j = bisect.bisect_right(B.codes, a)
    try: return [x.split(' ')[0] for x in B.norm(B.gb, B.gbase, a, min(B.codes[j] if j < len(B.codes) else a + 0x400, a + 0x1500))]
    except Exception: return None
pool = collections.defaultdict(list)
for a in B.codes:
    if ex(a):
        m = mn(a)
        if m and len(m) >= 3: pool[len(m)].append((a, m))
vt = {l.split('\t')[0] for l in open('rounds/missing-vt.tsv') if l.strip()}
c = collections.Counter(); out = []
for l in open('rounds/missing.tsv'):
    if not l.strip(): continue
    a = int(l.split('\t')[0], 16)
    if '%08x' % a in vt or ex(a): continue
    m = mn(a); best = (0, 0)
    for n in range(int(len(m) * .9), int(len(m) * 1.1) + 2):
        for b, o in pool.get(n, ()):
            sm = difflib.SequenceMatcher(None, m, o, autojunk=False)
            if sm.quick_ratio() > best[0]:
                r = sm.ratio()
                if r > best[0]: best = (r, b)
    k = 'twin>=0.95' if best[0] >= .95 else 'twin 0.85-0.95' if best[0] >= .85 else 'none'
    c[k] += 1; out.append('%08x\t%.3f\t%08x\t%s\t%s' % (a, best[0], best[1], k, l.split('\t')[3].strip()[:60]))
open('rounds/twins.tsv', 'w').write('\n'.join(out) + '\n')
for k, n in c.most_common(): print(k, n)
