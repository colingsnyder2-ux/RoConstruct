"""partial.py PLAN.json OUT_DIR: move single functions from fragment units into their class's home file. Every file-level block of the
fragment is offered to the home; blocks that do not compile there, or whose function would change by one byte, stay behind. A fragment
with nothing of its own left is deleted. Writes OUT_DIR/ops.json ("split" ops for layout_auto.py)."""
import collections, json, os, re, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold, trysrc
N = fold.Coff.norm


def scopes(ls):
    """(file/namespace level?, open namespaces) at the start of each line"""
    t = re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', lambda m: re.sub(r'[^\n]', ' ', m[0]), '\n'.join(ls), flags=re.S); out, st, last = [], [], ''
    for l in t.split('\n'):
        out.append((all(x is not None for x in st), [x for x in st if x]))
        if l.lstrip().startswith('#'): continue
        for c in l:
            if c == '{':
                m = re.search(r'\bnamespace(?:\s+(\w+))?\s*$', last); e = re.search(r'\bextern\s*"?\s*C?\s*"?\s*$', last)
                st.append((m[1] or 'ANON') if m else 'EXTERNC' if e else None); last = ''
            elif c == '}': st and st.pop(); last = ''
            elif c == ';': last = ''
            else: last = (last + c)[-80:]
        last += ' '
    return out


def items(ls):
    """file-level declarations: [start, end, scope, text, is class-member function]"""
    sc = scopes(ls); out = []; i = 0
    while i < len(ls):
        s = ls[i].strip(); ok, ns = sc[i]
        if not ok or not s or s.startswith(('#', '//', '}', '{', '/*')) or re.match(r'namespace\b|extern\s+"C"\s*(\{|$)', s) or 'ANON' in ns: i += 1; continue
        e = fold.enclosing(ls, i)
        if not e or e[0] < i or e[1] < i: i += 1; continue
        t = '\n'.join(ls[i:e[1] + 1]); h = re.sub(r'//.*', '', t).split('{')[0]
        out.append([i, e[1], ns, t, bool('{' in t and re.search(r'\w+(?:<[^<>]*>)?::~?\w[\w ]*(?:\(|[^\w\s(]{1,3}\s*\()', h) and '=' not in h.split('(')[0] and not re.match(r'\s*template\s*[^<\s]', h))]); i = e[1] + 1
    return out


def wrap(it):
    ns = [x for x in it[2]]; a = ''.join('extern "C"\n{\n' if x == 'EXTERNC' else 'namespace %s\n{\n' % x for x in ns); return a + it[3] + '\n' + '}\n' * len(ns)


def quick_ok(m, moved, mine):
    g = {N(n) for n in m.funcs()}; return all(n in g for ks in moved.values() for n in ks)


def attempt(C, h, th, flags, H, k, F, extra_inc, ban=()):
    ls = (fold.L / k).read_bytes().decode('latin-1').replace('\r\n', '\n').split('\n'); its = items(ls); live = [i for i in range(len(its)) if i not in ban]; have = {b[2] for b in fold.blocks(th.split('\n'))}
    mine = {N(n): v[0] for n, v in F.items()}
    if extra_inc:
        hk = {fold.key(l) for l in th.split('\n') if fold.INC.match(l)}; add = [l for l in ls if fold.INC.match(l) and fold.key(l) not in hk]; z = fold.leading(th).count('\n'); t0 = th.split('\n'); th = '\n'.join(t0[:z] + add + t0[z:])
    for rnd in range(14):
        if not any(its[i][4] for i in live): return None
        t = th.rstrip('\n') + '\n\n'; at = []
        for i in live: at.append((t.count('\n') + 1, i)); t += wrap(its[i]) + '\n'
        m, e = C(h, t, flags, fold.leading(th))
        if m is not None: m, e = C(h, t, flags)
        if m is None:
            drop = set()
            for x in e.splitlines():
                g = re.match(r'\s*(.*?)\((\d+)\) :', x)
                if g and 'ABSORB_' in g[1]:
                    n = int(g[2]) - (1 if '#pragma hdrstop' in x else 0); c = [i for a, i in at if a <= n + 1]
                    if c: drop.add(c[-1])
            if not drop: return None
            live = [i for i in live if i not in drop]; continue
        got = {N(n): v for n, v in m.funcs().items()}; hb = [n for n, v in H.items() if N(n) in got and got[N(n)][0] != v[0] and not (v[1] > 1 and fold.known(N(n), got[N(n)][0]))]
        hm = [n for n, v in H.items() if N(n) not in got and v[1] <= 1]
        moved = {}; bad = set()
        for i in live:
            if not its[i][4]: continue
            nm = re.search(r'((?:\w+::)*~?\w+)\s*\(', re.sub(r'<[^<>]*>', '', its[i][3].split('{')[0])); q = nm[1].split('::')[-1] if nm else ''
            ks = [n for n in got if n in mine and n not in {N(x) for x in H} and ((fold.simple(n) or '').split('::')[-1] == q or '?' + q + '@' in n or (nm and '::' in nm[1] and nm[1].split('::')[-1] == nm[1].split('::')[-2] and n.startswith('??0' + q)))]
            if not ks: bad.add(i); continue
            if any(got[n][0] != mine[n] for n in ks): bad.add(i)
            else: moved[i] = ks
        if bad: live = [i for i in live if i not in bad]; continue
        ex = {n: v[0] for n, v in got.items() if n not in {N(x) for x in H} and n not in mine}
        if hb or hm or fold.clashes(ex):          # some function drags in a side effect: find which by halves
            fl, sup = list(moved), [i for i in live if not its[i][4]]

            pre = fold.leading(th); b0, _ = C(h, th, flags, pre); b0 = {N(n): v[0] for n, v in b0.funcs().items()} if b0 else {}
            noise = {N(n) for n, v in H.items() if b0.get(N(n)) != v[0]}      # a header snapshot changes a few inlining choices: not the merge's doing
            quick = len(noise) < 40

            def fine(fs):
                mm, _ = C(h, th.rstrip('\n') + '\n\n' + '\n'.join(wrap(its[j]) for j in sorted(fs + sup)), flags, pre if quick else None)
                if mm is None: return False
                g = {N(n): v for n, v in mm.funcs().items() if not quick or N(n) not in noise}
                return not any(N(n) in g and g[N(n)][0] != v[0] and not (v[1] > 1 and fold.known(N(n), g[N(n)][0])) for n, v in H.items()) and not any(N(n) not in g and N(n) not in noise and v[1] <= 1 for n, v in H.items()) \
                    and not any(g.get(n, ('',))[0] != mine[n] for i in fs for n in moved[i]) and not fold.clashes({n: v[0] for n, v in g.items() if n not in {N(x) for x in H} and n not in mine})
            keep, todo = [], [fl[:len(fl) // 2], fl[len(fl) // 2:]] if len(fl) > 1 else []; tries = 0
            while todo and tries < 24:
                q = todo.pop(0); tries += 1
                if not q: continue
                if fine(keep + q): keep += q
                elif len(q) > 1: todo[:0] = [q[:len(q) // 2], q[len(q) // 2:]]
            if not keep: return None
            live = sorted(keep + sup); moved = {i: moved[i] for i in keep}
        # support declarations nobody needs go again
        for i in [i for i in live if not its[i][4]]:
            tt = th.rstrip('\n') + '\n\n' + '\n'.join(wrap(its[j]) for j in live if j != i)
            if len([j for j in live if not its[j][4]]) > 12: break
            m2, _ = C(h, tt, flags, fold.leading(th))
            if m2 is not None and quick_ok(m2, moved, mine): live.remove(i)
        t = th.rstrip('\n') + '\n\n' + '\n'.join(wrap(its[j]) for j in live); m, e = C(h, t, flags)
        if m is None: return None
        got = {N(n): v for n, v in m.funcs().items()}
        if any(got.get(n, ('',))[0] != mine[n] for ks in moved.values() for n in ks) or any(N(n) in got and got[N(n)][0] != v[0] and not (v[1] > 1 and fold.known(N(n), got[N(n)][0])) for n, v in H.items()): return None
        return t, m, moved, its, ls
    return None


def rest(C, h, k, F, flags, res):
    """what stays in the fragment: None = nothing, False = cannot be split, else its text"""
    t, m, moved, its, ls = res; names = {n for ks in moved.values() for n in ks}; got = {N(n) for n in m.funcs()}; drop = set()
    for i in moved:
        a, z = its[i][0], its[i][1]
        while a and re.match(r'\s*//', ls[a - 1]) and 'native-flags' not in ls[a - 1]: a -= 1
        drop.update(range(a, z + 1))
    left = [n for n, v in F.items() if N(n) not in names and v[1] <= 1]
    if not left and all(N(n) in got or fold.weak_elsewhere(N(n), [F]) for n in F): return None, None
    r = '\n'.join(l for i, l in enumerate(ls) if i not in drop); q = ''
    while q != r: q = r; r = re.sub(r'(?m)^[ \t]*namespace(?: \w+)?\s*\{\s*\}[ \t]*\n', '', r)
    mm, e = C(k, r, flags)
    if mm is None: return False, set()
    g = {N(n): v[0] for n, v in mm.funcs().items()}; ch = [N(n) for n in left if g.get(N(n)) != F[n][0]]; dup = {n for n in names if n in g and F and next((v[1] for x, v in F.items() if N(x) == n), 2) <= 1}
    if ch or dup:      # a leftover function relied on seeing (inlining) a moved one: name the moved ones it no longer inlines
        und = {mm.norm(n) for n, v, sc, c in mm.syms.values() if c == 2 and sc == 0}; back = {i for i, ks in moved.items() if any(n in und or n in dup for n in ks)}
        return False, back or set(list(moved)[-max(1, len(moved) // 3):])
    if any(N(n) not in g and N(n) not in names and N(n) not in got and not fold.weak_elsewhere(N(n), [F]) for n in F): return False, set()
    return re.sub(r'\n{3,}', '\n\n', r), None


def home(it):
    h, fr, outd = it; C = fold.comp(); th = (fold.L / h).read_bytes().decode('latin-1').replace('\r\n', '\n'); flags = C.flags(h); H = fold.ofuncs(h)[0]; ops = []; log = []
    for k, why in fr:
        F = fold.ofuncs(k)[0]; best = None
        for inc in (0, 1):
            r = attempt(C, h, th, flags, H, k, F, inc)
            if r and (best is None or sum(map(len, r[2].values())) > sum(map(len, best[2].values()))): best = r
            if best and sum(1 for x in best[3] if x[4]) == len(best[2]): break
        if not best: log.append((k, 0, 0, 'none')); continue
        tot = sum(1 for x in best[3] if x[4]); ban = set()
        for _ in range(5):
            left, back = rest(C, h, k, F, C.flags(k), best)
            if left is not False or not back: break
            ban |= back; b2 = attempt(C, h, th, flags, H, k, F, 0, ban) or attempt(C, h, th, flags, H, k, F, 1, ban)
            if not b2: break
            best = b2
        if left is False: log.append((k, len(best[2]), tot, 'fragment cannot be split')); continue
        if left is not None and len(best[2]) * 4 < tot * 3: log.append((k, len(best[2]), tot, 'mostly stays: left whole')); continue
        th = best[0]; H = {**H, **{n: v for n, v in best[1].funcs().items()}}; p = Path(outd) / 'text' / (fold.on(k) + '.rest'); left is not None and p.write_bytes(left.encode('latin-1'))
        ops.append({'from': k, 'rest': str(p) if left is not None else None, 'moved': len(best[2]), 'of': tot}); log.append((k, len(best[2]), tot, 'gone' if left is None else 'split'))
    if not ops: return None, log
    p = Path(outd) / 'text' / fold.on(h); p.write_bytes(th.encode('latin-1')); return {'op': 'split', 'into': h, 'text': str(p), 'flags': flags, 'parts': ops}, log


if __name__ == '__main__':
    from concurrent.futures import ProcessPoolExecutor, as_completed
    import ctypes, shutil; ctypes.windll.kernel32.SetPriorityClass(ctypes.c_void_p(-1), 0x40); t0 = time.time(); out = Path(sys.argv[2]); (out / 'text').mkdir(parents=True, exist_ok=True)
    plan = json.loads(Path(sys.argv[1]).read_text()); g = collections.defaultdict(list); fr = {x['from'] for x in plan}
    for x in plan:
        h = next((y for y in x['homes'] if y[0] not in fr), None)
        if h and (fold.L / x['from']).exists(): g[h[0]].append((x['from'], h[1]))
    ops, n = [], collections.Counter()
    with ProcessPoolExecutor(18) as ex:
        list(ex.map(fold.ofuncs, list(fold.units()), chunksize=40))
        for f in as_completed([ex.submit(home, (h, v, str(out))) for h, v in sorted(g.items(), key=lambda x: -len(x[1]))]):
            try: o, log = f.result()
            except Exception as e: print('ERR', repr(e)[:200], flush=True); continue
            if o: ops.append(o); (out / 'ops.json').write_text(json.dumps(ops, indent=1))
            for k, a, b, w in log: n[w] += 1; n['functions moved'] += a if w in ('gone', 'split') else 0; print(w, '%d/%d' % (a, b), k[7:-4], '%ds' % (time.time() - t0), flush=True)
    shutil.rmtree(fold.ROOT / 'out/one-build/fold/home-pch', ignore_errors=True); print('PARTIAL done', dict(n), '%ds' % (time.time() - t0))
