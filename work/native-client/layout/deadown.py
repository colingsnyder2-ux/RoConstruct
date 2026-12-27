"""deadown.py OUTDIR [LAYER...]: remove functions a unit writes itself but nothing in the program uses (not live, no undefined reference), whatever
their name, then the structs, prototypes and typedefs only they needed. Pieces go one group at a time; a group stays when the object would lose a
live function, change another function or stop compiling. Start-up code (??__E) must stay. A later LAYER's text of a file wins."""
import collections, re, sys; from pathlib import Path
sys.path[:0] = [str(Path(__file__).parent)]; import fold; from deadglobals import statements; from deaddata import clean, words

def pattern(d):
    if m := re.match(r'\?\?[01](\w+)@@', d): return r'\b%s\s*::\s*~?%s\s*\(' % (m[1], m[1])
    if m := re.match(r'\?(\w+)@(\w+)@@[QAIMUES]', d): return r'\b%s\s*::\s*%s\s*\(' % (m[2], m[1])
    if m := re.match(r'\?(\w+)@@Y', d) or re.match(r'[_@](\w+?)(?:@\d+)?$', d): return r'^[^;=#{]*\b%s\s*\([^;{]*\)\s*(?:const\s*)?\{' % re.escape(m[1])

def main(out, layers):
    fold.copies(''); C = fold.comp(); out.mkdir(parents=True, exist_ok=True); refs = set(); D = {}; K = fold.L / 'client'; total = 0
    key = {'client_' + p.relative_to(K).as_posix().replace('/', '_') + '.obj': p for p in K.rglob('*.cpp') if not re.search(r'raknet|ABSORB|LinkerAliases', p.as_posix())}
    for q in fold.OBJ.glob('*.obj'):
        if q.name in fold.COP[3]:
            c = fold.Coff(q); refs |= {n for n, v, sec, sc in c.syms.values() if sec == 0 and (sc == 2 and not v or sc == 105)}
            if q.name in key: D[q.name] = list(c.funcs())
    for p in K.rglob('*.cpp'): refs |= {b for a, b in re.findall(r'/alternatename:([^=\s"]+)=([^"\s]+)"', p.read_text(encoding='latin-1'))}      # an alias target is in use
    for o, F in sorted(D.items()):
        pats = [p for d in F if d not in fold.LIVE and d not in refs and not d.startswith(('??_', '??__', '__')) and (p := pattern(d))]
        n = key[o].relative_to(K).as_posix(); f = 'client/' + n; p = key[o]
        for l in layers:
            if n in ((l / 'delete.txt').read_text().split() if (l / 'delete.txt').exists() else []): p = None; break
            if (l / n.replace('/', '__')).exists(): p = l / n.replace('/', '__')
        if not p: continue
        src = p.read_bytes().decode('latin-1').replace('\r\n', '\n')
        if '\n#line' in src or not any(re.search(x, clean(src), re.M) for x in pats): continue
        try: S = statements(src)
        except IndexError: print(n, 'not parsed'); continue
        dead = [i for i, s in enumerate(S) if clean(s).rstrip().endswith('}') and not re.match(r'\s*(namespace|extern "C"\s*\{|struct|class|template\s*<\s*>\s*struct)', clean(s)) and any(re.search(x, clean(s).split('{')[0] + '{') for x in pats)]
        if not dead: continue
        b, e = C(f, src, C.flags(f))
        if not b: print(n, 'base does not compile'); continue
        def ok(gone):
            m, _ = C(f, ''.join(s for i, s in enumerate(S) if i not in gone), C.flags(f))
            return m and not any(d not in m.defs and (d in refs or d.startswith('??__E') or d in fold.LIVE) for d in b.defs) and all(h[0] == b.funcs()[d][0] for d, h in m.funcs().items() if d in b.funcs() and d in fold.LIVE)
        gone = set(dead)
        if not ok(gone):
            gone = set()
            for i in dead:
                if ok(gone | {i}): gone.add(i)
        if not gone: print(n, 'all', len(dead), 'needed', flush=True); continue
        while True:      # types and declarations nothing else names
            use = collections.Counter(w for i, s in enumerate(S) if i not in gone for w in words(s)); more = set()
            for i, s in enumerate(S):
                h = clean(s).strip()
                if i in gone or '\n#' in s or h.startswith('#'): continue
                m = re.match(r'(?:struct|class|union|enum)\s+(\w+)[^;{(]*(?:;$|\{.*\};$)', h, re.S) or re.match(r'typedef\b.*?(\w+);$', h, re.S) or re.match(r'typedef\b.*?\*\s*(\w+)\)\s*\(.*;$', h, re.S) or re.match(r'(?:extern\s*(?:"")?\s*)?[\w:\s*&<>]*?\b(\w+)\s*\([^{}=]*\);$', h, re.S)
                if m and use[m[1]] == 1: more.add(i)
            if not more or not ok(gone | more): break
            gone |= more
        t = ''.join(s for i, s in enumerate(S) if i not in gone)
        while (u := re.sub(r'(?m)^[ \t]*(namespace \w*|extern "C")\s*\{\s*\}\n?', '', t)) != t: t = u
        t = re.sub(r'\n{3,}', '\n\n', t); k = src.count('\n') - t.count('\n'); total += k
        if not C(f, t, C.flags(f))[0]: print(n, 'final text does not compile'); continue
        (out / n.replace('/', '__')).write_bytes(t.encode('latin-1')); print(n, len(gone), 'pieces', k, 'lines, kept', len(set(dead) - gone), flush=True)
    print(total, 'lines')

if __name__ == '__main__': main(Path(sys.argv[1]), [Path(x) for x in sys.argv[2:]])
