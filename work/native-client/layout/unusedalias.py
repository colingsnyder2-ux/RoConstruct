"""unusedalias.py GATE.json: like deadalias.py, over all aliases: adds every LinkerAliases line whose name no object of the last build,
no changed text of GATE.json and no prebuilt library refers to."""
import collections, json, re, sys; from pathlib import Path
sys.path[:0] = [str(Path(__file__).parent)]; import fold
G = Path(sys.argv[1]); g = json.loads(G.read_text()); la = 'client/app/util/LinkerAliases.cpp'; fold.copies(''); C = fold.comp()
T = (fold.L / la).read_bytes().decode('latin-1').replace('\r\n', '\n'); refs = set(); defs = set()
gone = {fold.on(o['path']) for o in g if o['op'] == 'delete'} | {fold.on(f) for o in g if o['op'] == 'fold' for f in o['from']} | {fold.on(o['into']) for o in g if 'into' in o}
und = lambda c: {n for n, v, sec, sc in c.syms.values() if sec == 0 and (sc == 2 and not v or sc == 105)}
for q in fold.OBJ.glob('*.obj'):
    if q.name in fold.COP[3] and q.name not in gone: c = fold.Coff(q); refs |= und(c); defs |= set(c.defs)
for o in g:
    if 'text' in o:
        m, e = C(o['into'], Path(o['text']).read_text(encoding='latin-1'), o.get('flags') or C.flags(o['into'])); assert m, (o['into'], e[:300]); refs |= und(m); defs |= set(m.defs)
tag = [x.split()[1] for x in (fold.SG / 'last-clean.txt').read_text().splitlines() if x.startswith('clean')][-1]
libs = b''.join(Path(x).read_bytes() for x in re.findall(r'"([^"/]*[\\/][^"]*\.lib)"', (fold.SG / tag / 'srcgate.rsp').read_text(encoding='latin-1', errors='replace'), re.I) if Path(x).exists())
A = [(l, m[1], m[2]) for l in T.split('\n') if (m := re.search(r'/alternatename:([^=\s"]+)=([^"\s]+)"', l))]
keep = {a for _, a, _ in A if a not in defs and (a in refs or a.encode() + b'\0' in libs)}
while (more := {b for _, a, b in A if a in keep} - keep - defs): keep |= more
rm = [l for l, a, _ in A if a not in keep]; s = next(o for o in g if o['op'] == 'subst' and o['files'] == [la])
old = {p[0] for p in s['pairs'] if p[0]}; s['pairs'] = [[x, ''] for x in sorted(old | {l + '\n' for l in rm})]
G.write_text(json.dumps(g, indent=1)); print(len(A), 'aliases,', len(s['pairs']), 'dropped; library bytes', len(libs))
