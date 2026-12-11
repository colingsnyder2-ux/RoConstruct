"""datadiff.py A B : data symbols whose exact/non-exact status differs between rounds/datascan-A.tsv and -B.tsv (12-07 audit:
replaces ad-hoc diffs; one inline grep -P dumped 440 KB). Prints counts, then up to 15 rows each way."""
import sys
def s(g): return {tuple(l.split('\t')[:2]): l.split('\t')[4].strip() for l in open('rounds/datascan-%s.tsv' % g) if l.count('\t') >= 4}
a, b = s(sys.argv[1]), s(sys.argv[2]); bad = lambda v: v not in ('exact', 'unmapped', None)
worse = [k for k in set(a) | set(b) if not bad(a.get(k)) and bad(b.get(k))]; better = [k for k in set(a) | set(b) if bad(a.get(k)) and not bad(b.get(k))]
print('worse', len(worse), 'better', len(better))
for n, L in (('-', worse), ('+', better)):
    for k in sorted(L)[:15]: print(n, k[0][:80], k[1], a.get(k), '->', b.get(k))
