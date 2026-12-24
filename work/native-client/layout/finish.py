"""finish.py PLAN.json OUT_DIR [MAXFUNCS]: dissolve small fragments completely. For every function a fragment owns, try its own text and
each 2007-era body of the same Class::method inside the home file (real headers); a candidate counts when the code bytes equal the
fragment's (relocations masked, struct/class spelling of targets ignored). Only fragments whose functions all find a place are emitted."""
import collections, json, re, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold, partial, trysrc, transplant
N = fold.Coff.norm; soft = lambda s: re.sub(r'(?<![A-Za-z])[UV](?=\w+@)|(?<=PA)[UV]|(?<=AA)[UV]|(?<=PB)[UV]|(?<=AB)[UV]|(?<=\?A)[UV]', 'V', s)


def same(O, x, m, y):
    a, b = trysrc.body(O, x), trysrc.body(m, y)
    return a[0] == b[0] and len(a[1]) == len(b[1]) and all(p[0] == q[0] and (soft(p[1]) == soft(q[1]) or p[1].lstrip('?@_').startswith(('fn_', 'func_', 'g_00')) or q[1] == '<local>' or p[1] == '<local>' or p[1].split('@')[0] == q[1].split('@')[0]) for p, q in zip(a[1], b[1]))


def find(m, x):
    k = trysrc.key(x); return [y for y in m.strong() if y == x or soft(trysrc.key(y)) == soft(k)]


def helpers(ls):
    """file-level things of a fragment a function may need: [(line, text)] for non-member items and macros"""
    out = [(i[0], partial.wrap(i), re.sub(r'//.*', '', i[3])) for i in partial.items(ls) if not i[4]]
    out += [(i, l + '\n', l) for i, l in enumerate(ls) if re.match(r'\s*#\s*define\s', l) and not l.endswith('\\')]
    return sorted(out)


def missing(e):
    return list(dict.fromkeys(a or b for a, b in re.findall(r"(?:C2065|C3861|C2653|C2027|C2079|C2146|C2061|C2143)[^\n]*?'(?:[\w:]*::)?(\w+)'|identifier '(\w+)'", e)))


def with_helpers(C, h, t0, b, flags, H, pre):
    """compile b after t0, pulling in the fragment's own helpers for names the compiler does not know: (object, errors, blocks)"""
    use = {}
    for _ in range(10):
        blk = [use[i] for i in sorted(use)] + [b]; m, e = C(h, t0.rstrip('\n') + '\n\n' + '\n'.join(blk), flags, pre)
        if m is not None: return m, e, [(i, use[i]) for i in sorted(use)]
        new = {i: w for n in missing(e) for i, w, q in H if i not in use and re.search(r'\b(?:class|struct|enum|union)\s+%s\b\s*[:{;]|#\s*define\s+%s\b|[\w>&*]\s*[&*]?\b%s\s*(?:\(|=|;|\[)' % (n, n, n), q.split('\n{')[0] if '(' in q.split('{')[0] else q)}
        if not new: return None, e, []
        use.update(new)
    return None, e, []


def func(it):
    h, k, x, bodies, inc = it; HL = helpers((fold.L / k).read_text(encoding='latin-1').replace('\r\n', '\n').split('\n')); C = fold.comp(); th = (fold.L / h).read_bytes().decode('latin-1').replace('\r\n', '\n'); O = fold.Coff(fold.OBJ / fold.on(k)); H = fold.ofuncs(h)[0]; near = ''
    for n, b in enumerate(bodies):
        for extra in ((), inc) if inc else ((),):
            hk = {fold.key(l) for l in th.split('\n') if fold.INC.match(l)}; add = [l for l in extra if fold.key(l) not in hk]
            if extra and not add: continue
            z = fold.leading(th).count('\n'); q = th.split('\n'); t0 = '\n'.join(q[:z] + add + q[z:]); 
            m, e, sup = with_helpers(C, h, t0, b, C.flags(h), HL, fold.leading(t0)); t = t0.rstrip('\n') + '\n\n' + '\n'.join([w for _, w in sup] + [b])
            if m is None: near = near or 'compile ' + e.split('error ')[-1][:80]; continue
            m, e = C(h, t, C.flags(h)); ys = find(m, x) if m else []
            if not ys: near = near or 'not emitted'; continue
            if same(O, x, m, ys[0]):
                g = {N(n2): v for n2, v in m.funcs().items()}
                if not any(N(n2) in g and g[N(n2)][0] != v[0] and not (v[1] > 1 and fold.known(N(n2), g[N(n2)][0])) for n2, v in H.items()): return h, k, x, (b, add, n, sup), ''
                near = 'home changes'; continue
            a, c = trysrc.body(O, x)[0], trysrc.body(m, ys[0])[0]; near = 'near %d/%d' % (len(c), len(a)) if a != c else 'targets differ'
    return h, k, x, None, near


def main():
    from concurrent.futures import ProcessPoolExecutor
    import ctypes, shutil; ctypes.windll.kernel32.SetPriorityClass(ctypes.c_void_p(-1), 0x40); t0 = time.time(); D = transplant.index(); out = Path(sys.argv[2]); (out / 'text').mkdir(parents=True, exist_ok=True); lim = int(sys.argv[3]) if len(sys.argv) > 3 else 6
    plan = json.loads(Path(sys.argv[1]).read_text()); fr = {x['from'] for x in plan}; jobs = []; need = collections.defaultdict(list); homeof = {}
    for p in plan:
        h = next((y[0] for y in p['homes'] if y[0] not in fr), None); k = p['from']
        if not h or not (fold.L / k).exists() or not (fold.L / h).exists(): continue
        O = fold.Coff(fold.OBJ / fold.on(k)); st = O.strong()
        if not st or len(st) > lim or [n for n, v in O.funcs().items() if v[0] == 'data' and not n.startswith('?g_')]: continue
        ls = (fold.L / k).read_text(encoding='latin-1').replace('\r\n', '\n').split('\n'); its = partial.items(ls); inc = tuple(l for l in ls if fold.INC.match(l)); homeof[k] = h
        for x in st:
            s = fold.simple(x); need[k].append(x)
            if not s or '::' not in s: jobs.append((h, k, x, [], ())); continue
            q = s.split('::'); own = [partial.wrap(i) for i in its if i[4] and re.search(r'\b%s\s*\(' % re.escape(q[-1]), i[3].split('{')[0])][:2]; ns = q[:-2]
            don = [''.join('namespace %s\n{\n' % n for n in ns) + re.sub(r'\b(?:\w+::)+(?=%s::~?%s\b)' % (re.escape(q[-2]), re.escape(q[-1].lstrip('~'))), '', b) + '\n' + '}\n' * len(ns) for b in D.get('::'.join(q[-2:]), [])[:8]]
            jobs.append((h, k, x, own + don, inc))
    print(len(need), 'fragments', len(jobs), 'functions', flush=True); got = collections.defaultdict(dict); why = {}
    with ProcessPoolExecutor(18) as ex:
        list(ex.map(fold.ofuncs, list(fold.units()), chunksize=40))
        for h, k, x, r, n in ex.map(func, jobs):
            if r: got[k][x] = r
            why[k, x] = 'own' if r and r[2] == 0 else 'donor' if r else n
    ops = []; full = [k for k in need if len(got[k]) == len(need[k])]; print(sum(map(len, got.values())), 'functions fit;', len(full), 'fragments complete; %ds' % (time.time() - t0), flush=True)
    for k in need:
        if k not in full: print('  left', k[7:-4], [(x[:38], why[k, x][:60]) for x in need[k] if x not in got[k]][:3])
    byh = collections.defaultdict(list)
    for k in full: byh[homeof[k]].append(k)
    C = fold.comp()
    for h, ks in byh.items():
        th = (fold.L / h).read_bytes().decode('latin-1').replace('\r\n', '\n'); H = fold.ofuncs(h)[0]; ok = []
        for k in ks:
            seen = set(); body = []; adds = []; sup = {}
            for x in need[k]: sup.update(dict(got[k][x][3]))
            body = [sup[i] for i in sorted(sup)]
            for x in need[k]:
                b, add = got[k][x][:2]; adds += [l for l in add if l not in adds]
                if b not in seen: seen.add(b); body.append(b)
            hk = {fold.key(l) for l in th.split('\n') if fold.INC.match(l)}; z = fold.leading(th).count('\n'); q = th.split('\n'); t = '\n'.join(q[:z] + [l for l in adds if fold.key(l) not in hk] + q[z:]).rstrip('\n') + '\n\n' + '\n'.join(body)
            m, e = C(h, t, C.flags(h)); O = fold.Coff(fold.OBJ / fold.on(k))
            if m is None or any(not find(m, x) or not same(O, x, m, find(m, x)[0]) for x in need[k]): print('  together fails', k[7:-4]); continue
            g = {N(n): v for n, v in m.funcs().items()}
            if any(N(n) in g and g[N(n)][0] != v[0] and not (v[1] > 1 and fold.known(N(n), g[N(n)][0])) for n, v in H.items()): print('  together changes home', k[7:-4]); continue
            th = t; ok.append(k); H = m.funcs()
        if ok:
            p = out / 'text' / fold.on(h); p.write_bytes(th.encode('latin-1')); ops.append({'op': 'split', 'into': h, 'text': str(p), 'flags': C.flags(h), 'parts': [{'from': k, 'rest': None, 'moved': len(need[k]), 'of': len(need[k])} for k in ok]})
    (out / 'ops.json').write_text(json.dumps(ops, indent=1)); shutil.rmtree(fold.ROOT / 'out/one-build/fold/home-pch', ignore_errors=True); print('FINISH done', sum(len(o['parts']) for o in ops), 'fragments dissolve; %ds' % (time.time() - t0))


if __name__ == '__main__': main()
