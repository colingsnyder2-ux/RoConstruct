"""flagsweep.py [REGEX]: try simpler or better flags for each client unit against the shipped client: add /fp:fast, drop one header variant.
Prints a unit when own functions gain and none get worse, or when a variant drops with no own function worse (tmpl = template copies that got worse)."""
import sys, re, json; sys.path[:0] = [__import__('os').path.dirname(__import__('os').path.abspath(__file__))]
from concurrent.futures import ThreadPoolExecutor; import fold, trysrc, capstone; from addrmap import load, R
o = load(R / 'clients/2008-06/Roblox.exe'); C = fold.comp(); rx = sys.argv[1] if len(sys.argv) > 1 else '.'
A = {k: v for k, v in json.loads((R / 'out/one-build/addr2.json').read_text()).items()}; A.update({k: v[0] for k, v in json.loads((R / 'out/one-build/addr.json').read_text()).items()})
mask = lambda i: i.mnemonic + ' ' + re.sub(r'0x[0-9a-f]{6,}|\[0\]|^0x[0-9a-f]+$|^[0-9]$' if i.mnemonic[0] in 'jc' and i.mnemonic != 'cmp' else r'0x[0-9a-f]{6,}|(?<=\[)0(?=\])', 'A', i.op_str)
def score(h, fl):
    m, e = C(h, (fold.L / h).read_bytes().decode('latin-1').replace('\r\n', '\n'), fl)
    if m is None: return None
    cs = capstone.Cs(3, 4); r = {}
    for f, (_, _, sec) in m.funcs().items():
        if not sec.startswith('.text') or f[0] in '$_' or f not in A: continue
        b, rl = trysrc.body(m, f); b = bytearray(b); a = int(A[f], 16)
        for va, _ in rl: b[va:va + 4] = b'\0\0\x80\0'
        x = [mask(i) for i in cs.disasm(bytes(b), 0)]; y = [mask(i) for i in cs.disasm(bytes(o[0][a - o[1]:a - o[1] + len(b) + 40]), a)][:len(x)]
        r[f] = 0 if x == y else sum(p != q for p, q in zip(x, y)) + abs(len(x) - len(y)) or 1
    return r
def unit(p):
    h = 'client/' + p.relative_to(fold.L / 'client').as_posix(); fl = C.flags(h); v = {}
    for w in re.findall(r'/I\{headers\}/variants/[\w-]+', fl): v['-' + w.split('/')[-1]] = fl.replace(w, '', 1)
    if '/fp:fast' not in fl: v.update({k + ' +fp': f + ' /fp:fast' for k, f in list(v.items())}); v['+fp'] = fl + ' /fp:fast'
    if not v: return
    b = score(h, fl); out = []
    if b is None: return
    for k, f in v.items():
        n = score(h, f)
        if n is None: continue
        own = lambda s: not s.startswith('??$') and 'boost' not in s.split('@@')[0] and '@std@@' not in s.split('@@')[0] + '@@' and '?$' not in s.split('@@')[0]
        worse = [s for s in b if b[s] == 0 and n.get(s, 0)]; good = [s for s in b if b[s] and n.get(s) == 0]; ow = [s for s in worse if own(s)]
        if not ow and ([s for s in good if own(s)] or k[0] == '-'): out.append('%-40s %-34s exact +%d own %d, tmpl worse %d  %s' % (h[7:], k, len(good), sum(map(own, good)), len(worse), ' '.join(s[:50] for s in good if own(s))[:160]))
    if out: print('\n'.join(out), flush=True)
u = [p for p in sorted((fold.L / 'client').rglob('*.cpp')) if re.search(rx, p.as_posix()) and 'raknet' not in p.as_posix() and not p.name.startswith('ABSORB')]
list(ThreadPoolExecutor(5).map(unit, u)); print(len(u), 'units')
