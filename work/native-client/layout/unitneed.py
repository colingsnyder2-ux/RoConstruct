"""unitneed.py [FILE...]: what the last clean link takes from each layout unit that no other unit provides.
A unit with nothing left on its list can be deleted. No arguments: every unit, only the ones that need 3 names or fewer."""
import sys, re, struct, collections; from pathlib import Path
sys.path[:0] = [str(Path(__file__).parent)]; import fold
tag = [x.split()[1] for x in (fold.SG / 'last-clean.txt').read_text().splitlines() if x.startswith('clean') and (fold.SG / x.split()[1] / 'srcgate.map').exists()][-1]
live = {}      # name -> objects the map took it from
for l in (fold.SG / tag / 'srcgate.map').read_text(encoding='latin-1').splitlines():
    m = re.match(r' [0-9a-f]{4}:[0-9a-f]{8} +(\S+) +[0-9a-f]{8} (?:f |  )(?:i |  )*\s*(\S+)$', l)
    if m: live.setdefault(m[2].split(':')[-1], set()).add(m[1])
us = ['client/' + p.relative_to(fold.L / 'client').as_posix() for p in (fold.L / 'client').rglob('*.cpp')]; D = collections.defaultdict(set)
for u in us:
    p = fold.OBJ / fold.on(u)
    if p.exists():
        for d in fold.Coff(p).defs: D[d].add(u)
want = ['client/' + re.sub(r'^client/|\.cpp$', '', a) + '.cpp' for a in sys.argv[1:]] or us
for u in want:
    n = sorted(x for x in live.get(fold.on(u), ()) if not (D[x] - {u}) and not x.startswith(('??_C@', '__real', '$', '__unwind', '__ehh', '__catch')))
    if sys.argv[1:] or len(n) <= 3: print('%3d %3d %s %s' % (len(n), len(live.get(fold.on(u), ())), u[7:], [x[:110] for x in n[:12]]))
