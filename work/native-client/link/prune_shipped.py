"""prune_shipped.py PREFIX... : drop proposal lines (inserts/objs) already shipped or held: same obj path in canonical.rsp, the same
ORIGINAL ADDRESS already linked from any renamed/analog dir (ADDR[.prefix].s.obj), or listed in a *.hold.txt. One summary line per file."""
import sys, os, re, glob
can = open('canonical.rsp').read().lower(); hold = ''.join(open(f).read() for f in glob.glob('*.hold.txt')).lower()
shipped = set(re.findall(r'[\\/]([0-9a-f]{8})\.(?:[a-z0-9-]+\.)?s\.obj', can))
heldad = set(re.findall(r'\b([0-9a-f]{8})\b', hold))
def addr(l): m = re.match(r'([0-9a-f]{8})\.', os.path.basename(l.strip().rsplit('=', 1)[-1]).lower()); return m and m[1]
for p in sys.argv[1:]:
    for k in ('inserts', 'objs'):
        f = '%s-%s.txt' % (p, k)
        if not os.path.exists(f): continue
        L = [l for l in open(f) if l.strip()]
        K = [l for l in L if l.strip().rsplit('=', 1)[-1].lower() not in can and l.strip().lower() not in hold and not (addr(l) and (addr(l) in shipped or addr(l) in heldad))]
        open(f, 'w').writelines(K); print('%s: %d -> %d' % (f, len(L), len(K)))
