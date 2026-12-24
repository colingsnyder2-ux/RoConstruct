"""clean_aliases.py [--write]: drop /alternatename linker pragmas that do nothing: the stand-in name is defined by a unit, or no unit
(and no recipe library) refers to it, directly or as the target of another alias that is still needed."""
import re, struct, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold
RX = re.compile(r'#\s*pragma\s+comment\s*\(\s*linker\s*,\s*"/alternatename:([^=\s"]+)=([^"]+)"\s*\)')
defs, refs = set(), set()
gate = (fold.SG / 'last-clean.txt').read_text().split()[-1]      # only what the last clean gate linked: more units are compiled than linked
linked = [Path(l.strip().strip('"')) for l in (fold.SG / gate / 'srcgate.rsp').read_text().splitlines() if l.strip().strip('"').endswith('.obj')]
assert len(linked) > 500, 'no object list in the last clean gate'
for o in linked:
    if not o.exists(): sys.exit('missing object %s: compile first' % o)
    for n, val, sec, sc in fold.Coff(o).syms.values():
        if sc == 2: (defs if sec > 0 or (sec == 0 and val) else refs).add(n)
        elif sc == 105: refs.add(n)
for lib in (fold.SG / 'libs').glob('*.lib'):          # names in the recipe libraries' own references are not indexed: scan their text
    b = lib.read_bytes(); refs |= {m.decode('latin-1') for m in re.findall(rb'[\x21-\x7e]{6,}', b)}
F = {p: p.read_text(encoding='latin-1') for p in (fold.L / 'client').rglob('*.cpp') if 'alternatename' in p.read_text(encoding='latin-1')}
al = [(p, m[0], m[1], m[2]) for p, t in F.items() for m in RX.finditer(t)]; keep = {i for i, (_, _, a, b) in enumerate(al) if a in refs and a not in defs}
while True:
    tg = {al[i][3] for i in keep}; more = {i for i, (_, _, a, b) in enumerate(al) if i not in keep and a in tg and a not in defs}
    if not more: break
    keep |= more
seen, dup = {}, 0
for i in sorted(keep):
    if (al[i][2], al[i][3]) in seen: keep.discard(i); dup += 1
    seen[al[i][2], al[i][3]] = i
print(len(al), 'aliases in', len(F), 'files;', len(keep), 'needed;', sum(al[i][2] in defs for i in range(len(al)) if i not in keep), 'already defined;', dup, 'repeated')
if '--write' in sys.argv:
    for p in F:
        bad = [al[i][1] for i in range(len(al)) if al[i][0] == p and i not in keep]; b = p.read_bytes().decode('latin-1'); out = []
        left = list(bad)
        for l in b.split('\n'):
            m = RX.search(l)
            if m and m[0] in left and l.strip().startswith('#'): left.remove(m[0]); continue
            out.append(l)
        if len(out) != len(b.split('\n')): p.write_bytes('\n'.join(out).encode('latin-1'))
