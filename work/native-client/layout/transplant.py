"""transplant.py OUT.json: rewrite fragment units on the real headers. For each function of a small unit whose class has a home file,
append the 2007-era body of the same Class::method (tools/rbxgs, tools/openrbx) to the home file and compile. A hit = the function's code
bytes equal the unit's current object (relocations masked, targets compared without struct/class spelling) and the home is unchanged."""
import collections, json, os, re, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold, trysrc
ROOT = fold.ROOT; IDX = ROOT / 'out/one-build/fold/donor-index.json'


def index():
    if IDX.exists(): return json.loads(IDX.read_text())
    d = collections.defaultdict(list)
    for base in ('tools/rbxgs/Client', 'tools/openrbx/Client'):
        for r, ds, fs in os.walk(ROOT / base):
            if re.search(r'boost|raknet|lua-5|[\\/]g3d|ijg|png', r, re.I): continue
            for f in fs:
                if not f.endswith('.cpp'): continue
                try: ls = (Path(r) / f).read_text(encoding='latin-1').replace('\r\n', '\n').split('\n')
                except OSError: continue
                top = fold.nslevel(ls)
                for i, l in enumerate(ls):
                    m = top[i] and re.match(r'\s*(?!(?:static|extern|template|typedef|#|//))[\w:<>,&*\s~]*?\b((?:\w+::)+~?\w+)\s*\(', l)
                    if not m or l.rstrip().endswith(';'): continue
                    e = fold.enclosing(ls, i)
                    if not e or not '{' in ''.join(ls[e[0]:e[1] + 1]) or e[1] - e[0] > 250: continue
                    t = '\n'.join(ls[e[0]:e[1] + 1]); k = '::'.join(m[1].split('::')[-2:])
                    if t not in d[k]: d[k].append(t)
    IDX.write_text(json.dumps(d)); return d


def used(ti):      # names after `using namespace` in the donor files that a body may rely on
    return ''


def work(it):
    h, k, fns, cands = it; C = fold.comp(); th = (fold.L / h).read_bytes().decode('latin-1').replace('\r\n', '\n'); O = fold.Coff(fold.OBJ / fold.on(k)); H = fold.ofuncs(h)[0]; res = {}
    inc = [l for l in (fold.L / k).read_text(encoding='latin-1').split('\n') if fold.INC.match(l) and '"' in l]
    for n, scope in fns:
        best = 'no donor compiles'
        for body in cands.get(n, [])[:6]:
            cls = n.split('::'); body = re.sub(r'\b(?:\w+::)+(?=%s::%s\b)' % (re.escape(cls[0]), re.escape(cls[1])), '', body)
            blk = ''.join('namespace %s\n{\n' % x for x in scope) + body + '\n' + '}\n' * len(scope)
            for t in (th + '\n' + blk, fold.merge_text(th, '\n'.join(inc) + '\n' + blk)):
                m, e = C(h, t, C.flags(h))
                if m is None:
                    if best.startswith('no'): best = 'compile: ' + e.split('error ')[-1][:120]
                    continue
                q = [x for x in O.strong() if (fold.simple(x) or '').endswith('::' + n) or fold.simple(x) == n]
                r = None
                for x in q:
                    y = x if x in m.defs else next((z for z in m.strong() if trysrc.key(z) == trysrc.key(x)), None)
                    if y is None: continue
                    a, b = trysrc.body(O, x), trysrc.body(m, y); r = a[0] == b[0]; d = [(p[1], s[1]) for p, s in zip(a[1], b[1]) if p != s]
                    note = 'EXACT' + (' targets %s' % d[:2] if d else '') if r else 'near %d/%d prefix %d' % (len(b[0]), len(a[0]), next((i for i, (p, s) in enumerate(zip(a[0], b[0])) if p != s), 0))
                    if r and fold.differs(m, [H])[0]: note = 'EXACT but home changes ' + fold.differs(m, [H])[0][0][:50]
                    if r: res[n] = (note, blk); break
                    if not best.startswith('near') or abs(len(b[0]) - len(a[0])) < int(re.search(r'near (\d+)/(\d+)', best) and abs(int(re.search(r'near (\d+)/(\d+)', best)[1]) - len(a[0])) or 9999): best = note
                if r: break
            if n in res: break
        res.setdefault(n, (best, None))
    return h, k, res


if __name__ == '__main__':
    from concurrent.futures import ProcessPoolExecutor
    import ctypes; ctypes.windll.kernel32.SetPriorityClass(ctypes.c_void_p(-1), 0x40); t0 = time.time(); D = index(); print(len(D), 'donor functions', round(time.time() - t0), 's', flush=True)
    plan = json.loads(Path(sys.argv[2]).read_text()); jobs = []; tk = {x['from'] for x in plan}
    for x in plan:
        h = next((y[0] for y in x['homes'] if y[0] not in tk), None) or x['homes'][0][0]; k = x['from']
        if h == k or not (fold.L / k).exists(): continue
        fns = [(s.split('::')[-2] + '::' + s.split('::')[-1], s.split('::')[:-2]) for s in (fold.simple(n) for n in fold.Coff(fold.OBJ / fold.on(k)).strong()) if s and '::' in s]
        c = {n: D[n] for n, _ in fns if n in D}
        if c and len(fns) <= 25: jobs.append((h, k, [f for f in fns if f[0] in c], c))
    print(len(jobs), 'units', sum(len(j[2]) for j in jobs), 'functions with a donor', flush=True); out = {}
    with ProcessPoolExecutor(18) as ex:
        for h, k, r in ex.map(work, jobs): out[k] = [h, r]; print(k.split('/')[-1][:-4], '>', h.split('/')[-1][:-4], '|', '; '.join('%s %s' % (n.split('::')[-1], v[0][:90]) for n, v in r.items())[:400], flush=True)
    Path(sys.argv[1]).write_text(json.dumps(out, indent=1)); print('exact', sum(v[0].startswith('EXACT') for _, r in out.values() for v in r.values()), round(time.time() - t0), 's')
