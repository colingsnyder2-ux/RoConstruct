"""trytext.py HOME FRAG[,FRAG] EDIT.py OUTDIR [FLAGS]: test a hand-merged file. EDIT.py gets the home's text as `t` (and `rep(old, new)`,
which must match exactly once, and `add(text)` at the end of the file) and leaves the merged text in `t`. Compares every function the
home and the fragments own (names may change: finish.find) and prints instruction differences; writes OUTDIR/op.json when all agree.
FLAGS are appended to the home's; -X removes flag X. <<<a|||b>>> in EDIT.py: every combination is tried, the best is printed."""
import contextlib, difflib, io, itertools, json, re, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import finish, fold, trysrc
from hand import dis


def main(home, frags, edit, outd, extra=''):
    s = Path(edit).read_text(encoding='utf-8'); ch = [x.split('|||') for x in re.findall(r'<<<(.*?)>>>', s, re.S)]; best = None
    for c in itertools.islice(itertools.product(*ch), 200):
        i = iter(c); b = io.StringIO()
        with contextlib.redirect_stdout(b): n = one(home, frags, re.sub(r'<<<.*?>>>', lambda m: next(i), s, flags=re.S), outd, extra)
        k = n, b.getvalue().count('\n    ')
        if best is None or k < best[0]: best = k, c, b.getvalue()
        if ch: print(k, end=' ', flush=True)
        if not k[0]: break
    if ch: print('\nbest', best[0], best[1])
    print(best[2]); return best[0][0]


def one(home, frags, edit, outd, extra):
    h = 'client/%s.cpp' % home; fs = ['client/%s.cpp' % f for f in frags.split(',') if f]; g = {'t': (fold.L / h).read_bytes().decode('latin-1').replace('\r\n', '\n')}
    def rep(a, b):
        assert g['t'].count(a) == 1, (g['t'].count(a), a[:80]); g['t'] = g['t'].replace(a, b)
    def add(x): g['t'] = g['t'].rstrip('\n') + '\n\n' + x.strip('\n') + '\n'
    g.update(rep=rep, add=add); exec(edit, g); C = fold.comp(); fl = C.flags(h)
    for x in extra.split(): fl = fl.replace(x[1:], '') if x[0] == '-' else fl + ' ' + x
    out = Path(outd); out.mkdir(parents=True, exist_ok=True); tf = out / fold.on(h).replace('.obj', ''); tf.write_bytes(g['t'].encode('latin-1')); m, e = C(h, g['t'], fl)
    if m is None: print('COMPILE', *[re.sub(r'^.*?\((\d+)\) : ', r'\1: ', x)[:240] for x in e.splitlines() if 'error' in x][:14], sep='\n  '); return 99
    bad = 0; mm = {}; fold.copies('')
    for f in [h, *fs]:
        O = fold.Coff(fold.OBJ / fold.on(f))
        for x in O.strong():
            if f != h and fold.Coff.norm(x) not in fold.LIVE: continue      # the link drops it: nobody calls the fragment's copy
            ys = finish.find(m, x) or [y for y in m.defs if y == x]
            if not ys: print('not emitted', x[:120]); bad += 1; continue
            a, b = trysrc.body(O, x), trysrc.body(m, ys[0]); mm[x] = ys[0]
            if a[0] != b[0]:
                bad += 1; d = [l for l in difflib.unified_diff(dis(a[0]), dis(b[0]), 'want', 'got', lineterm='', n=0) if l[:2] != '@@']; print('DIFF %s got %d want %d' % (x[:90], len(b[0]), len(a[0])), *d[2:40], sep='\n    ')
            for u, v in zip(a[1], b[1]):
                if finish.soft(u[1]) != finish.soft(v[1]): print('target in %s: %s -> %s' % (x[:40], u[1][:100], v[1][:100]))
            if x != ys[0]: print('renamed', x, '->', ys[0])
    # inline copies and everything else the home had
    b2, _ = fold.differs(m, [fold.ofuncs(h)[0]]); b2 = [n for n in b2 if n not in mm]
    if b2: print('home changes', *b2[:12], sep='\n    ')
    if not bad and not b2:
        json.dump([{'op': 'fold', 'into': h, 'from': fs, 'why': {f: 'hand merge on the real classes' for f in fs}, 'text': str(tf.resolve()), 'flags': fl, **({'before': fold.AT} if fold.AT else {})}], open(out / 'op.json', 'w'), indent=1); print('OK', out / 'op.json')
    return bad + bool(b2)


if __name__ == '__main__': main(*sys.argv[1:])
