"""apply_props.py SRC.rsp DST.rsp PREFIX [PREFIX ...] : standard proposal files per PREFIX:
 PREFIX-drops.txt   FROM=TO alias lines to remove
 PREFIX-aliases.txt raw rsp lines to add
 PREFIX-objs.txt    obj paths to add
 PREFIX-swaps.txt   old=new obj path (matched by basename) to replace
 PREFIX-remove.txt  obj paths to remove (matched by basename)
 PREFIX-droplines.txt exact rsp lines to remove (e.g. /include:...)
 PREFIX-inserts.txt PREDECESSOR_BASENAME=obj path: insert obj right after the rsp obj with that basename (WARN + append if missing)"""
import sys, os
src, dst, pre = sys.argv[1], sys.argv[2], sys.argv[3:]
rd = lambda f: [x.strip() for x in open(f) if x.strip()] if os.path.exists(f) else []
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../..'))
ab = lambda o: o if os.path.isabs(o.strip('"')) else os.path.join(ROOT, o.strip('"'))  # -objs/-swaps paths may be repo-relative
base = lambda p: p.strip().strip('"').replace(chr(92), '/').rsplit('/', 1)[-1].lower()
out = open(src).read().splitlines(); n = {}
for p in pre:
    drops = {'/alternatename:' + d for d in rd(p + '-drops.txt')}
    swaps = {base(a): b.strip() for a, b in (l.split('=', 1) for l in rd(p + '-swaps.txt'))}
    dl = {x.strip().strip('"') for x in rd(p + '-droplines.txt')}
    out = [l for l in out if l.strip().strip('"') not in dl]
    rem = {base(x) for x in rd(p + '-remove.txt')}
    k = len(out); out = [l for l in out if l.strip('"') not in drops and not (rem and base(l) in rem and l.strip().strip('"').lower().endswith('.obj'))]; n[p + ' drop'] = k - len(out)
    seen = set(); new = []
    for l in out:
        b = base(l)
        if b in swaps and l.strip().strip('"').lower().endswith(('.obj', '.lib')):  # .lib: in-place lib swap keeps link search order (lib2: inserted libs changed placeholder resolution)
            if b in seen: continue
            seen.add(b); l = '"%s"' % ab(swaps[b]).strip('"')
        new.append(l)
    out = new; n[p + ' swap'] = len(seen)
    if set(swaps) - seen: print('WARN', p, 'swaps matched no rsp obj (add via -objs.txt?):', sorted(set(swaps) - seen))
    miss = [o for o in rd(p + '-objs.txt') + [b for b in swaps.values()] if not os.path.exists(ab(o).strip('"'))]
    if miss: sys.exit('ERROR %s: missing obj files %s' % (p, miss[:3]))
    have = set(out); add = [l for l in rd(p + '-aliases.txt') + ['"%s"' % ab(o).strip('"') for o in rd(p + '-objs.txt')] if l not in have]
    out += add; n[p + ' add'] = len(add)
    ni = 0
    for l in rd(p + '-inserts.txt'):
        pb, o = l.split('=', 1); o = '"%s"' % ab(o).strip('"')
        if o in out: continue
        if not os.path.exists(o.strip('"')): sys.exit('ERROR %s: missing obj %s' % (p, o))
        k = next((i for i, x in enumerate(out) if base(x) == pb.lower() and x.strip().strip('"').lower().endswith(('.obj', '.lib'))), None)
        if k is None: print('WARN', p, 'insert predecessor missing, appended:', pb); out.append(o)
        else: out.insert(k + 1, o)
        ni += 1
    n[p + ' insert'] = ni
open(dst, 'w').write('\n'.join(out) + '\n'); print(n)
