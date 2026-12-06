"""swap_renamed.py RENAME_JSON OUTDIR PREFIX : renamed analog objs (rename.py output) -> insert proposals, same checks as extract_fn
(thr5 non-COMDAT/new-def check, every undefined resolves in canonical). Writes PREFIX-inserts.txt; prints one line per rejection class."""
import sys, os, json, collections
rj, od, pre = sys.argv[1:4]; sys.argv = ['x']
sys.path.insert(0, str(__import__('pathlib').Path(__file__).resolve().parents[3]))
import extract_fn as E, objdefs, thr5_check
thr5_check._D = thr5_check._D or objdefs.defined(os.path.join(E.H, 'canonical.rsp'))
MISSN = {r[3].strip() for r in (l.split('\t') for l in open(os.path.join(E.H, 'rounds', 'missing.tsv'))) if len(r) > 3 and r[1] == 'missing-named'}
c = collections.Counter(); out = []
for a, v in sorted(json.load(open(rj)).items()):
    if v.get('status') != 'renamed': continue
    s, o = v['symbol'], os.path.abspath(os.path.join(od, a + '.obj'))
    if s.startswith('func_') or not os.path.exists(o): c['address-named or no obj'] += 1; continue
    if os.environ.get('HELPERS'):  # analog kept its comdat helpers: drop every one canonical already defines (canonical's winner stays), keep new ones
        import roc.rebuild as RB
        d = open(o, 'rb').read(); ks = {s} | {x for x in objdefs.syms(o) if x not in thr5_check._D and x not in E.canon_map()}
        o2 = o[:-4] + '.s.obj'; open(o2, 'wb').write(RB.strip_symbols(d, keep=ks)); o = o2
    nc, notc = thr5_check.check(o)
    if nc: c['non-COMDAT dup'] += 1; continue
    notc = [x for x in notc if not x.startswith(('__real@', '??_C@', '__xmm@')) and not (x == s or s.startswith('?') and '@@' in s[2:] and '??' + s[1:s.index('@@', 2) + 2] in x)]  # content-named constants + own local statics: the original had them too
    if os.environ.get('HELPERS'): notc = [x for x in notc if '?$' not in x and x not in MISSN]  # template helpers + named missing originals (out of line at a known 2008 address)  # new template-instantiation helpers (out of line in the original)
    if notc: c['defines names canonical lacks (%s)' % notc[0][:4]] += 1; continue
    if [u for u in objdefs.syms(o, True) if u not in thr5_check._D and u not in E.canon_map()]: c['unresolved'] += 1; continue
    fd = E.first_definer(s)
    if not fd: c['no canonical definer'] += 1; continue
    out.append('%s=%s' % (fd[2], o)); c['OK'] += 1
open(os.path.join(E.H, pre + '-inserts.txt'), 'w').write('\n'.join(out) + '\n')
for k, n in c.most_common(): print(k, n)
