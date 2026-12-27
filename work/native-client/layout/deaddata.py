"""deaddata.py OUTDIR FILE...: like deadglobals.py, for the stand-in data files: drops every variable, whatever its name, that no other object
refers to (directly or through an alias in use), then the declarations only those variables needed."""
import collections, re, sys; from pathlib import Path
sys.path[:0] = [str(Path(__file__).parent)]; import fold; from deadglobals import statements

clean = lambda s: re.sub(r'"(\\.|[^"\\])*"', '""', re.sub(r'//[^\n]*|/\*.*?\*/', '', s, flags=re.S))
words = lambda s: set(re.findall(r'[A-Za-z_]\w*', clean(s)))
def name(s):
    """the variable a statement defines or declares, or None"""
    h = clean(s).strip()
    if not h.endswith(';') or h.startswith(('#', 'template', 'using', 'typedef', 'friend')): return None
    h = re.sub(r'__declspec\s*\(\s*\w+(\s*\([^)]*\))?\s*\)', '', h).split('=')[0].rstrip(';').strip()
    if '(' in h or '{' in h: return None
    m = re.match(r'.*?[\s*&>]([A-Za-z_]\w*)\s*(\[[^;]*\])*\s*$', h, re.S); return m and m[1] if not re.match(r'(struct|class|union|enum)\s+\w+$', h) else None

def main(out, files):
    fold.copies(''); C = fold.comp(); refs = collections.Counter(); out.mkdir(parents=True, exist_ok=True); used = set()
    for q in fold.OBJ.glob('*.obj'):
        if q.name in fold.COP[3]:
            for n, v, sec, sc in fold.Coff(q).syms.values():
                if sc == 2 and sec == 0 and not v or sc == 105: refs[n] += 1
    for q in list((fold.L / 'client').rglob('*.cpp')):
        for a, b in re.findall(r'/alternatename:([^=\s"]+)=([^"\s]+)"', q.read_text(encoding='latin-1')):
            if refs[a]: used.add(b)
    for f in ('client/' + x + '.cpp' for x in files):
        src = (fold.L / f).read_bytes().decode('latin-1').replace('\r\n', '\n'); b, _ = C(f, src, C.flags(f))
        try: S = statements(src)
        except IndexError: print(f, 'names gone 0 (not parsed)', flush=True); continue
        alive = lambda n: any((refs[d] or d in used) and (d == '_' + n or d.startswith('?' + n + '@')) for d in b.defs)
        while True:
            use = collections.Counter(w for s in S for w in words(s)); drop = set()
            for i, s in enumerate(S):
                n = name(s)
                if n:
                    decl = sum(name(x) == n for x in S)
                    if use[n] <= decl and (not alive(n)): drop.add(i)
                elif (m := re.match(r'\s*(?:extern\s*"C"\s*)*[\w:\s*&<>]*?\b(\w+)\s*\([^{}]*\)\s*;', clean(s))) and '=' not in clean(s) and use[m[1]] <= sum(m[1] in words(x) and '=' not in clean(x) and '{' not in clean(x) for x in S): drop.add(i)
                elif (m := re.match(r'\s*(?:struct|class)\s+(\w+)\s*;', clean(s))) and use[m[1]] == 1: drop.add(i)
            if not drop: break
            S = [s for i, s in enumerate(S) if i not in drop]
        t = ''.join(S)
        while (u := re.sub(r'(?m)^[ \t]*(namespace \w+|extern "C")\s*\{\s*\}\n?', '', t)) != t: t = u
        m, e = C(f, t, C.flags(f))
        if m is None: print('compile', f, [x[-200:] for x in e.splitlines() if 'error' in x][:4]); (out / 'bad.cpp').write_bytes(t.encode('latin-1')); continue
        bad = [x for x in b.defs if x not in m.defs and (refs[x] or x in used)] + [x for x in b.funcs() if x not in m.funcs() and (x.startswith('??__E') or x in fold.LIVE and not re.search(r'^(\?\?_[C7R]|_)|@@[0-3]', x))]   # start-up code must stay
        print(f, 'names gone', len([x for x in b.defs if x not in m.defs]), 'lines', src.count('\n'), '->', t.count('\n'), 'BAD ' + str(bad[:4]) if bad else '')
        if not bad and t != src: (out / f[7:].replace('/', '__')).write_bytes(t.encode('latin-1'))

if __name__ == '__main__': main(Path(sys.argv[1]), sys.argv[2:])
