"""deadglobals.py OUTDIR [LAYER...]: drop hand-copied globals (g_00826be0 = {...}) that nothing reads, then the extern lines only they used.
A name goes when no other object refers to it (directly or through an alias a unit uses) and no other source file mentions it.
LAYER folders (see assemble.py) replace the tree's text of the files they hold."""
import collections, re, sys; from pathlib import Path
sys.path[:0] = [str(Path(__file__).parent)]; import fold

NAME = r'\w*_[0-9a-f]{8}\w*|sDoubleValue'
def statements(t):
    """top-level pieces of a file: text up to ; or } or a TYPEDESC(...) line, comments and strings respected"""
    out, i, a, d, n = [], 0, 0, 0, len(t)
    while i < n:
        c = t[i]
        if t.startswith('//', i) or (c == '#' and not t[t.rfind('\n', 0, i) + 1:i].strip()):
            while i < n and t[i] != '\n': i += 2 if t[i] == '\\' else 1
            if not t[a:i].strip().startswith(('//', '#')) or d: continue
            out.append(t[a:i + 1]); i += 1; a = i; continue
        if c in '"\'':
            i += 1
            while t[i] != c: i += 2 if t[i] == '\\' else 1
        elif c in '{(': d += 1 if not (c == '{' and re.search(r'(extern "C"|namespace\s*\w*)\s*$', t[a:i])) else 0; 
        elif c in '})': d -= 1 if d else 0
        i += 1
        if d == 0 and (c == ';' or c == ')' and re.match(r'\s*TYPEDESC\(', t[a:i]) or c == '{' or c == '}' and not re.match(r'\s*(;|\w+\s*[\[=;])', t[i:i + 120]) and '=' not in t[a:i]):
            if i < n:      # keep a comment that ends the line with its statement
                m = re.match(r'[ \t]*(//[^\n]*)?\n', t[i:]); i += m.end() if m else 0
            out.append(t[a:i]); a = i
    return out + [t[a:]]


def main(out, layers):
    fold.copies(''); C = fold.comp(); refs, defs = collections.Counter(), collections.defaultdict(set); la = (fold.L / 'client/app/util/LinkerAliases.cpp').read_text(encoding='latin-1')
    al = {b: a for a, b in re.findall(r'/alternatename:([^=\s"]+)=([^"\s]+)"', la)}; out.mkdir(parents=True, exist_ok=True)
    for q in fold.OBJ.glob('*.obj'):
        if q.name in fold.COP[3]:
            for n, v, sec, sc in fold.Coff(q).syms.values():
                if sc == 2 and sec == 0 and not v: refs[n] += 1
                elif sc == 2 and sec > 0: defs[q.name].add(n)
    rd = lambda p: p.read_bytes().decode('latin-1').replace('\r\n', '\n'); src = {p.relative_to(fold.L).as_posix(): rd(p) for d in ('client', 'libraries') for p in (fold.L / d).rglob('*.c*') if p.is_file() and not p.name.startswith('ABSORB')}; src.pop('client/app/util/LinkerAliases.cpp')
    for l in layers:
        for p in l.glob('*__*.cpp'): src['client/' + p.name.replace('__', '/')] = rd(p)
    ment = {f: collections.Counter(re.findall(NAME, t)) for f, t in src.items()}
    for f in sorted(src):
        dead = {}
        for s in defs.get(fold.on(f), ()):
            m = re.search(r'(?:g|vt|dz\w?)_\w*?[0-9a-f]{8}', s)
            if m and not s.startswith(('__imp', '@')) and not refs[s] and not refs[al.get(s, '')]:
                b = next((x for x in ment[f] if x in s and m[0].endswith(x[-8:]) and x.endswith(m[0][-8:])), None)
                if b and not any(c[b] for g, c in ment.items() if g != f): dead[b] = s
        if not dead: continue
        S = statements(src[f]); n0 = src[f].count('\n'); assert ''.join(S) == src[f], f
        while True:
            use = collections.Counter(w for s in S for w in set(re.findall(NAME, s))); drop = set()
            for i, s in enumerate(S):
                w = re.findall(NAME, re.sub(r'//[^\n]*', '', s)); head = re.sub(r'//[^\n]*', '', s).split('=')[0]; nm = re.findall(NAME, head)
                if s.strip().startswith(('//', '#')) or not nm or '{' in head and '=' not in s and 'TYPEDESC' not in s: continue
                nm = nm[-1] if 'TYPEDESC' not in s else nm[0]
                if ('=' in s or 'TYPEDESC' in s or not re.match(r'\s*extern', s)) and '(' not in head.replace('TYPEDESC(', '').replace('align(', '') and nm in dead and use[nm] - sum(bool(re.match(r'\s*extern[^=]*;', x)) and nm in x for x in S) <= 1: drop.add(i)
                elif re.match(r'\s*extern[^={]*;', s) and all(bool(re.match(r'\s*extern[^={]*;', x)) for x in S if nm in re.findall(NAME, re.sub(r'//[^\n]*', '', x))): drop.add(i)
            if not drop: break
            S = [s for i, s in enumerate(S) if i not in drop]
        t = ''.join(S)
        if t == src[f]: continue
        m, e = C(f, t, C.flags(f)); b, _ = C(f, src[f], C.flags(f))
        if m is None: print('compile', f, [x[-160:] for x in e.splitlines() if 'error' in x][:3]); continue
        lost = {x for x in b.defs if x not in m.defs}; bad = [x for x in lost if refs[x] or x in fold.LIVE and x in m.funcs()]
        new = [n for n, h in m.funcs().items() if (o := b.funcs().get(n)) and o[0] != h[0]]
        print(f, 'globals gone', len(lost), 'lines', n0, '->', t.count('\n'), 'BAD ' + str(bad[:3]) if bad else '', 'changed ' + str(new[:3]) if new else '', flush=True)
        if not bad: (out / f[7:].replace('/', '__')).write_bytes(t.encode('latin-1'))


if __name__ == '__main__': main(Path(sys.argv[1]), [Path(x) for x in sys.argv[2:]])
