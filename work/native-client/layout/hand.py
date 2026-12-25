"""hand.py DIR OUT.json: try hand-written replacements of fragments inside their home file (real headers).

DIR/NAME.txt: `//@ FRAGMENT HOME` (paths below client/, no .cpp), then optional `//+ #include ...` lines for the home's
include block, then the text added to the end of the home. A replacement counts when every function the fragment owns has
the fragment's exact code bytes and nothing else in the home changes. <<<a|||b>>> tries both spellings. Other call targets are printed for review.
OUT.json: ops for layout_auto.py."""
import itertools, json, re, sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import finish, fold, trysrc
N = fold.Coff.norm


def dis(b):
    import capstone
    return ['%s %s' % (i.mnemonic, i.op_str) for i in capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32).disasm(b, 0)]


def place(th, body):
    m = re.match(r'(?s)//< ([^\n]*)\n(.*)', body)      # '//< TEXT': goes before the home's line that starts with TEXT, not at the end
    if m: k = th.index('\n' + m[1]) + 1; return th[:k] + m[2] + '\n' + th[k:]
    """home text with BODY's `//+` includes in its include block and the rest at its end"""
    ls = body.split('\n'); inc = [l[3:].strip() for l in ls if l.startswith('//+')]; rest = '\n'.join(l for l in ls if not l.startswith('//+')).strip('\n')
    q = th.split('\n'); have = {l.strip() for l in q}; z = fold.leading(th).count('\n')
    return '\n'.join(q[:z] + [i for i in inc if i not in have] + q[z:]).rstrip('\n') + '\n\n' + rest + '\n'


def one(p):
    s = Path(p).read_text(encoding='latin-1').replace('\r\n', '\n'); best = None
    for c in itertools.islice(itertools.product(*[x.split('|||') for x in re.findall(r'<<<(.*?)>>>', s, re.S)]), 60):
        i = iter(c); r = attempt(p, re.sub(r'<<<.*?>>>', lambda m: next(i), s, flags=re.S))
        if r[1]: return r
        n = r[2].count('\n      ') + 1000 * r[2].startswith('compile')
        if best is None or n < best[0]: best = n, r, c
    return p, None, best[1][2] + ('\n    best variant %r' % (best[2],) if best[2] else '')


def attempt(p, s):
    head, body = s.split('\n', 1); f, h = ['client/%s.cpp' % x for x in head[3:].split()]; C = fold.comp(); fl = C.flags(h); x = re.match(r'//! (.*)\n', body)
    if x: fl += ' ' + x[1]; body = body[x.end():]      # '//! FLAGS': the home gets these extra flags
    if not (fold.L / f).exists(): return p, None, 'gone'
    t = place((fold.L / h).read_bytes().decode('latin-1').replace('\r\n', '\n'), body); m, e = C(h, t, fl)
    if m is None: return p, None, 'compile\n    ' + '\n    '.join(re.sub(r'^.*?\((\d+)\) : ', r'\1: ', x)[:230] for x in e.splitlines() if 'error' in x)[:1500]
    O = fold.Coff(fold.OBJ / fold.on(f)); msg = []; bad = 0
    fold.copies('')
    for x in O.strong():
        if N(x) not in fold.LIVE: continue      # the link drops it: nobody calls it
        ys = finish.find(m, x) or [y for y in m.defs if y == x]
        if not ys: msg.append('not emitted ' + x); bad += 1; continue
        a, b = trysrc.body(O, x), trysrc.body(m, ys[0])
        if a[0] != b[0]:
            import difflib
            d = [l for l in difflib.unified_diff(dis(a[0]), dis(b[0]), 'want', 'got', lineterm='', n=0) if l[:2] != '@@']; bad += 1; msg.append('DIFF %s %d/%d\n      ' % (x[:70], len(b[0]), len(a[0])) + '\n      '.join(d[:24]))
        else: msg += ['target %s -> %s' % (u[1][:90], v[1][:90]) for u, v in zip(a[1], b[1]) if finish.soft(u[1]) != finish.soft(v[1])]
    g = {N(n): v for n, v in m.funcs().items()}; hs = fold.ofuncs(h)[0]
    ch = [n for n, v in hs.items() if (N(n) in g and g[N(n)][0] != v[0] and not (v[1] > 1 and fold.known(N(n), g[N(n)][0]))) or (N(n) not in g and v[1] <= 1)]
    if ch: bad += 1; msg.append('home changes %s' % ch[:3])
    return p, None if bad else (h, f, t, fl, body), '\n    '.join(msg)


if __name__ == '__main__':
    fs = sorted(str(x) for x in Path(sys.argv[1]).glob('*.txt') if len(sys.argv) < 4 or x.stem in sys.argv[3:]); ops = {}
    with ProcessPoolExecutor(2) as ex:
        for p, r, msg in ex.map(one, fs):
            print('%-4s %s %s' % ('OK' if r else 'no', Path(p).stem, msg), flush=True)
            if not r: continue
            h, f, t, fl, body = r; o = ops.get(h)
            if o:      # second fragment of the same home: stack its text on the first one's
                t = place(Path(o['text']).read_text(encoding='latin-1'), body); m, e = fold.comp()(h, t, fl)
                if m is None: print('  does not stack', f, e[:300]); continue
                o['parts'].append({'from': f, 'rest': None})
            else: o = ops[h] = {'op': 'split', 'into': h, 'flags': fl, 'text': str(Path(sys.argv[2]).with_name('hand_' + fold.on(h))), 'parts': [{'from': f, 'rest': None}]}
            Path(o['text']).write_bytes(t.encode('latin-1'))
    Path(sys.argv[2]).write_text(json.dumps(list(ops.values()), indent=1))
