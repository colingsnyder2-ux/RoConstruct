"""lay.py LO HI: shipped functions in an address range with the layout file(s) that define them (templates and folded names skipped)"""
import sys; from pathlib import Path
sys.path[:0] = [str(Path(__file__).parent)]; import fold, exact
lo, hi = (int(x, 16) for x in sys.argv[1:3]); D = {}
for p in (fold.L / 'client').rglob('*.cpp'):
    h = p.relative_to(fold.L / 'client').as_posix(); o = fold.OBJ / fold.on('client/' + h)
    if not o.exists(): continue
    for f in fold.Coff(o).defs:
        a = int(exact.ADDR.get(f, '0'), 16)
        if lo <= a < hi and '@std@@' not in f[:50] and '__ehhandler' not in f and '__unwind' not in f: D.setdefault(a, {}).setdefault(f, []).append(h[:-4])
for a in sorted(D):
    f, hs = min(D[a].items(), key=lambda x: len(x[1])); print('%06x %-80s %s' % (a, f[:80], ' '.join(hs[:3]) + (' +%d' % (len(hs) - 3) if len(hs) > 3 else '')))
