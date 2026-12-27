"""aliasuse.py: for every alias in LinkerAliases.cpp, the current units whose last-gate object names it (none = only vendor or prebuilt objects, or dead)."""
import sys, re; from pathlib import Path
sys.path[:0] = [str(Path(__file__).parent)]; import fold
AL = [l.split('=', 1) for l in re.findall(r'/alternatename:([^"]+)"', (fold.L / 'client/app/util/LinkerAliases.cpp').read_text(encoding='latin-1'))]
names = {}
for p in sorted((fold.L / 'client').rglob('*.cpp')):
    h = 'client/' + p.relative_to(fold.L / 'client').as_posix(); q = fold.OBJ / fold.on(h)
    if q.exists() and 'LinkerAliases' not in h: names[h[7:-4]] = set(re.findall(rb'[\x21-\x7e]{8,}(?=\0)', q.read_bytes()))
for a, b in AL:
    u = [h for h, s in names.items() if a.encode() in s]
    print(('%-9s' % (len(u) or 'NONE')) + a[:110], '=>', b[:70], u[:4])
