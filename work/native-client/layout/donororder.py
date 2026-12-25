"""donororder.py HOME FRAGMENT[,FRAGMENT] DONOR OUT.json [FLAGS]: join files of one class in the definition order of the 2007 donor source.
MSVC inlines a plain function only into later ones, so a wrong order shows up as inlined or not inlined calls. HOME's preamble and
bodies win over a fragment's; both must hold one `namespace RBX { }` block. Writes an op for layout_auto.py when all bytes agree."""
import json, re, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold, finish, trysrc


def items(t):
    """(preamble, [(key, text)]) of the first namespace block, split at one-tab definitions"""
    i = t.index('namespace RBX\n{\n') + len('namespace RBX\n{\n'); e = t.rindex('\n}'); out = []; cur = []; d = 0; lead = []
    for l in t[i:e + 1].split('\n'):
        cur.append(l); c = re.sub(r'//.*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', '', l); d += c.count('{') - c.count('}')
        if d == 0 and re.search(r'[;}]\s*$', c):
            x = '\n'.join(cur).strip('\n'); cur = []; head = re.split(r'\n\t?\{|;', re.sub(r'(?m)^\s*//.*\n', '', x + '\n'))[0]
            m = re.search(r'(?:(\w+)::)+(~?\w+)\s*\((.*?)\)\s*(const)?', head, re.S); g = re.search(r'\b(\w+)(?:\(|\s*=|\[|$)', head)
            out.append((('f', m[2], len([a for a in m[3].split(',') if a.strip()])) if m and '\n\t{' in x or m and '{' in x else ('d', g[1] if g else head), x))
    return t[:i], out, t[e + 1:]


def main(home, frags, donor, outf, extra=''):
    h, fs = 'client/%s.cpp' % home, ['client/%s.cpp' % f for f in frags.split(',')]; rd = lambda p: Path(p).read_text(encoding='latin-1').replace('\r\n', '\n')
    pre, its, post = items(rd(fold.L / h)); have = {k for k, _ in its}; inc = []
    for f in fs:
        p, x, q = items(rd(fold.L / f)); inc += [l for l in p.split('\n') if l.startswith('#include') and l not in pre]
        x = [(k, v) for k, v in x if k not in have]; its += x; have |= {k for k, _ in x}
        if q.strip(' }\n'): print('dropped tail of', f, q[:200])
    ds = re.findall(r'(?m)^[ \t]*(?:[\w:<>,&* ]+\s)?[&*]*(?:\w+::)+(~?\w+)\s*\(([^;{]*?)\)\s*(?:const)?\s*(?::[^;{]*)?\{', rd(donor)); pos = {}
    for n, (a, b) in enumerate(ds): pos.setdefault(('f', a, len([z for z in b.split(',') if z.strip()])), n)
    last = -1; keyed = []
    for k, v in its:
        if k[0] == 'd' or re.match(r'(?s)(\s*//[^\n]*\n)*\s*(inline|static)', v): keyed.append((-1, v)); continue
        if k not in pos: print('not in donor', k)
        last = pos.get(k, last); keyed.append((last, v))
    t = pre.replace('\n\nnamespace', ''.join('\n' + i for i in inc) + '\n\nnamespace', 1) + '\n\n'.join(v for _, v in sorted(keyed, key=lambda z: z[0])) + '\n' + post
    C = fold.comp(); fl = (C.flags(h) + ' ' + extra).strip(); m, e = C(h, t, fl); Path(outf).with_suffix('.cpp').write_text(t, encoding='latin-1')
    if m is None: return print('compile', '\n'.join(re.sub(r'^.*?\((\d+)\) : ', r'\1: ', l)[:220] for l in e.splitlines() if 'error' in l)[:1800])
    bad, _ = fold.differs(m, [fold.ofuncs(x)[0] for x in [h, *fs]]); print('differ %d' % len(bad), *bad, sep='\n  ')
    if not bad:
        json.dump([{'op': 'fold', 'into': h, 'from': fs, 'why': {f: 'one class, donor order' for f in fs}, 'text': str(Path(outf).with_suffix('.cpp').resolve()), 'flags': fl, **({'before': fold.AT} if fold.AT else {})}], open(outf, 'w'), indent=1); print('OK', outf)


if __name__ == '__main__': main(*sys.argv[1:])
