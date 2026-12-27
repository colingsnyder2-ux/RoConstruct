"""unmatched.py TAG [all]: our client functions that addrmap.py could not pair although the shipped address is known.
The gate says nothing about them, so each line is a function whose code differs from the shipped one (or a wrong registry name).
Address from the identity registry (names it knows once) or from the call sites of paired functions. Sorted by difference."""
import bisect, collections, difflib, json, re, sys; from pathlib import Path
sys.path[:0] = [str(Path(__file__).parent)]; import capstone; from addrmap import load, R
tag, al = sys.argv[1], len(sys.argv) > 2; O, S = load(R / f'out/one-build/run/srcgate-{tag}.exe'), load(R / 'clients/2008-06/Roblox.exe'); A = json.loads((R / 'out/one-build/addr.json').read_text())
cs = capstone.Cs(3, 4); nm, ob = collections.defaultdict(list), {}
for l in open(R / f'out/one-build/run/srcgate-{tag}.map', errors='ignore'):
    m = re.match(r'\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+f\s*i?\s*(\S*)', l)
    if m and not m[1].startswith('__catch$'): nm[int(m[2], 16)].append(m[1]); ob[int(m[2], 16)] = m[3]
st = sorted(nm); end = lambda a: next((x for x in st[bisect.bisect(st, a):bisect.bisect(st, a) + 1]), a + 64)
pair = {a: int(A[n][0], 16) for a, ns in nm.items() for n in ns if n in A}; used = set(pair.values())
def dis(im, a, n): return list(cs.disasm(bytes(im[0][a - im[1]:a - im[1] + n]), a))
def norm(L):
    r = [i.mnemonic + ' ' + re.sub(r'0x[0-9a-f]{6,8}', 'A', '' if i.mnemonic[0] == 'j' else i.op_str) for i in L if i.mnemonic != 'nop' and not (i.mnemonic == 'int3')]
    return [x for x in r if not re.fullmatch(r'(lea|mov) (\w+), (\[\2( \+ 0)?\]|\2)', x)]
kn = collections.defaultdict(collections.Counter)      # our address -> shipped address, with votes
for a, v in json.loads((R / 'work/2008-06/identity-registry.json').read_text()).items():
    if v.get('kind') == 'code' and v.get('name') and not v.get('placeholder'): kn[v['name']][int(a, 16)] += 1
reg = {n: next(iter(c)) for n, c in kn.items() if len(c) == 1}; cand = collections.defaultdict(collections.Counter)
for a, b in pair.items():      # paired bodies agree one to one, so the operands at the same place name the same thing
    n = min(end(a) - a, 0x3000); x, y = dis(O, a, n), dis(S, b, n)
    for i, j in zip(x, y):
        if i.mnemonic != j.mnemonic: break
        for p, q in zip(re.findall(r'0x[0-9a-f]{6,8}', i.op_str), re.findall(r'0x[0-9a-f]{6,8}', j.op_str)):
            p, q = int(p, 16), int(q, 16)
            if p in nm and p not in pair and S[2] <= q < S[3]: cand[p][q] += 1
out, all_ = [], {}
for a, ns in nm.items():
    if a in pair or not re.match('client_', ob[a]) or (not al and any(re.match(r'\?\?[_$]|\?\?1|_', n) or '?$' in n for n in ns)): continue
    c = cand[a].most_common(1); b, how = (c[0][0], 'call') if c else (next((reg[n] for n in ns if n in reg), None), 'name')
    if not b: continue
    all_.update((n, '%08x' % b) for n in ns)
    n = end(a) - a; x, y = norm(dis(O, a, n)), dis(S, b, max(n + 512, n * 2)); 
    k = next((i + 1 for i, z in enumerate(y) if z.mnemonic == 'int3' or z.mnemonic == 'nop' and y[i - 1].mnemonic in ('ret', 'jmp') ), len(y)); y = norm(y[:k])
    d = sum((q - p) + (s - r) for t, p, q, r, s in difflib.SequenceMatcher(None, x, y, autojunk=False).get_opcodes() if t != 'equal') if len(x) < 6000 else -1
    out.append((d, len(x), len(y), b, how, ns[0], ob[a]))
for r in sorted(out): print('%5d %5d %5d %08x %s %s %s' % (*r[:5], r[5], r[6].replace('client_', '').replace('.cpp.obj', '')))
print(len(out), 'functions with a known address and different code')
if al: (R / 'out/one-build/addr2.json').write_text(json.dumps(all_, indent=0))      # scoreall.py and hdrcheck.py read these too
