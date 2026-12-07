"""layoutdedup.py GATE OUTDIR : for every `same` row of rounds/dupclass-GATE.tsv (byte-identical duplicate) whose LOSER is a layout unit
(client_*.cpp.obj), cut the loser's out-of-line definition from a scratch copy of its pinned snapshot text (rmfunc), so the winner's
identical copy is the only one. Only simple names (?name@Class@..., ??0/??1 ctor/dtor); skipped: templates, operators, >1 or 0 matching
definitions. Writes OUTDIR/<REL> + OUTDIR/cuts.tsv. Then: layoutpatch.py + layoutbatch.sh + qd (rows new must stay empty). 12-07."""
import os, re, sys, shutil, collections
from pathlib import Path
H = Path(__file__).resolve().parent; R = H.parents[2]; sys.path.insert(0, str(H)); import rmfunc
gate, out = sys.argv[1], Path(sys.argv[2]); snap = R / 'rebuild/2008-06/layout-snapshot'
units = {}
for p in snap.rglob('*.cpp'):
    rel = p.relative_to(snap).as_posix(); units[rel.replace('/', '_').lower() + '.obj'] = rel
def qual(sym):
    m = re.match(r'\?(\?[01])?([A-Za-z_]\w*)@([A-Za-z_]\w*)@', sym)
    if not m or sym.startswith('??$') or sym.startswith('??_'): return None
    k, a, b = m.groups()
    return '%s::%s' % (a, a) if k == '??0' else '%s::~%s' % (a, a) if k == '??1' else '%s::%s' % (b, a)
cuts, skip = [], collections.Counter()
for l in open(H / 'rounds' / ('dupclass-%s.tsv' % gate)):
    k, sym, loser, winner = l.rstrip('\n').split('\t')
    if k != 'same' or loser.lower() not in units: continue
    q = qual(sym)
    if not q: skip['name'] += 1; continue
    rel = units[loser.lower()]; dst = out / rel
    if not dst.exists(): dst.parent.mkdir(parents=True, exist_ok=True); shutil.copy(snap / rel, dst)
    s = open(dst, encoding='latin-1').read()
    n = len(re.findall(r'(?m)^[^\n;{}#/]*' + re.escape(q) + r'\s*\([^;{}]*?\)[^;{}]*\{', s))
    if n != 1: skip['defs=%d' % min(n, 2)] += 1; continue
    if rmfunc.remove(str(dst), q): cuts.append((rel, q, sym, winner))
(out / 'cuts.tsv').write_text(''.join('\t'.join(c) + '\n' for c in cuts))
for p in out.rglob('*.cpp'):   # drop untouched copies
    if (snap / p.relative_to(out)).read_bytes() == p.read_bytes(): p.unlink()
print(len(cuts), 'cuts in', len({c[0] for c in cuts}), 'units; skipped', dict(skip))
