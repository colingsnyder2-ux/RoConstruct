"""movefn.py LAYER SRC DST NAME [SRC DST NAME ...]: move the definition(s) of Class::fn from SRC.cpp to the end of DST.cpp (paths under client/), score both files, and stage them in LAYER when no function gets worse.
Missing declarations are looked for in SRC's includes. Later moves see the text earlier ones staged."""
import re, sys; from pathlib import Path
sys.path[:0] = [str(Path(__file__).parent)]; import fold, exact
C = fold.comp(); LAY = Path(sys.argv[1]); nm = lambda h: h.replace('/', '__') + '.cpp'; F = lambda h: 'client/%s.cpp' % h
def text(h):
    p = LAY / nm(h); return (p if p.exists() else fold.L / F(h)).read_bytes().decode('latin-1').replace('\r\n', '\n')
def score(h, t):
    m, e = C(F(h), t, C.flags(F(h)))
    if not m: return None, [l[-170:] for l in e.splitlines() if 'error' in l][:2]
    return {n: len(exact.diff(m, n, int(exact.ADDR[n], 16))) for n in m.funcs() if n in exact.ADDR}, None
def cut(t, name):
    """(text without it, [definition with its comment], enclosing namespaces)"""
    ls = t.split('\n'); got = []; ns = None; i = 0
    while i < len(ls):
        if re.match(r'\s*[\w:<>,&*~\s]*?(?<![\w:])%s\s*\(' % re.escape(name), ls[i]) and not re.match(r'\s*(return|if|while|//)', ls[i]):
            j = i; d = 0; seen = False
            while j < len(ls):
                s = re.sub(r'"(\\.|[^"])*"|\'(\\.|[^\'])*\'|//.*', '', ls[j]); d += s.count('{') - s.count('}'); seen |= '{' in s
                if seen and d == 0 or not seen and s.rstrip().endswith(';'): break
                j += 1
            if not seen: i = j + 1; continue
            k = i
            while k and ls[k-1].strip().startswith('//'): k -= 1
            ind = len(ls[i]) - len(ls[i].lstrip('\t')); ns = []; q = k; want = ind - 1
            while q and want >= 0:
                q -= 1; m = re.match(r'(\t*)namespace\s*(\w*)\s*$', ls[q])
                if m and len(m[1]) == want: ns.insert(0, m[2]); want -= 1
            got.append('\n'.join(ls[k:j+1])); del ls[k:j+1]
            if k < len(ls) and not ls[k].strip(): del ls[k]
            i = k; continue
        i += 1
    return '\n'.join(ls), got, ns
def put(t, fns, ns):
    b = '\n\n'.join(fns); t = t.rstrip('\n'); last = [m for m in re.finditer(r'^namespace (\w+)\n\{\n', t, re.M)]
    if ns == ['RBX'] and last and last[-1][1] == 'RBX' and re.search(r'^\}$', t[last[-1].end():], re.M) and t.endswith('\n}') and len(re.findall(r'^\}', t[last[-1].end():], re.M)) == 1: return t[:-2] + '\n\n' + b + '\n}\n'
    o = ''.join('%snamespace %s\n%s{\n' % ('\t' * i, n, '\t' * i) for i, n in enumerate(ns)); c = ''.join('\n%s}' % ('\t' * i) for i in reversed(range(len(ns))))
    return t + '\n\n' + o + b + c + '\n'
def inc(t): return re.findall(r'^#include .*$', t, re.M)
def addinc(t, x):
    i = [m.end() for m in re.finditer(r'^#include .*$', t, re.M)]; k = i[-1] if i else t.index('\n', t.index('RoConstruct:')); return t[:k] + '\n' + '\n'.join(x) + t[k:]
if __name__ == '__main__':
    A = sys.argv[2:]
    for s, d, n in zip(A[::3], A[1::3], A[2::3]):
        ts, td = text(s), text(d); s1, f, ns = cut(ts, n)
        if not f or None in (ns or []) : print('--', n, 'not found in', s); continue
        b0, b1 = score(s, ts)[0], score(d, td)[0]; d1 = put(td, f, ns); r, e = score(d, d1)
        if r is None:
            miss = [x for x in inc(ts) if x not in inc(td)]
            for x in miss:
                t2 = put(addinc(td, [x]), f, ns); r, e2 = score(d, t2)
                if r is not None: d1 = t2; break
            else:
                if miss: d1 = put(addinc(td, miss), f, ns); r, e = score(d, d1)
        q, e3 = score(s, s1)
        if r is None or q is None: print('--', n, 'compile', e or e3); continue
        old = {}; [old.__setitem__(k, min(v, old.get(k, 9999))) for z in (b0, b1) for k, v in z.items()]
        bad = [(k[:60], old[k], v) for z in (r, q) for k, v in z.items() if v > old.get(k, 0) and not k.startswith('?what@')]
        gone = [k[:70] for k in old if k not in r and k not in q and k.startswith('?')]
        if bad: print('--', n, 'worse', bad[:4]); continue
        for h, t in ((s, s1), (d, d1)):
            b = LAY / 'base' / nm(h)
            if not b.exists(): b.parent.mkdir(parents=True, exist_ok=True); b.write_bytes((fold.L / F(h)).read_bytes())
            (LAY / nm(h)).write_bytes(t.encode('latin-1'))
        print('ok', n, s, '->', d, 'no copy left: %s' % gone[:3] if gone else '')
