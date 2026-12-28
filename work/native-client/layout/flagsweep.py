"""flagsweep.py LIST OUT [variants]: try single defines/flags (or every header variant) on each file with inexact functions.
LIST: inex.py/pairfind.py rows (file, symbol, diff lines, ...). Prints options that improve a listed function, with the change over the whole file."""
import sys, re, collections; sys.path[:0] = ['work/native-client/layout']; import fold, exact; from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
C = fold.comp(); L = Path('rebuild/2008-06/layout/client'); want = collections.defaultdict(set)
for f in sys.argv[1].split(','):
    for l in open(f):
        p = l.rstrip('\n').split('\t')
        if int(p[2]) > 0: want[p[0]].add(p[1])
if len(sys.argv) > 3: O = [('+', '/I{headers}/variants/' + d.name) for d in sorted(Path('rebuild/2008-06/native-headers/variants').iterdir()) if d.is_dir()]
else:
    O = [('+', '/D' + d) for d in '''RBX_PROFILING_MARK_NOINLINE NATIVE_KERNEL_STAGE_NUMBERING NATIVE_WORLD_LAYOUT NATIVE_PRIMITIVE_NATIVE_BODY NATIVE_CLUMP_DECL
NATIVE_REPLICATOR_NO_STATS_ITEM ROC_CHILDADDED_IMPLICIT_COPY NATIVE_SIMJOB_PENDING BODY_HEADER_GRANTS_KERNEL_ACCESS _SECURE_SCL=0 _HAS_ITERATOR_DEBUGGING=0'''.split()]
    O += [('+', '/fp:fast'), ('-', '/fp:fast'), ('+', '/fp:precise'), ('+', '/Oi'), ('+', '/Oi-'), ('+', '/Ob1'), ('+', '/Os'), ('+', '/Ot'), ('+', '/Oy-'), ('+', '/EHa'), ('+', '/GS')]


def score(h, t, fl):
    m, e = C('client/' + h, t, fl)
    return None if m is None else {n: len(exact.diff(m, n, int(exact.ADDR[n], 16))) for n in m.funcs() if n in exact.ADDR and not n.startswith('__')}


def job(a):
    h, t, fl, b, (s, o) = a
    if (s == '+') == (o in fl.split()): return None
    # an include variant has to come first to win; a flag has to come last
    r = score(h, t, fl.replace(' ' + o, '') if s == '-' else (o + ' ' + fl if o.startswith('/I') else fl + ' ' + o))
    if not r: return None
    g = [(n, b[n], r[n]) for n in want[h] if n in r and n in b and r[n] < b[n]]
    return (h, s + o, sum(r.values()) - sum(b.values()), sum(r[n] > b.get(n, 10 ** 6) for n in r), g) if g else None


W = []
for h in want:
    t = (L / h).read_text(encoding='latin-1').replace('\r\n', '\n') if (L / h).exists() else None
    if t is None: continue
    fl = C.flags('client/' + h); b = score(h, t, fl)
    if b: W += [(h, t, fl, b, o) for o in O]
print(len(W), 'compiles', flush=True)
with ThreadPoolExecutor(3) as ex, open(sys.argv[2], 'w') as f:
    for r in ex.map(job, W):
        if r: print(r[0], r[1], 'file %+d' % r[2], 'worse %d' % r[3], *['%s %d>%d' % (n[:60], x, y) for n, x, y in r[4]], sep='\t', file=f, flush=True)
