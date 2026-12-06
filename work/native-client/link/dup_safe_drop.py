"""python dup_safe_drop.py [DUPDIR=../../../out/one-build/link/dup4] [MAP=../../../out/one-build/run/playsolo37.map]
Reads DUPDIR/dup-pairs.tsv (dup_report.py). Ignored obj with NO symbol in the link map (all its symbols lost/shadowed)
is safe to drop whole -> dup4-remove.txt + dup4-drops-objs.txt (rsp paths). Others need source fixes (layout source lists)."""
import re, sys, os, collections
root = os.path.dirname(os.path.abspath(__file__))
D = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else os.path.join(root, '../../../out/one-build/link/dup4'))
M = sys.argv[2] if len(sys.argv) > 2 else os.path.join(root, '../../../out/one-build/run/playsolo37.map')
rsp = collections.defaultdict(list)
for l in open(os.path.join(root, 'canonical.rsp'), errors='replace'):
    l = l.strip().strip('"')
    if l.lower().endswith('.obj') and not l.startswith('/'): rsp[os.path.basename(l)].append(l)
used = collections.Counter(); seen = False
for l in open(M, errors='replace'):
    if 'Publics by Value' in l: seen = True; continue
    if seen:
        p = l.split()
        if len(p) >= 4 and p[0].startswith('0001:') or len(p) >= 4 and re.match(r'^[0-9a-f]{4}:', p[0]): used[p[-1]] += 1
ign = collections.defaultdict(lambda: [0, set()])
for l in list(open(os.path.join(D, 'dup-pairs.tsv')))[1:]:
    n, kept, o, c = l.split('\t')[:4]; ign[o][0] += int(n); ign[o][1].add(c)
drops, fix, amb = [], [], 0
for o, (n, cs) in ign.items():
    if o not in rsp or '(' in o: continue          # lib members / non-rsp objs: skip
    if cs != {'drop-candidate'}: continue           # only pure drop-candidate objs
    if used[o]: fix.append((n, o, used[o]))
    elif len(rsp[o]) == 1: drops.append((n, rsp[o][0]))
    else: amb += 1
open(os.path.join(root, 'dup4-remove.txt'), 'w').write(''.join(p + '\n' for _, p in drops))
open(os.path.join(root, 'dup4-drops-objs.txt'), 'w').write(''.join(p + '\n' for _, p in drops))
fix.sort(reverse=True)
print('safe drop objs', len(drops), 'dups removed', sum(n for n, _ in drops), 'ambiguous', amb)
print('need source fix objs', len(fix), 'dups', sum(n for n, _, _ in fix))
for n, o, u in fix[:20]: print(n, u, o)
