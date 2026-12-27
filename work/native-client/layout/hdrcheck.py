"""hdrcheck.py [REGEX]: after a shared header edit, compile every client unit and list the functions whose code differs from the last gate's
object, with the difference to the shipped code before and after (- = address unknown)."""
import sys, re, json, difflib; from pathlib import Path; from concurrent.futures import ThreadPoolExecutor
sys.path[:0] = [str(Path(__file__).parent)]; import fold, trysrc, capstone; from addrmap import load, R
o = load(R / 'clients/2008-06/Roblox.exe'); A = {k: [v] for k, v in json.loads((R / 'out/one-build/addr2.json').read_text()).items()}; A.update(json.loads((R / 'out/one-build/addr.json').read_text())); C = fold.comp(); cs = capstone.Cs(3, 4); rx = re.compile(sys.argv[1] if len(sys.argv) > 1 else '')
mask = lambda i: (i.mnemonic, re.sub(r'0x[0-9a-f]{6,}|\[0\]|^0x[0-9a-f]+$|^[0-9]$', 'A', i.op_str) if i.mnemonic[0] in 'jc' and i.mnemonic != 'cmp' else re.sub(r'0x[0-9a-f]{6,}|(?<=\[)0(?=\])', 'A', i.op_str))
def dif(m, f, a):
    b, rl = trysrc.body(m, f); b = bytearray(b)
    for v, _ in rl: b[v:v + 4] = b'\0\0\x80\0'
    x = [mask(i) for i in cs.disasm(bytes(b), 0)]; y = [mask(i) for i in cs.disasm(bytes(o[0][a - o[1]:a - o[1] + len(b) + 200]), a)][:len(x)]
    return sum(q - p + s - r for t, p, q, r, s in difflib.SequenceMatcher(None, x, y, autojunk=False).get_opcodes() if t != 'equal')
hs = [h for h in ('client/' + str(p.relative_to(fold.L / 'client')).replace('\\', '/') for p in sorted((fold.L / 'client').rglob('*.cpp'))) if rx.search(h) and 'ABSORB_' not in h]
def one(h):
    try: return C(h, (fold.L / h).read_bytes().decode('latin-1').replace('\r\n', '\n'), C.flags(h))
    except Exception as e: return None, str(e)
n = 0
for h, (m, e) in zip(hs, ThreadPoolExecutor(6).map(one, hs)):
    q = fold.OBJ / fold.on(h)
    if m is None or not q.exists(): print('ERR ' + h if m is None else 'no obj ' + h, [x[-160:] for x in (e or '').splitlines() if 'error' in x][:2]); continue
    old = fold.Coff(q); k = fold.Coff.norm; of = {k(f): (v[0], f) for f, v in old.funcs().items()}
    for f, v in m.funcs().items():
        if f[0] in '$_' or of.get(k(f), (0,))[0] == v[0]: continue
        n += 1; a = int(A[f][0], 16) if f in A else None; g = of.get(k(f))
        print('%5s %5s %s %s' % ('new' if not g else dif(old, g[1], a) if a else '-', dif(m, f, a) if a else '-', f[:110], h[7:-4]), flush=True)
print(n, 'functions changed in', len(hs), 'units')
