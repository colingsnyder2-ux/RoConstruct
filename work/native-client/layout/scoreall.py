"""scoreall.py HOME EDIT.py [SHOW-REGEX]: one compile, then every function of the edited file against the shipped client.
Prints functions that are not exact (diff lines, address) and those that changed from the last gate; with SHOW-REGEX also the diff."""
import sys, re, json, difflib; sys.path[:0] = [__import__('os').path.dirname(__import__('os').path.abspath(__file__))]
import fold, trysrc, capstone; from addrmap import load, R
h = (sys.argv[1] if sys.argv[1].startswith('libraries/') else 'client/' + sys.argv[1]) + '.cpp'; show = sys.argv[3] if len(sys.argv) > 3 else None; o = load(R / 'clients/2008-06/Roblox.exe'); C = fold.comp(); A = {k: [v] for k, v in json.loads((R / 'out/one-build/addr2.json').read_text()).items()}; A.update(json.loads((R / 'out/one-build/addr.json').read_text()))
g = {'t': (fold.L / h).read_bytes().decode('latin-1').replace('\r\n', '\n'), 're': re}
def rep(x, y): assert g['t'].count(x) == 1, (g['t'].count(x), x[:60]); g['t'] = g['t'].replace(x, y)
def add(x): g['t'] = g['t'].rstrip('\n') + '\n\n' + x + '\n'
g.update(rep=rep, add=add, C=C, h=h); exec(re.sub(r'<<<(.*?)>>>', lambda m: m[1].split('|||')[0], open(sys.argv[2]).read(), flags=re.S), g); open(sys.argv[2] + '.txt', 'w', encoding='latin-1').write(g['t'])
m, e = C(h, g['t'], g.get('flags') or C.flags(h))      # the edit may set flags = '...'
if m is None: sys.exit('\n'.join(re.sub(r'^.*?\((\d+)\) : ', r'\1: ', x)[:220] for x in e.splitlines() if 'error' in x))
cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); q = fold.OBJ / fold.on(h); old = {fold.Coff.norm(k): v[0] for k, v in fold.Coff(q).funcs().items()} if q.exists() else {}
mask = lambda i: (i.mnemonic, re.sub(r'0x[0-9a-f]{6,}|\[0\]|^0x[0-9a-f]+$|^[0-9]$', 'A', i.op_str) if i.mnemonic[0] in 'jc' and i.mnemonic != 'cmp' else re.sub(r'0x[0-9a-f]{6,}|(?<=\[)0(?=\])', 'A', i.op_str))
n = x0 = 0
for f, (hh, sel, sec) in sorted(m.funcs().items()):
    if not sec.startswith('.text') or f[0] in '$_': continue
    n += 1; a = int(A[f][0], 16) if f in A else None; new = old.get(fold.Coff.norm(f)) != hh
    if a is None:
        if new: print('no address', f[:150])
        continue
    b, rl = trysrc.body(m, f); b = bytearray(b); end = min([va for va, _ in rl if False] or [len(b)])
    for va, _ in rl: b[va:va + 4] = b'\0\0\x80\0'
    x = [' '.join(mask(i)) for i in cs.disasm(bytes(b), 0)]; y = [' '.join(mask(i)) for i in cs.disasm(bytes(o[0][a - o[1]:a - o[1] + len(b) + 200]), a)]
    if 'jmp dword ptr [' in ' '.join(x) and '*4 + A]' in ' '.join(x): k = max(i for i, l in enumerate(x) if l.startswith(('ret', 'jmp'))) + 1; x = x[:k]; note = ' (jump table not compared)'
    else: note = ''
    y = y[:len(x)]; d = [l for l in difflib.unified_diff(y, x, lineterm='', n=0) if l[:2] != '@@'][2:]; x0 += not d
    if d or new: print('%4d %08x %s%s%s' % (len(d), a, 'changed ' if new else '', f[:120], note))
    if show and d and re.search(show, f): print('\n'.join('       ' + l for l in d[:40]))
print(x0, 'exact of', n)
