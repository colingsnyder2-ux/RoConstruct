"""defake.py OUT_DIR [REL...]: replace a unit's private copy of a known class by the shared header that defines it. All copies at once
first, then one at a time, for each header that defines the class. Kept only when every strong function has the same code bytes
(relocations masked; struct/class spelling of the targets may change to the real one). Writes OUT_DIR/ops.json ("text" ops)."""
import collections, itertools, json, re, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold, finish, trysrc
H = fold.ROOT / 'rebuild/2008-06/native-headers'
CLS = re.compile(r'(?:template ?<[^>]*> ?)?(?:class|struct) (\w+)\b([^;(){]*)\{')


def headers():
    d = collections.defaultdict(list)
    for p in sorted(H.rglob('*.h'), key=lambda p: (len(p.parts), str(p))):
        if 'variants' in p.parts or 'shadow' in str(p) or p.stat().st_size > 400000: continue
        t = p.read_text(encoding='latin-1')
        for m in re.finditer(r'(?m)^\s*(?:class|struct)\s+(\w+)\b[^;(){]*\{', t): d[m[1]].append(p.relative_to(H).as_posix())
    for r in ('tools/libs/g3d-6.09/source/include/G3D',):
        for p in (fold.ROOT / r).glob('*.h'):
            for m in re.finditer(r'(?m)^\s*class\s+(\w+)\b[^;(){]*\{', p.read_text(encoding='latin-1')): d[m[1]].append('<G3D/%s>' % p.name)
    return d


def rank(x, h):
    s = Path(h.strip('<>')).stem.casefold(); return (s != x.casefold(), s != (x + '2008').casefold(), h.count('/'), len(h))


def fakes(ls, D):
    r = collections.defaultdict(list)
    for a, z, t in fold.blocks(ls):
        m = CLS.match(t)
        if m and m[1] in D:
            while a and re.match(r'\s*//', ls[a - 1]) and 'native-flags' not in ls[a - 1]: a -= 1
            r[m[1]].append((a, z))
    return r


def build(ls, F, pick):
    drop = {i for x in pick for a, z in F[x] for i in range(a, z + 1)}; t = '\n'.join(l for i, l in enumerate(ls) if i not in drop); q = ''
    while q != t: q = t; t = re.sub(r'(?m)^[ \t]*namespace(?: \w+)?\s*\{\s*\}[ \t]*\n', '', t)
    have = {fold.key(l) for l in t.split('\n') if fold.INC.match(l)}; inc = [l for l in dict.fromkeys('#include %s' % (h if h[0] == '<' else '"%s"' % h) for h in pick.values() if h) if fold.key(l) not in have]
    q = t.split('\n'); z = fold.leading(t).count('\n') or 1; return re.sub(r'\n{3,}', '\n\n', '\n'.join(q[:z] + inc + q[z:]))


def good(C, u, t, O):
    m, e = C(u, t, C.flags(u))
    if m is None: return False
    for x in O.strong():
        y = finish.find(m, x)
        if not y or not finish.same(O, x, m, y[0]): return False
    return all(n in {fold.Coff.norm(k) for k in m.defs} for n, v in ((fold.Coff.norm(k), v) for k, v in O.funcs().items()) if v[0] == 'data')


def work(it):
    u, D = it; C = fold.comp(); t = (fold.L / u).read_bytes().decode('latin-1'); ls = t.replace('\r\n', '\n').split('\n'); F = fakes(ls, D); O = fold.Coff(fold.OBJ / fold.on(u)); done = []; n = 0
    if not F: return u, None, [], 0
    full = {x: sorted(D[x], key=lambda h: rank(x, h)) for x in F}
    if good(C, u, build(ls, F, {x: None for x in F}), O): return u, build(ls, F, {x: None for x in F}), list(F), len(F)      # never used
    if good(C, u, build(ls, F, {x: h[0] for x, h in full.items()}), O): return u, build(ls, F, {x: h[0] for x, h in full.items()}), list(F), len(F)
    cur = ls
    for x in sorted(F, key=lambda x: sum(b - a for a, b in F[x])):
        for h in [None] + full[x][:4]:
            G = fakes(cur, D)
            if x not in G or n > 60: break
            n += 1; q = build(cur, G, {x: h})
            if good(C, u, q, O): cur = q.split('\n'); done.append(x); break
    return u, '\n'.join(cur) if done else None, done, len(F)


if __name__ == '__main__':
    from concurrent.futures import ProcessPoolExecutor
    import ctypes; ctypes.windll.kernel32.SetPriorityClass(ctypes.c_void_p(-1), 0x40); t0 = time.time(); D = headers(); out = Path(sys.argv[1]); (out / 'text').mkdir(parents=True, exist_ok=True); ops = []
    us = sys.argv[2:] or [u for u in fold.units() if '/g3d/' not in u and 'raknet' not in u]; us = [u for u in us if fakes((fold.L / u).read_text(encoding='latin-1').split('\n'), D)]; print(len(us), 'units', flush=True); tot = 0
    with ProcessPoolExecutor(16) as ex:
        for u, t, done, n in ex.map(work, [(u, dict(D)) for u in us]):
            if t is None: continue
            tot += len(done); p = out / 'text' / fold.on(u); p.write_bytes(t.encode('latin-1')); ops.append({'op': 'text', 'into': u, 'text': str(p)}); print(u[7:-4], '%d/%d' % (len(done), n), done[:8], flush=True)
    (out / 'ops.json').write_text(json.dumps(ops, indent=1)); print('DEFAKE done', len(ops), 'units', tot, 'fakes replaced %ds' % (time.time() - t0))
