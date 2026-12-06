"""prune_shipped.py PREFIX... : drop proposal lines (inserts/objs) whose obj is already in canonical.rsp or held in a *.hold.txt. One summary line per file."""
import sys, os, glob
can = open('canonical.rsp').read().lower(); hold = ''.join(open(f).read() for f in glob.glob('*.hold.txt')).lower()
for p in sys.argv[1:]:
    for k in ('inserts', 'objs'):
        f = '%s-%s.txt' % (p, k)
        if not os.path.exists(f): continue
        L = [l for l in open(f) if l.strip()]; K = [l for l in L if l.strip().rsplit('=', 1)[-1].lower() not in can and l.strip().lower() not in hold]
        open(f, 'w').writelines(K); print('%s: %d -> %d' % (f, len(L), len(K)))
