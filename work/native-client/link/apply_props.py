"""apply_props.py SRC.rsp DST.rsp PREFIX [PREFIX ...] : standard proposal files per PREFIX:
 PREFIX-drops.txt   FROM=TO alias lines to remove
 PREFIX-aliases.txt raw rsp lines to add
 PREFIX-objs.txt    obj paths to add
 PREFIX-swaps.txt   old=new obj path (matched by basename) to replace
 PREFIX-remove.txt  obj paths to remove (matched by basename)
 PREFIX-droplines.txt exact rsp lines to remove (e.g. /include:...)"""
import sys, os
src, dst, pre = sys.argv[1], sys.argv[2], sys.argv[3:]
rd = lambda f: [x.strip() for x in open(f) if x.strip()] if os.path.exists(f) else []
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
        if b in swaps and l.strip().strip('"').lower().endswith('.obj'):
            if b in seen: continue
            seen.add(b); l = '"%s"' % swaps[b]
        new.append(l)
    out = new; n[p + ' swap'] = len(seen)
    if set(swaps) - seen: print('WARN', p, 'swaps matched no rsp obj (add via -objs.txt?):', sorted(set(swaps) - seen))
    miss = [o for o in rd(p + '-objs.txt') + [b for b in swaps.values()] if not os.path.exists(o.strip('"'))]
    if miss: sys.exit('ERROR %s: missing obj files %s' % (p, miss[:3]))
    have = set(out); add = [l for l in rd(p + '-aliases.txt') + ['"%s"' % o.strip('"') for o in rd(p + '-objs.txt')] if l not in have]
    out += add; n[p + ' add'] = len(add)
open(dst, 'w').write('\n'.join(out) + '\n'); print(n)
