"""sweep.py SNIPPET.txt [MAX] [--auto]: search the spellings of a hand.py snippet (its <<<a|||b>>> choices; --auto adds declaration forms,
operand swaps and += forms for every line) in parallel in the home file, up to MAX compiles. An exact one is written back."""
import difflib, random, re, sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold, hand


def go(a):
    s, c = a; head, body = s.split('\n', 1); f, h = ['client/%s.cpp' % x for x in head[3:].split()]; C = fold.comp(); i = iter(c); fl = C.flags(h); x = re.match(r'//! (.*)\n', body)
    if x: fl += ' ' + x[1]; body = body[x.end():]
    t = hand.place((fold.L / h).read_bytes().decode('latin-1').replace('\r\n', '\n'), re.sub(r'<<<.*?>>>', lambda m: next(i), body, flags=re.S))
    m, e = C(h, t, fl, fold.leading(t))
    if m is None: return 10 ** 6, c, 'compile ' + e.split('error ')[-1][:150]
    O = fold.Coff(fold.OBJ / fold.on(f)); n = 0; msg = []
    for x in O.strong():
        ys = hand.finish.find(m, x) or [y for y in m.defs if y == x]
        if not ys: return 10 ** 5, c, 'not emitted ' + x
        a, b = hand.trysrc.body(O, x), hand.trysrc.body(m, ys[0])
        d = [l for l in difflib.unified_diff(hand.dis(a[0]), hand.dis(b[0]), lineterm='', n=0) if l[:2] not in ('@@', '--', '++')]; n += len(d); msg += d
    return n, c, '; '.join(msg[:8])


A = r'[\w.]+(?:(?:->|\.)\w+(?:\(\))?|\(\))*'


def spell(l):
    """other natural spellings of one statement line: declaration form, += form, swapped operands of products and sums"""
    out = [l]; ind = re.match(r'\s*', l)[0]
    if not l.rstrip().endswith(';') or re.match(r'\s*(for|if|return|while|else)\b', l) and '*' not in l: return out
    for m in re.finditer(r'(?<![\w.)>*/])(%s) ([*+]) (%s)(?![\w.(]| [*/])' % (A, A), l): out.append(l[:m.start()] + '%s %s %s' % (m[3], m[2], m[1]) + l[m.end():])
    m = re.match(r'(\s*)((?:const )?[\w:]+) (\w+) = (.*);$', l)
    if m and m[2] not in ('return', 'delete'):
        out.append('%s%s %s(%s);' % m.groups())
        if not m[2].startswith('const'): out += ['%s%s %s;\n%s%s = %s;' % (ind, m[2], m[3], ind, m[3], m[4]), ind + 'const ' + l.strip()]
    m = re.match(r'(\s*)([\w.]+) ([-+*])= (.*);$', l)
    if m: out.append('%s%s = %s %s %s;' % (m[1], m[2], m[2], m[3], m[4]))
    m = re.match(r'(\s*)([\w.]+) = \2 ([-+*]) (\w.*);$', l)
    if m: out.append('%s%s %s= %s;' % m.groups())
    return list(dict.fromkeys(out))


def auto(s):
    """keep the snippet's own choices, add spellings for every other line"""
    return ''.join(x if x.startswith('<<<') else '\n'.join('<<<%s>>>' % '|||'.join(v) if len(v := spell(l)) > 1 else l for l in x.split('\n')) for x in re.split(r'(<<<.*?>>>)', s, flags=re.S))


def climb(s, k):
    """random samples, then keep changing one or two choices of the best one"""
    cs = [x.split('|||') for x in re.findall(r'<<<(.*?)>>>', s, re.S)]; rnd = random.Random(1); seen = {}; first = tuple(c[0] for c in cs)
    with ProcessPoolExecutor(10) as ex:
        while len(seen) < k:
            b = sorted(seen.items(), key=lambda x: x[1][0])[:6]; new = {first} if not seen else set()
            for _ in range(2000):
                if len(new) >= 100: break
                c = list(rnd.choice(b)[0] if b else first)
                for i in rnd.sample(range(len(cs)), min(len(cs), rnd.choice((1, 1, 2, 3)))): c[i] = rnd.choice(cs[i])
                if tuple(c) not in seen: new.add(tuple(c))
            if not new: break
            for n, c, m in ex.map(go, [(s, c) for c in new], chunksize=3): seen[c] = n, m
            if min(v[0] for v in seen.values()) == 0: break
    return len(seen), sorted(((n, c, m) for c, (n, m) in seen.items()), key=lambda x: x[0])


if __name__ == '__main__':
    p = Path(sys.argv[1]); s = p.read_text(encoding='latin-1').replace('\r\n', '\n'); h = s.split('\n', 2)
    if '--auto' in sys.argv: sys.argv.remove('--auto'); s = re.sub(r'(?s)^((?://[@!<+][^\n]*\n)+)(.*)', lambda m: m[1] + auto(m[2]), s)
    n, r = climb(s, int(sys.argv[2]) if len(sys.argv) > 2 else 400); print('%s: %d tried' % (p.stem, n))
    for n, c, m in r[:3]: print('  %d %s' % (n, m))
    if n == 0 or r[0][0] == 0: i = iter(r[0][1]); p.write_text(re.sub(r'<<<.*?>>>', lambda m: next(i), s, flags=re.S), encoding='latin-1', newline='\n'); print('  EXACT: snippet updated')
    elif '-v' in sys.argv: print([x.strip()[:90] for x in r[0][1]])
