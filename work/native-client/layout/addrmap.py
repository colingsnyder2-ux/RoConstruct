"""addrmap.py TAG OUT.json: shipped-exe address of every function in the clean gate build TAG.

Seeds are the names the identity registry knows once. A pair whose instructions agree one to one then pairs the
addresses at the same operand positions (call targets, function pointers, vtable slots), until nothing new appears.
A pair is kept only when both bodies have the same instructions; an address two functions claim is dropped.
OUT.json: {mangled name: [shipped address, object]}."""
import bisect, collections, json, re, sys
from pathlib import Path
import capstone, pefile
R = Path(__file__).resolve().parents[3]
HEX = re.compile(r'0x[0-9a-f]{6,8}\b')


def load(p):
    pe = pefile.PE(str(p), fast_load=True); s = pe.sections[0]; b = pe.OPTIONAL_HEADER.ImageBase
    return pe.get_memory_mapped_image(), b, b + s.VirtualAddress, b + s.VirtualAddress + s.Misc_VirtualSize, b + pe.OPTIONAL_HEADER.SizeOfImage


def main(tag, out):
    ours, orig = load(R / ('out/one-build/run/srcgate-%s.exe' % tag)), load(R / 'clients/2008-06/Roblox.exe')
    names, obj = collections.defaultdict(list), {}
    for l in open(R / ('out/one-build/run/srcgate-%s.map' % tag), errors='ignore'):
        m = re.match(r'\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+f\s*i?\s*(\S*)', l)
        if m and not m[1].startswith('__catch$'): names[int(m[2], 16)].append(m[1]); obj[int(m[2], 16)] = m[3]
    starts = sorted(names); reg = collections.defaultdict(list)
    for a, v in json.load(open(R / 'work/2008-06/identity-registry.json')).items():
        if v.get('kind') == 'code' and v.get('name') and not v.get('placeholder'): reg[v['name']].append(int(a, 16))
    cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    def dis(im, a, n): return [(i.mnemonic, i.op_str) for i in cs.disasm(bytes(im[0][a - im[1]:a - im[1] + n]), a)]
    def dword(im, a): return int.from_bytes(im[0][a - im[1]:a - im[1] + 4], 'little')
    pair, back, seed = {}, {}, set(); todo = []; data = set(); bad = set(); differ = 0; wrong = {}; src = {}
    for a in starts:
        c = {reg[n][0] for n in names[a] if len(reg.get(n, ())) == 1}
        if len(c) == 1: todo.append((a, c.pop())); seed.add(a)
    while todo:
        a, b = todo.pop()
        if pair.get(a) == b: continue
        k = bisect.bisect(starts, a); n = min((starts[k] if k < len(starts) else ours[3]) - a, 0x4000)
        x = dis(ours, a, n); t = [int(h, 16) - a for i in x for h in re.findall(r'\+ 0x([0-9a-f]+)\]', i[1]) if a < int(h, 16) < a + n]
        if t: n = min(t); x = dis(ours, a, n)      # switch tables behind the code are data
        y = dis(orig, b, n)
        while x and x[-1][0] in ('int3', 'nop'): x.pop()
        y = y[:len(x)]; refs = []
        ok = len(x) == len(y) and all(p[0] == q[0] and HEX.sub('@', p[1]) == HEX.sub('@', q[1]) for p, q in zip(x, y))
        if not ok:
            differ += 1; j = next((i for i, (p, q) in enumerate(zip(x, y)) if p[0] != q[0] or HEX.sub('@', p[1]) != HEX.sub('@', q[1])), min(len(x), len(y))); wrong[a, b] = len(x), j, ' '.join(x[j]) if j < len(x) else '-', ' '.join(y[j]) if j < len(y) else '-'; continue
        if a in pair or b in back:
            bad.add(a); bad.add(back.get(b, a)); continue
        pair[a] = b; back[b] = a
        for p, q in zip(x, y):
            refs += zip([int(h, 16) for h in HEX.findall(p[1])], [int(h, 16) for h in HEX.findall(q[1])])
        while refs:
            p, q = refs.pop()
            if p in names and orig[2] <= q < orig[3]: todo.append((p, q)); src.setdefault((p, q), a)
            elif ours[3] <= p < ours[4] - 4 and orig[3] <= q < orig[4] - 4 and (p, q) not in data:
                data.add((p, q)); i = 0      # a table of function pointers: pair the slots while both sides point at code
                while i < 400 and dword(ours, p + i) in names and orig[2] <= dword(orig, q + i) < orig[3]:
                    todo.append((dword(ours, p + i), dword(orig, q + i))); src.setdefault(todo[-1], a); i += 4
    res = {n: ['%08x' % b, obj[a]] for a, b in pair.items() if a not in bad for n in names[a]}
    agree = sum(a in pair for a in seed); print('functions %d seeds %d (agree %d) paired %d conflicts %d body mismatches %d' % (len(starts), len(seed), agree, len(pair) - len(bad & set(pair)), len(bad), differ))
    Path(out).write_text(json.dumps(res))
    # an exact caller reaches our function a where the shipped caller reaches b, and the bodies differ: wrong stand-ins hide here
    done = set(back); Path(out).with_name('addr_wrong.json').write_text(json.dumps([[names[a][:3], obj[a], '%08x' % b, a in seed, *v] for (a, b), v in sorted(wrong.items(), key=lambda i: i[0][1]) if a not in pair and b not in done], indent=0))
    # our function a matches shipped address pair[a], yet an exact caller uses it where the shipped caller uses b: a linker alias points at the wrong function
    Path(out).with_name('addr_target.json').write_text(json.dumps([[names[a][:3], '%08x' % pair[a], '%08x' % b, b in done, names[src[a, b]][:2], obj[src[a, b]]] for (a, b) in sorted(wrong) if a in pair and (a, b) in src], indent=0))


if __name__ == '__main__': main(*sys.argv[1:3])
