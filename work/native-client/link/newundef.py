"""newundef.py NAME: unresolved symbols in NAME's link that canonical's link lacks, each with its referencing obj and the
proposal prefix that added that obj (PREFIX-objs/swaps/inserts files). Replaces the manual diff+grep bisect (12-06 audit)."""
import re, sys, os, glob
H = os.path.dirname(os.path.abspath(__file__)); L = os.path.join(H, '../../../out/one-build/link')
def us(n):
    t = open(os.path.join(L, n + '.link.log'), errors='replace').read(); d = {}
    for m in re.finditer(r'^(.*?) : error LNK20\d\d: unresolved external symbol (?:"[^"]*" \((\S+?)\)|(\S+))', t, re.M): d.setdefault(m[2] or m[3], m[1].strip())
    return d
can = open(os.path.join(H, 'canonical.gate')).read().split()[1]
a, b = us(can), us(sys.argv[1])
src = {}
for f in glob.glob(os.path.join(H, '*-objs.txt')) + glob.glob(os.path.join(H, '*-swaps.txt')) + glob.glob(os.path.join(H, '*-inserts.txt')):
    pre = os.path.basename(f).rsplit('-', 1)[0]
    for l in open(f, errors='replace'): src.setdefault(os.path.basename(l.strip().split('=')[-1].strip('"')).lower(), pre)
for s in sorted(set(b) - set(a)):
    o = re.sub(r'^.*\((.*)\)$', r'\1', b[s]); print(s[:90], '<-', o, '[%s]' % src.get(os.path.basename(o).lower(), '?'))
