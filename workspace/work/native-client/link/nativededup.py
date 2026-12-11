"""nativededup.py GATE : strict-same rows (dupclass.py GATE strict) whose LOSER obj is a rebuild/2008-06/native-classes/<stem>.cpp:
cut the loser's single out-of-line Class::method definition (rmfunc), leave `// dedup:` comment. Skips templates, loser==winner,
overloads (!=1 match), free functions. Prints cut list; writes rounds/nativededup-GATE.tsv (src, qualname, winner). 12-07."""
import re, sys
from pathlib import Path
H = Path(__file__).resolve().parent; R = H.parents[2]; sys.path.insert(0, str(H)); import rmfunc
import os; DRY = os.environ.get('DRY'); gate = sys.argv[1]; cuts = []
def qual(sym):
    m = re.match(r'\?(\?[01])?([A-Za-z_]\w*)@([A-Za-z_]\w*)@', sym)
    if not m or sym.startswith('??$') or sym.startswith('??_') or '$' in sym.split('@@')[0]: return None
    k, a, b = m.groups()
    return ("%s::%s" % (a, a) if k == "??0" else "%s::~%s" % (a, a) if k == "??1" else "%s::%s" % (b, a))
for l in open(H / 'rounds' / ('dupclass-%s-strict.tsv' % gate)):
    k, sym, loser, winner = l.rstrip('\n').split('\t')
    if k != 'same' or loser == winner: continue
    src = R / 'rebuild/2008-06/native-classes' / (loser[:-4] + '.cpp')
    q = qual(sym)
    if not q or not src.exists(): continue
    s = src.read_text(encoding='latin-1')
    if len(re.findall(r'(?m)^[^\n;{}#/]*' + re.escape(q) + r'\s*\([^;{}]*?\)[^;{}]*\{', s)) != 1: continue
    if DRY:
        cuts.append((src.relative_to(R).as_posix(), q, winner)); continue
    n0 = s.count('\n')
    if rmfunc.remove(str(src), q):
        t = open(src, encoding='latin-1', newline='').read()
        nl = '\r\n' if '\r\n' in t else '\n'
        # 12-07: keep the line count so later __LINE__ (asserts) do not shift (G3DRenderDevice regressed 4 rows)
        t = t.replace('// removed: dead (OPT:REF), no original identity: ' + q, '// dedup: %s defined in %s' % (q, winner) + nl * max(0, n0 - t.count('\n')), 1)
        open(src, 'w', encoding='latin-1', newline='').write(t); cuts.append((src.relative_to(R).as_posix(), q, winner))
if not DRY: (H / 'rounds' / ('nativededup-%s.tsv' % gate)).write_text(''.join('\t'.join(c) + '\n' for c in cuts))
if DRY: print(*sorted({c[0] for c in cuts}), sep=chr(10))
print(len(cuts), 'cuts in', len({c[0] for c in cuts}), 'units')
