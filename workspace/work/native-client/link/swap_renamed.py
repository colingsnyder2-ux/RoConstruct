"""swap_renamed.py RENAME_JSON OUTDIR PREFIX : renamed analog objs (rename.py output) -> insert proposals, same checks as extract_fn
(thr5 non-COMDAT/new-def check, every undefined resolves in canonical). Writes PREFIX-inserts.txt; prints one line per rejection class."""
import sys, os, json, collections
rj, od, pre = sys.argv[1:4]; sys.argv = ['x']
sys.path.insert(0, str(__import__('pathlib').Path(__file__).resolve().parents[3]))
import extract_fn as E, objdefs, thr5_check
thr5_check._D = thr5_check._D or objdefs.defined(os.path.join(E.H, 'canonical.rsp'))
MISSN = {r[3].strip() for r in (l.split('\t') for l in open(os.path.join(E.H, 'rounds', 'missing.tsv'))) if len(r) > 3 and r[1] == 'missing-named'}
CANON = {l.strip().strip('"').lower() for l in open(os.path.join(E.H, 'canonical.rsp'))}
c = collections.Counter(); out = []; adds = []; NEED = {}
MISSA = {l.split('	')[0] for l in open(os.path.join(E.H, 'rounds', 'missing.tsv')) if l.strip()}
PEND = set()  # PAIR=1: defs of every renamed obj in this set resolve each other (referrer swap + missing callee add land together)
if os.environ.get('PAIR'):
    for a, v in json.load(open(rj)).items():
        if v.get('status') == 'renamed' and os.path.exists(os.path.join(od, a + '.obj')): PEND |= set(objdefs.syms(os.path.abspath(os.path.join(od, a + '.obj'))))
for a, v in sorted(json.load(open(rj)).items()):
    if v.get('status') != 'renamed': continue
    s, o = v['symbol'], os.path.abspath(os.path.join(od, a + '.obj'))
    if not os.path.exists(o) or s.startswith('func_') and not (os.environ.get('PAIR') and a in MISSA): c['address-named or no obj'] += 1; continue
    if os.environ.get('HELPERS'):  # analog kept its comdat helpers: drop every one canonical already defines (canonical's winner stays), keep new ones
        import roc.rebuild as RB
        d = open(o, 'rb').read(); ks = {s} | {x for x in objdefs.syms(o) if x not in thr5_check._D and x not in E.canon_map()}
        o2 = o[:-4] + '.%s.s.obj' % pre  # per-prefix name: a rerun must never rewrite an obj canonical already links (playsolo126)
        if o2.lower() in CANON: raise SystemExit('refusing to overwrite canonical obj ' + o2)
        open(o2, 'wb').write(RB.strip_symbols(d, keep=ks)); o = o2
    import subprocess  # call-site guard: every original call site must pair with an obj call reloc (an in-section call to a toy helper broke walk: 005d9a50)
    mc = subprocess.run([sys.executable, os.path.join(E.H, 'mined_calls_check.py'), a], capture_output=True, text=True, cwd=str(E.R)).stdout
    if 'cannot pair' in mc or 'MISMATCH' in mc and ' 0 MISMATCH' not in mc: c['call sites unpaired/mismatch'] += 1; continue
    nc, notc = thr5_check.check(o)
    if nc: c['non-COMDAT dup'] += 1; continue
    notc = [x for x in notc if not x.startswith(('__real@', '??_C@', '__xmm@')) and not (x == s or s.startswith('?') and '@@' in s[2:] and '??' + s[1:s.index('@@', 2) + 2] in x)]  # content-named constants + own local statics: the original had them too
    if os.environ.get('HELPERS'): notc = [x for x in notc if '?$' not in x and x not in MISSN]  # template helpers + named missing originals (out of line at a known 2008 address)  # new template-instantiation helpers (out of line in the original)
    if os.environ.get('PAIR') and a in MISSA and not notc and s not in thr5_check._D:  # missing original: its own symbol (+ own statics/constants) is the only new def
        if [u for u in objdefs.syms(o, True) if u not in thr5_check._D and u not in E.canon_map() and u not in PEND]: c['add: unresolved'] += 1; continue
        adds.append(o); c['ADD missing'] += 1; NEED[o] = None; continue
    if notc: c['defines names canonical lacks (%s)' % notc[0][:4]] += 1; continue
    if [u for u in objdefs.syms(o, True) if u not in thr5_check._D and u not in E.canon_map() and u not in PEND]: c['unresolved'] += 1; continue
    fd = E.first_definer(s)
    if os.environ.get('LIBADD') and not fd and s.startswith('?') and s in E.canon_map():  # opt-in only: playsolo128 failed (lib-member defs can be non-COMDAT, and an added obj changes which members get pulled -> lost ??_EBadConversion)
        adds.append(o); c['ADD over lib comdat'] += 1; NEED[o] = None; continue
    if not fd: c['no canonical definer'] += 1; continue
    out.append('%s=%s' % (fd[2], o)); c['OK'] += 1; NEED[o] = '%s=%s' % (fd[2], o)
while True:  # fixpoint: an accepted obj may rely only on canonical + other ACCEPTED objs (PEND held rejected ones too)
    acc = set().union(*[set(objdefs.syms(x)) for x in NEED]) if NEED else set()
    bad = [x for x in NEED if [u for u in objdefs.syms(x, True) if u not in thr5_check._D and u not in E.canon_map() and u not in acc]]
    if not bad: break
    for x in bad:
        if NEED[x] in out: out.remove(NEED[x])
        if x in adds: adds.remove(x)
        del NEED[x]; c['dropped: needs a rejected obj'] += 1
if adds: open(os.path.join(E.H, pre + '-objs.txt'), 'w').write('\n'.join(adds) + '\n')
open(os.path.join(E.H, pre + '-inserts.txt'), 'w').write('\n'.join(out) + '\n')
for k, n in c.most_common(): print(k, n)
