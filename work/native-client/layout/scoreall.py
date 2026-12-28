"""scoreall.py HOME EDIT.py [SHOW-REGEX]: one compile, then every function of the edited file against the shipped client.
Prints functions that are not exact (diff lines, address) and those that changed from the last gate; with SHOW-REGEX also the diff.
When the edit has <<<a|||b>>> choices and SHOW-REGEX is given, every combination (first 400) is compiled (no shared header snapshot: it changes the code) on ROC_J threads and ranked by the
diff lines of the matching functions; the best text goes to EDIT.py.txt."""
import sys, re, itertools; sys.path[:0] = [__import__('os').path.dirname(__import__('os').path.abspath(__file__))]
import fold, exact; from concurrent.futures import ThreadPoolExecutor
h = (sys.argv[1] if sys.argv[1].startswith('libraries/') else 'client/' + sys.argv[1]) + '.cpp'; show = sys.argv[3] if len(sys.argv) > 3 else None; C = fold.comp()
base, src = (fold.L / h).read_bytes().decode('latin-1').replace('\r\n', '\n'), open(sys.argv[2]).read(); HOLE = re.compile(r'<<<(.*?)>>>', re.S)
save = lambda t: open(sys.argv[2] + '.txt', 'w', encoding='latin-1').write(t); errs = lambda e: '\n'.join(re.sub(r'^.*?\((\d+)\) : ', r'\1: ', x)[:220] for x in e.splitlines() if 'error' in x)


def text(s):
    g = {'t': base, 're': re, 'C': C, 'h': h}
    def rep(x, y): assert g['t'].count(x) == 1, (g['t'].count(x), x[:60]); g['t'] = g['t'].replace(x, y)
    def add(x): g['t'] = g['t'].rstrip('\n') + '\n\n' + x + '\n'
    g.update(rep=rep, add=add); exec(s, g); return g['t'], g.get('flags') or C.flags(h)      # the edit may set flags = '...'


def fill(pick):
    it = iter(pick); return HOLE.sub(lambda m: next(it), src)


axes = [m[1].split('|||') for m in HOLE.finditer(src)]; combos = list(itertools.islice(itertools.product(*axes), 400))
if len(combos) > 1 and show:
    T = [text(fill(c)) for c in combos]
    with ThreadPoolExecutor(int(__import__('os').environ.get('ROC_J',6))) as ex: M = list(ex.map(lambda x: C(h, *x), T))
    res = []
    for i, (m, e) in enumerate(M):
        n = 10 ** 6 if m is None else sum(len(exact.diff(m, f, int(exact.ADDR[f], 16))) for f in m.funcs() if f in exact.ADDR and re.search(show, f)); res.append((n, i))
    res.sort(); print(len(combos), 'variants, best:')
    for n, i in res[:24]: print('%6d' % n, [axes[k].index(v) for k, v in enumerate(combos[i])], errs(M[i][1])[:200] if M[i][0] is None else '')
    pick = combos[res[0][1]]
else: pick = combos[0]
t, fl = text(fill(pick)); save(t); m, e = C(h, t, fl)
if m is None: sys.exit(errs(e))
q = fold.OBJ / fold.on(h); old = {fold.Coff.norm(k): v[0] for k, v in fold.Coff(q).funcs().items()} if q.exists() else {}; n = x0 = 0
for f, (hh, sel, sec) in sorted(m.funcs().items()):
    if not sec.startswith('.text') or f[0] in '$_': continue
    n += 1; a = exact.ADDR.get(f); new = old.get(fold.Coff.norm(f)) != hh
    if a is None:
        if new and not show: print('no address', f[:150])
        continue
    d = exact.diff(m, f, int(a, 16)); x0 += not d
    if d or new: print('%4d %s %s%s' % (len(d), a, 'changed ' if new else '', f[:120]))
    if show and d and re.search(show, f): print('\n'.join('       ' + l for l in d[:40]))
print(x0, 'exact of', n)
