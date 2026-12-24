"""clean_includes.py OUT_DIR: drop #include lines a client unit does not need. Halving search per unit; a line goes only when the unit
still compiles with every function, datum and linker directive unchanged. Writes OUT_DIR/ops.json ("text" ops)."""
import json, re, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold


def work(u):
    C = fold.comp(); t = (fold.L / u).read_bytes().decode('latin-1').replace('\r\n', '\n'); ls = t.split('\n'); base, _ = C(u, t, C.flags(u))
    if base is None: return u, None, 0, 0, 0, 0
    P = base.funcs(); W = {n for n, v in P.items()}; n = 0; T0 = time.time(); depth = 0; inc = []
    for i, l in enumerate(ls):
        if re.match(r'\s*#\s*if', l): depth += 1
        if re.match(r'\s*#\s*endif', l): depth -= 1
        if fold.INC.match(l) and not depth: inc.append(i)
    if len(inc) < 2: return u, None, len(inc), 0, 0, 0

    def ok(drop):
        m, e = C(u, '\n'.join(l for i, l in enumerate(ls) if i not in drop), C.flags(u))
        if m is None: return False
        g = m.funcs(); return all(k in g and g[k][0] == v[0] for k, v in P.items() if v[1] <= 1 or 'RBX' in k) and all(k in g or fold.weak_elsewhere(fold.Coff.norm(k), [P]) for k in P) and all(g[k][0] == P[k][0] for k in g if k in P) and not fold.clashes({fold.Coff.norm(k): v[0] for k, v in g.items() if k not in P})
    drop = set(); todo = [inc[i:i + 4] for i in range(0, len(inc), 4)][::-1]
    while todo and n < 60:
        q = todo.pop(0); n += 1
        if ok(drop | set(q)): drop |= set(q)
        elif len(q) > 1: todo[:0] = [q[len(q) // 2:], q[:len(q) // 2]]
    if not drop: return u, None, len(inc), 0, n, time.time() - T0
    r = '\n'.join(l for i, l in enumerate(ls) if i not in drop); return u, re.sub(r'\n{3,}', '\n\n', r), len(inc), len(drop), n, time.time() - T0


if __name__ == '__main__':
    from concurrent.futures import ProcessPoolExecutor
    import ctypes; ctypes.windll.kernel32.SetPriorityClass(ctypes.c_void_p(-1), 0x40); t0 = time.time(); out = Path(sys.argv[1]); (out / 'text').mkdir(parents=True, exist_ok=True); ops, tot, gone = [], 0, 0
    us = [u for u in fold.units() if '/g3d/' not in u and 'raknet' not in u and '#line' not in (fold.L / u).read_text(encoding='latin-1') and u.count('LinkerAliases') == 0]
    if len(sys.argv) > 2: us = us[::int(sys.argv[2])]
    print(len(us), 'units', flush=True)
    with ProcessPoolExecutor(18) as ex:
        list(ex.map(fold.ofuncs, list(fold.units()), chunksize=40))
        for k, (u, t, a, b, n, s) in enumerate(ex.map(work, us)):
            tot += a; gone += b
            if t: p = out / 'text' / fold.on(u); p.write_bytes(t.encode('latin-1')); ops.append({'op': 'text', 'into': u, 'text': str(p)})
            if k % 50 == 49: print(k + 1, 'units', gone, 'of', tot, 'includes', '%ds' % (time.time() - t0), flush=True); (out / 'ops.json').write_text(json.dumps(ops))
    (out / 'ops.json').write_text(json.dumps(ops)); print('INCLUDES done', len(ops), 'units', gone, 'of', tot, 'includes %ds' % (time.time() - t0))
