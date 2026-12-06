"""precheck_pending.py PREFIX... : seconds-long pre-link check. Every obj a proposal adds (PREFIX-inserts/-objs/-swaps)
must have its undefined externals defined by canonical.rsp objs, the canonical map (libs/CRT/imports) or another
pending obj. Exit 1 lists culprits (obj -> first unresolved) so try.sh stops before a 15-min link.
(playsolo116/117 failed on extern stand-ins this catches.) Symbols from import libs not yet used by canonical
can false-positive: FORCE=1 on try.sh skips this check."""
import sys, os
sys.argv, pre = ['x'], sys.argv[1:]
import extract_fn as E, objdefs, thr5_check
thr5_check._D = thr5_check._D or objdefs.defined(os.path.join(E.H, 'canonical.rsp'))
objs = set()
for p in pre:
    for kind in ('inserts', 'objs', 'swaps'):
        f = os.path.join(E.H, '%s-%s.txt' % (p, kind))
        if os.path.exists(f): objs |= {l.strip().rsplit('=', 1)[-1].strip('"') for l in open(f) if l.strip()}
objs = {o for o in objs if o.lower().endswith('.obj')}
pend = set()
for o in objs:
    if os.path.exists(o): pend |= set(objdefs.syms(o))
bad = []
for o in sorted(objs):
    if not os.path.exists(o): bad.append((o, 'BLOCK obj file missing', True)); continue
    nu = [u for u in objdefs.syms(o, True) if u not in thr5_check._D and u not in E.canon_map() and u not in pend and not u.startswith('__imp_')]
    own = [u for u in nu if '@RBX@' in u or '@G3D@' in u or 'desc_' in u]  # our code: no system/import lib can define it -> sure failure
    if nu: bad.append((o, '%s %d unresolved, e.g. %s' % ('BLOCK' if own else 'warn (lib import?)', len(nu), (own or nu)[0][:70]), bool(own)))
for o, w, _ in bad: print('PRECHECK', os.path.basename(o), w)
print('precheck: %d objs, %d suspect, %d blocking' % (len(objs), len(bad), sum(b for *_, b in bad)))
sys.exit(1 if any(b for *_, b in bad) else 0)
