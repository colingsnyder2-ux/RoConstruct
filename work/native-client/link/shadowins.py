"""shadowins.py TAG FILE... : rounds-TAG-inserts.txt placing each compiled native obj (out/one-build/native-sources/cand/TAG/
FILE.obj, FILE = native-classes stem listed in rounds/shadow.tsv) right before the obj that currently wins its symbol, so the
native COMDAT wins. Then: bash quick.sh TAG rounds-TAG. Run shadow.py and cand_compile.py TAG first."""
import sys, os, ntpath
tag, keep = sys.argv[1], set(sys.argv[2:])
rsp = [l.strip().strip('"') for l in open('canonical.rsp')]
base = lambda p: ntpath.basename(p).lower()
idx = {base(l): i for i, l in enumerate(rsp) if l.lower().endswith('.obj')}
out = {}
for l in open(os.environ.get('SHADOW_IN', 'rounds/shadow.tsv')):
    a, s, w, f = l.rstrip('\n').split('\t')
    if keep and f not in keep: continue
    i = idx.get(w.lower())
    if i is None: print('winner not an rsp obj, skipped:', w, f); continue
    if f not in out or i < out[f]: out[f] = i  # earliest winner of all this file's rows (12-07: Y1 lost 2 rows to a later winner)
out = {f: '%s=out/one-build/native-sources/cand/%s/%s.obj' % (base(rsp[i - 1]), tag, f) for f, i in out.items()}
open('rounds-%s-inserts.txt' % tag, 'w').write(''.join(v + '\n' for v in out.values())); print(len(out), 'inserts -> rounds-%s-inserts.txt' % tag)
