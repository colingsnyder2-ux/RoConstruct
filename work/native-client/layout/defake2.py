"""defake2.py OUT_DIR [REL...]: like defake.py, for private class copies that hang together. One real header goes in; every private block the
compiler then calls a redefinition goes out, until the unit compiles or stops improving. Units built without any header folder are tried
with the client's standard flags. Same acceptance rule: every strong function keeps its code bytes. Writes OUT_DIR/ops.json."""
import json, re, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold, defake
STD = '/O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS'
REDEF = re.compile(r'\((\d+)\) : error (C2011|C2084|C2953|C2995|C2370|C2086|C2371|C2766|C2374|C2365):')


def lines(b, C, u, h, fl):
    """the unit with header h in and all redefined blocks out: text, or None"""
    inc = '#include %s' % (h if h[0] == '<' else '"%s"' % h); ls = b.split('\n')
    if any(fold.INC.match(l) and fold.key(l) == fold.key(inc) for l in ls): return None
    z = fold.leading(b).count('\n') or 1; ls = ls[:z] + [inc] + ls[z:]
    for _ in range(12):
        t = '\n'.join(ls); m, e = C(u, t, fl)
        if m is not None: return t, m
        bad = {int(x[1]) - 1 for l in e.splitlines() if 'ABSORB_' in l for x in [REDEF.search(l)] if x}
        if not bad: return None
        B = fold.blocks(ls); drop = set()
        for a, y, _t in B:
            if any(a <= i <= y for i in bad):
                while a and re.match(r'\s*//', ls[a - 1]) and 'native-flags' not in ls[a - 1]: a -= 1
                drop |= set(range(a, y + 1))
        if not drop: return None
        ls = [l for i, l in enumerate(ls) if i not in drop]
    return None


def same(C, m, O):
    for x in O.strong():
        y = defake.finish.find(m, x)
        if not y or not defake.finish.same(O, x, m, y[0]): return False
    have = {fold.Coff.norm(k) for k in m.defs}; return all(fold.Coff.norm(k) in have for k, v in O.funcs().items() if v[0] == 'data')


def work(it):
    u, D = it; C = fold.comp(); cur = (fold.L / u).read_bytes().decode('latin-1').replace('\r\n', '\n'); O = fold.Coff(fold.OBJ / fold.on(u)); own = C.flags(u); fl = own; n0 = len(defake.fakes(cur.split('\n'), D)); n = 0
    if '_AFXDLL' not in own:
        m, _ = C(u, cur, STD)
        if m is not None and same(C, m, O): fl = STD
    tried = set(); go = True
    while go and n < 70:
        go = False
        F = defake.fakes(cur.split('\n'), D)
        for x in sorted(F, key=lambda x: -sum(b - a for a, b in F[x])):
            for h in sorted(D[x], key=lambda h: defake.rank(x, h))[:3]:
                if (x, h) in tried: continue
                tried.add((x, h)); n += 1; r = lines(cur, C, u, h, fl)
                if r and same(C, r[1], O) and len(defake.fakes(r[0].split('\n'), D)) < len(F): cur = r[0]; go = True; break
            if go: break
    k = n0 - len(defake.fakes(cur.split('\n'), D))
    if not k and fl == own: return u, None, 0, n0, fl, own
    q = ''
    while q != cur: q = cur; cur = re.sub(r'(?m)^[ \t]*namespace(?: \w+)?\s*\{\s*\}[ \t]*\n', '', cur)
    cur = re.sub(r'\n{3,}', '\n\n', cur); m, _ = C(u, cur, fl)
    return (u, cur, k, n0, fl, own) if m is not None and same(C, m, O) else (u, None, 0, n0, fl, own)


if __name__ == '__main__':
    from concurrent.futures import ProcessPoolExecutor
    import ctypes; ctypes.windll.kernel32.SetPriorityClass(ctypes.c_void_p(-1), 0x40); t0 = time.time(); D = dict(defake.headers()); out = Path(sys.argv[1]); (out / 'text').mkdir(parents=True, exist_ok=True); C = fold.comp(); ops = []; tot = std = 0
    us = sys.argv[2:] or [u for u in fold.units() if '/g3d/' not in u and 'raknet' not in u and (defake.fakes((fold.L / u).read_text(encoding='latin-1').split('\n'), D) or '_AFXDLL' not in C.flags(u))]; print(len(us), 'units', flush=True)
    with ProcessPoolExecutor(18) as ex:
        for u, t, k, n, fl, own in ex.map(work, [(u, D) for u in us]):
            if t is None: continue
            p = out / 'text' / fold.on(u); p.write_bytes(t.encode('latin-1')); ops.append({'op': 'text', 'into': u, 'text': str(p), **({'flags': fl} if fl != own else {})}); tot += k; std += fl != own
            if k: print(u[7:-4], '%d/%d' % (k, n), flush=True)
            (out / 'ops.json').write_text(json.dumps(ops, indent=1))
    print('DEFAKE2 done', len(ops), 'units', tot, 'fakes;', std, 'on standard flags; %ds' % (time.time() - t0))
