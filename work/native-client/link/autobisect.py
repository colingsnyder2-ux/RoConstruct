"""autobisect.py NAME PREFIX... : gate all proposal lines of PREFIX(es) via try.sh; on failure split them in halves and gate each half
(recursively) until every line has shipped or is isolated as a culprit (-> rounds-bisect-held.txt). Halves are written as temp
prefixes rounds-bsN-{inserts,objs}. Gate names: NAME, NAMEa, NAMEab, ... Run from link/; meant for a background run."""
import sys, os, subprocess
H = os.path.dirname(os.path.abspath(__file__)); os.chdir(H)
name, pres = sys.argv[1], sys.argv[2:]
items = []
for p in pres:
    for k in ('inserts', 'objs'):
        f = '%s-%s.txt' % (p, k)
        if os.path.exists(f): items += [(k, l.strip()) for l in open(f) if l.strip()]
n = [0]
def gate(gn, its):
    n[0] += 1; pre = 'rounds-bs%d' % n[0]
    for k in ('inserts', 'objs'):
        open('%s-%s.txt' % (pre, k), 'w').write(''.join(l + '\n' for kk, l in its if kk == k))
    out = subprocess.run([__import__('shutil').which('bash'), 'try.sh', gn, pre, '--', 'autobisect %s: %d proposal lines' % (gn, len(its))], capture_output=True, text=True).stdout
    for k in ('inserts', 'objs'): os.remove('%s-%s.txt' % (pre, k))
    open('rounds/bisect-%s.log' % gn, 'w').write(out)  # keep try.sh output: a FAIL without a reason cost a manual rerun
    ok = 'SHIPPED ' in out
    print(gn, len(its), 'SHIPPED' if ok else 'FAIL', flush=True); return ok
def run(gn, its):
    if not its or gate(gn, its): return
    if len(its) == 1:
        open('rounds-bisect-held.txt', 'a').write('%s\t%s\t%s\n' % (gn, its[0][0], its[0][1])); return
    h = len(its) // 2; run(gn + 'a', its[:h]); run(gn + 'b', its[h:])
run(name, items)
