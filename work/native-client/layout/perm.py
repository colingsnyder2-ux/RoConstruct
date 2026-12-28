"""perm.py HOME REGEX OUT.txt [ROUNDS]: rewrite one inexact function in ways that keep its meaning, compile every variant, keep the best, repeat.
Review the diff of OUT.txt before use: swapping two statements is only checked by names, not by side effects."""
import sys, re, random, itertools; from pathlib import Path; from concurrent.futures import ThreadPoolExecutor
sys.path[:0] = [str(Path(__file__).parent)]; import fold, exact, hide_spans
C = fold.comp(); h = 'client/' + sys.argv[1] + '.cpp'; t = (fold.L / h).read_bytes().decode('latin-1').replace('\r\n', '\n'); fl = C.flags(h); pre = None  # a header snapshot changes the code
m0, e0 = C(h, t, fl); f = [x for x in m0.funcs() if x in exact.ADDR and re.search(sys.argv[2], x)][0]
def sc(m): return len(exact.diff(m, f, int(exact.ADDR[f], 16))) if m and f in m.defs else 10 ** 6
g = [x for x in hide_spans.spans(t, f)]
A = r'(?:[A-Za-z_][\w.]*(?:->[\w.]+)*(?:\([\w., ]*\))?(?:\[[^\[\]]*\])?|-?\d[\w.]*)'

GET = {}      # member -> inline getters that return it, from the shared headers
for x in Path(fold.ROOT / 'rebuild/2008-06/native-headers').rglob('*.h'):
    if 'variants' not in x.parts:
        for y in re.finditer(r'\b(\w+)\(\)\s*(?:const)?\s*\{\s*return (\w+);\s*\}', x.read_text(encoding='latin-1')):
            if not re.fullmatch(r'\d\w*|true|false|NULL|this', y[2]): GET.setdefault(y[2], set()).add(y[1])
BACK = {}
for k, v in GET.items():
    for x in v: BACK.setdefault(x, set()).add(k)


def muts(b):
    L = b.split('\n'); out = set(); add = lambda x: out.add(x) if x != b else None; sub = lambda s, e, r: add(b[:s] + r + b[e:])
    decl = re.compile(r'^(\t+)((?:const )?[\w:<>, ]+?[*&]? ?)(\w+)( = |\()(.+)\)?;$')
    for i in range(1, len(L) - 1):      # neighbouring statements
        x, y = L[i], L[i + 1]
        if x.endswith(';') and y.endswith(';') and re.match(r'\t*', x)[0] == re.match(r'\t*', y)[0] and not re.search(r'\b(return|break|continue|case|for)\b', x + y):
            dx, dy = re.match(r'^\t*(?:.*?\b)?(\w+)(?:\[[^=]*\]|\.\w+)* ?[-+*/]?= ', x), re.match(r'^\t*(?:.*?\b)?(\w+)(?:\[[^=]*\]|\.\w+)* ?[-+*/]?= ', y); names = lambda s: set(re.findall(r'\w+', s))
            if dx and dy and dx[1] not in names(y) and dy[1] not in names(x): add('\n'.join(L[:i] + [y, x] + L[i + 2:]))
    for i, l in enumerate(L):
        d = decl.match(l)
        if d and '=' in d[4] and 'static' not in l:
            v, e = d[3], d[5]; rest = '\n'.join(L[i + 1:]); uses = re.findall(r'\b%s\b' % v, rest); assigned = re.search(r'(\b%s(\.\w+|\[[^\]]*\])? ?([-+*/|&]?=[^=]|\+\+|--))|(&%s\b)|((\+\+|--)%s\b)' % (v, v, v), rest)
            if len(uses) in (1, 2) and not assigned: add('\n'.join(L[:i] + [re.sub(r'\b%s\b' % v, lambda _: e if re.fullmatch(A, e) else '(' + e + ')', rest)]))
            ty = d[2].rstrip()
            if '&' in ty: add('\n'.join(L[:i] + [d[1] + ty.replace('const ', '').replace('&', '').strip() + ' ' + v + ' = ' + e + ';'] + L[i + 1:]))
            elif '*' not in ty: add('\n'.join(L[:i] + [d[1] + 'const ' + ty.replace('const ', '') + '& ' + v + ' = ' + e + ';'] + L[i + 1:])); add('\n'.join(L[:i] + [d[1] + ty + ' ' + v + '(' + e + ');'] + L[i + 1:]))
            if '&' not in ty and not ty.startswith('const'):
                add('\n'.join(L[:i] + [d[1] + ty + ' ' + v + ';', d[1] + v + ' = ' + e + ';'] + L[i + 1:]))
                k = next((n for n in range(len(L)) if L[n] == '\t' * (len(d[1]) - 1) + '{'), None)
                if k is not None and k + 1 < i: add('\n'.join(L[:k + 1] + [d[1] + ty + ' ' + v + ';'] + L[k + 1:i] + [d[1] + v + ' = ' + e + ';'] + L[i + 1:]))
    for w in set(re.findall(r'\b[A-Za-z_]\w*\b', b)):      # member read <-> inline getter
        for g1 in GET.get(w, ()):
            for r in (r'(?<=[\w)\]]->)%s\b(?!\()(?! =[^=])', r'(?<=[\w)\]]\.)%s\b(?!\()(?! =[^=])', r'(?<![\w.>:&"])%s\b(?!\()(?! =[^=])'):
                H = list(re.finditer(r % w, b)); add(re.sub(r % w, g1 + '()', b))
                if len(H) > 1:
                    for x in H: sub(*x.span(), g1 + '()')
        for k in BACK.get(w, ()):
            H = list(re.finditer(r'\b%s\(\)' % w, b)); add(re.sub(r'\b%s\(\)' % w, k, b))
            if len(H) > 1:
                for x in H: sub(*x.span(), k)
    for o in ('+', '*', '==', '!='):
        for x in re.finditer(r'(?<![\w.)\]*/%%-] )(?<![*/%%-])(%s) %s (%s)(?= ?[;,)&|?<>=]|\n)' % (A, re.escape(o), A), b): sub(*x.span(), '%s %s %s' % (x[2], o, x[1]))
    for x in re.finditer(r'(%s) (<|>|<=|>=) (%s)(?= ?[;,)&|?])' % (A, A), b): sub(*x.span(), '%s %s %s' % (x[3], {'<': '>', '>': '<', '<=': '>=', '>=': '<='}[x[2]], x[1]))
    for x in re.finditer(r'!(%s)(?=[ );])' % A, b): sub(*x.span(), x[1] + ' == 0')
    for x in re.finditer(r'(%s) (==|!=) (?:0|NULL|false)(?=[ );])' % A, b): sub(*x.span(), ('!' if x[2] == '==' else '') + x[1])
    for x in re.finditer(r'(?m)^(\t+)(%s) ([-+*/])= (.+);$' % A, b): sub(*x.span(), '%s%s = %s %s (%s);' % (x[1], x[2], x[2], x[3], x[4]))
    for x in re.finditer(r'(?m)^(\t+)if \((.+?) && (.+)\)$', b):      # nested ifs when there is no else
        n = b[x.end():]; body = re.match(r'\n%s\{\n.*?\n%s\}|\n%s\t[^\n]*;' % (x[1], x[1], x[1]), n, re.S)
        if body and not re.match(r'\n\t*else', n[body.end():]) and x[2].count('(') == x[2].count(')') and '||' not in x[0]: sub(x.start(), x.end() + body.end(), '%sif (%s)\n%s{\n%sif (%s)%s\n%s}' % (x[1], x[2], x[1], x[1], x[3], body[0], x[1]))
    for x in re.finditer(r'(?m)^(\t+)if \((.+)\)(\n\1\{\n.*?\n\1\}|\n\1\t[^\n]*;)\n\1else(\n\1\{\n.*?\n\1\}|\n\1\t[^\n]*;)$', b, re.S):
        if '\n' not in x[2]: sub(*x.span(), '%sif (!(%s))%s\n%selse%s' % (x[1], x[2], x[4], x[1], x[3]))
    return [x for x in out if x.count('{') == x.count('}')]


if not g: sys.exit('no text for ' + f)
s, e, _ = g[0]; best, b = sc(m0), t[s:e]; seen = {b}; random.seed(1); print(best, f, flush=True)
with ThreadPoolExecutor(3) as ex:
    plateau = [b]
    for r in range(int(sys.argv[4]) if len(sys.argv) > 4 else 6):
        c = [y for x in plateau for y in muts(x) if y not in seen]; random.shuffle(c); c = c[:260]; seen.update(c)
        if not c: break
        R = sorted(zip(ex.map(lambda x: sc(C(h, t[:s] + x + t[e:], fl, pre)[0]), c), range(len(c)))); lo = R[0][0]; print('round', r, len(c), 'variants, best', lo, [x[0] for x in R[:6]], sum(x[0] >= 10 ** 6 for x in R), 'failed', flush=True)
        if lo < best: best = lo; plateau = [c[i] for n, i in R if n == lo][:4]; b = plateau[0]
        elif lo == best: plateau = [c[i] for n, i in R if n == lo][:6]      # equal score: walk on
        else: break
        if not best: break
z = t[:s] + b + t[e:]; Path(sys.argv[3]).write_text(z, encoding='latin-1', newline='\n'); print('final without header snapshot:', sc(C(h, z, fl)[0]))
