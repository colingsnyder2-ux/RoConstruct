"""deadtwins.py OUTDIR [SKIP...]: drop address-named functions (fn_XXXXXXXX) that nothing calls and whose real, paired function exists elsewhere (addr.json).
Repeats until nothing changes, then drops their unused extern declarations. Writes the changed files to OUTDIR (path with / as __); compile and gate them after."""
import re, json, sys, collections; from pathlib import Path
R = Path(__file__).resolve().parents[3]; L = R / 'rebuild/2008-06/layout/client'; out = Path(sys.argv[1]); out.mkdir(parents=True, exist_ok=True); skip = set(sys.argv[2:])
real = {a for n, (a, _) in json.loads((R / 'out/one-build/addr.json').read_text()).items() if not re.search(r'fn_0|Fn0|^\$|^__', n)}
T = {p: p.read_bytes().decode('latin-1').replace('\r\n', '\n') for p in L.rglob('*.cpp')}; O = dict(T)
X = '\n'.join(p.read_text(encoding='latin-1') for p in L.parent.rglob('*.c*') if L not in p.parents and p.suffix in ('.cpp', '.c', '.cc'))  # library units call some stand-ins too
D = re.compile(r'(?:^//[^\n]*\n)*^(?!#|//)(?:extern "C" )?[\w:<>*& ]+?\bfn_([0-9a-f]{8})\([^;{}]*\)\s*\{', re.M)
def end(t, i):  # matching brace, outside strings and comments
    d = 0
    for m in re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|[{}]', re.S).finditer(t, i):
        d += {'{': 1, '}': -1}.get(m[0], 0)
        if d == 0 and m[0] == '}': return m.end()
EX = re.compile(r'^extern "C" [^;{}\n]*\bfn_([0-9a-f]{8})\([^;{}]*\);[^\n]*\n', re.M); gone = []
while True:
    use = collections.Counter(a for t in [X, *T.values()] for a in re.findall(r'fn_([0-9a-f]{8})\b', re.sub(r'//[^\n]*', '', EX.sub('', t)))); n = len(gone)
    for p, t in T.items():
        if p.name in skip: continue
        for m in reversed(list(D.finditer(t))):
            e = end(t, m.end() - 1)
            if m[1] in real and use[m[1]] == 1 and e and t[e:e + 1] in ('\n', ''): gone.append((m[1], p.name, t.count('\n', m.start(), e) + 1)); t = t[:m.start()].rstrip('\n') + '\n\n' + t[e:].lstrip('\n')
        T[p] = t
    if len(gone) == n: break
dead = {a for a, _, _ in gone}
for p, t in T.items():
    if t == O[p]: continue
    c = collections.Counter(re.findall(r'fn_([0-9a-f]{8})\b', re.sub(r'//[^\n]*', '', t)))
    for m in reversed(list(EX.finditer(t))):
        if c[m[1]] == 1: t = t[:m.start()] + t[m.end():]
    (out / p.relative_to(L).as_posix().replace('/', '__')).write_bytes(re.sub(r'\n{4,}', '\n\n\n', t).encode('latin-1')); T[p] = t
print(len(gone), 'functions,', sum(g[2] for g in gone), 'lines, files', sum(T[p] != O[p] for p in T), 'total lines saved', sum(O[p].count('\n') - T[p].count('\n') for p in T))
for g in sorted(gone, key=lambda g: g[1]): print(*g)
