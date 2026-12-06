"""apply_props.py SRC.rsp DST.rsp PREFIX : apply PREFIX-drops.txt (FROM=TO), PREFIX-aliases.txt (raw rsp lines), PREFIX-objs.txt (obj paths)."""
import sys, os
src, dst, p = sys.argv[1:4]
rd = lambda f: [x.strip() for x in open(f)] if os.path.exists(f) else []
drops = {'/alternatename:' + d for d in rd(p + '-drops.txt') if d}
out = [l for l in open(src).read().splitlines() if l.strip('"') not in drops]
have = set(out)
for l in rd(p + '-aliases.txt') + ['"%s"' % o.strip('"') for o in rd(p + '-objs.txt') if o]:
    if l and l not in have: out.append(l)
open(dst, 'w').write('\n'.join(out) + '\n')
print('drops', len(open(src).read().splitlines()) - len([l for l in out if l in set(open(src).read().splitlines())]), 'lines', len(out))
