"""hidden.py REGEX...: for each inexact function that matches, its callees whose body the caller's file does not see, with the file(s) that hold them.
A template or inline callee in that list is a lead: the compiler reuses stack slots and registers when it knows the callee's body."""
import sys, re; from pathlib import Path
sys.path[:0] = [str(Path(__file__).parent)]; import fold, exact
D = {}; units = {}
for p in (fold.L / 'client').rglob('*.cpp'):
    h = p.relative_to(fold.L / 'client').as_posix(); o = fold.OBJ / fold.on('client/' + h)
    if not o.exists(): continue
    m = units[h] = fold.Coff(o)
    for f in m.defs: D.setdefault(f, []).append(h[:-4])
for rx in sys.argv[1:]:
    for h, m in units.items():
        for f in m.funcs():
            if f in exact.ADDR and re.search(rx, f) and exact.diff(m, f, int(exact.ADDR[f], 16)):
                print('==', exact.ADDR[f], f[:90], h); seen = set()
                k = m.defs[f][0]
                for c in [m.syms[r[1]][0] for r in m.rel(k)]:
                    if c in seen or c in m.defs or c not in D: continue
                    seen.add(c); print('  ', exact.ADDR.get(c, '?'), c[:120], ' '.join(D[c][:3]))
