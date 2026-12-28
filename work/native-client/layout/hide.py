"""hide.py REGEX: for every inexact function that matches, take away the body of each callee defined in the same file, compile, and report
where the caller gets closer to the shipped client. A win means that callee belongs in another file."""
import sys, re; from pathlib import Path; from concurrent.futures import ThreadPoolExecutor
sys.path[:0] = [str(Path(__file__).parent)]; import fold, exact
from hide_spans import spans
C = fold.comp(); rd = lambda h: (fold.L / 'client' / h).read_bytes().decode('latin-1').replace('\r\n', '\n'); sc = lambda m, f: len(exact.diff(m, f, int(exact.ADDR[f], 16))); jobs = []


for p in (fold.L / 'client').rglob('*.cpp'):
    h = p.relative_to(fold.L / 'client').as_posix(); o = fold.OBJ / fold.on('client/' + h)
    if not o.exists() or 'raknet30' in h or '/g3d/' in h or p.name.startswith('ABSORB'): continue
    m = fold.Coff(o)
    for f in m.funcs():
        if f in exact.ADDR and re.search(sys.argv[1], f) and sc(m, f):
            for c in dict.fromkeys(m.syms[r[1]][0] for r in m.rel(m.defs[f][0])):
                if c != f and c in m.defs and c in m.funcs() and '@std@@' not in c[:60]: jobs.append((h, f, c))


def one(j):
    h, f, c = j; t = rd(h); fl = C.flags('client/' + h); m0, _ = C('client/' + h, t, fl); g = spans(t, c)
    if not g: return j, 'no text', None
    pre = t[:[x.end() for x in re.finditer(r'(?m)^#include.*\n', t)][-1]]; best = None
    for s, e, sig in g:
        if s < len(pre): continue
        tab = re.match(r'\t*', t[s:])[0]; decl = '' if '::' in sig else re.sub(r'\n\t*\{.*', ';\n', t[s:e], flags=re.S)
        m, _ = C('client/' + h, t[:s] + decl + t[e:], fl, pre)
        if m and f in m.defs: best = min(best if best is not None else 1 << 30, sc(m, f))
    return j, sc(m0, f), best


print(len(jobs), 'pairs', flush=True)
with ThreadPoolExecutor(5) as ex:
    for (h, f, c), a, b in ex.map(one, jobs):
        if b is not None and b != a: print(exact.ADDR[f], a, '->', b, f[:60], '<=', c[:75], exact.ADDR.get(c), h, flush=True)
