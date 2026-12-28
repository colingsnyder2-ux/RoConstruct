"""misplaced.py [N]: functions whose shipped address lies inside another file's run (N neighbours on both sides agree, default 2).
Only strong (non-COMDAT-folded, non-template) functions with a known address count; each address is used once."""
import re, sys; from pathlib import Path
sys.path[:0] = [str(Path(__file__).parent)]; import fold, exact
N = int(sys.argv[1]) if len(sys.argv) > 1 else 2
at = {}
for p in (fold.L / 'client').rglob('*.cpp'):      # the obj folder also holds objects of deleted files
    o = fold.OBJ / fold.on('client/' + p.relative_to(fold.L / 'client').as_posix())
    try: c = fold.Coff(o)
    except Exception: continue
    src = o.name[7:-8]
    for f, (k, v) in c.defs.items():
        a = exact.ADDR.get(f)
        if not a or f.startswith(('??$', '__', '??_')) or '@?$' in f or '@std@@' in f[:60]: continue
        a = int(a, 16) if isinstance(a, str) else a; at.setdefault(a, {}).setdefault(src, f)
own = {}      # inline functions are emitted by several units: the address says nothing about them
for a, d in at.items():
    if len(d) == 1: own[a] = next(iter(d.items()))
L = sorted(own); out = {}
for i, a in enumerate(L):
    s = own[a][0]; l = [own[x][0] for x in L[:i][::-1] if own[x][0] != s][:N]; r = [own[x][0] for x in L[i + 1:] if own[x][0] != s][:N]
    # the run of s around a must be short, and both sides the same other file
    j = i
    while j and own[L[j - 1]][0] == s: j -= 1
    k = i
    while k + 1 < len(L) and own[L[k + 1]][0] == s: k += 1
    if len(set(l + r)) == 1 and len(l) == N == len(r) and L[min(k + 1, len(L) - 1)] - L[max(j - 1, 0)] < 0x4000: out.setdefault((s, l[0]), []).append((a, own[a][1]))
for (s, t), fs in sorted(out.items(), key=lambda x: -len(x[1])):
    tot = sum(1 for v in own.values() if v[0] == s); print('%s (%d of %d) inside %s' % (s, len(fs), tot, t)); [print('    %08x %s' % (a, f[:110])) for a, f in fs]
