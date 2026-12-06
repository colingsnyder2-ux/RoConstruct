"""proposal_check.py PREFIX...: warn on -aliases lines whose FROM is already defined by an obj (alias never applies)
or whose TO no obj defines (canonical + PREFIX -objs/-swaps new objs). Uses objdefs cache (~3 s)."""
import os, re, sys, objdefs
d = objdefs.defined('canonical.rsp'); new = set()
rd = lambda f: [x.strip() for x in open(f) if x.strip()] if os.path.exists(f) else []
for p in sys.argv[1:]:
    for o in rd(p + '-objs.txt') + [l.split('=', 1)[1] for l in rd(p + '-swaps.txt')]:
        o = o.strip('"')
        if os.path.exists(o): new |= set(objdefs.syms(o))
for p in sys.argv[1:]:
    for l in rd(p + '-aliases.txt'):
        m = re.match(r'"?/alternatename:([^=]+)=(.*?)"?$', l)
        if not m: continue
        f, t = m.groups()
        if f in d: print('WARN %s: FROM defined by an obj, alias is a no-op: %s' % (p, f[:80]))
        if t not in d and t not in new: print('WARN %s: TO not defined by any obj (chain/unresolved): %s' % (p, t[:80]))
