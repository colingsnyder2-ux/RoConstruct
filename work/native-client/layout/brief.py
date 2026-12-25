"""brief.py list [CLASS] | ADDR [full] | FILE.cpp: what a wrong or stand-in function needs, in one short page.

list   sorts out/one-build/addr_wrong.json by what the two bodies DO, not how: calls, strings, floats, field offsets, constants, throws.
       same = equal effects (register / order / stack only), field = only offsets or constants differ, real = a string, float, import,
       constant, virtual call or exception frame is on one side only, inline = only a helper call is (often inlined on the other). Writes out/one-build/triage.tsv.
ADDR   one function: names, our source, neighbours in the shipped client, effect difference, shipped code with names and values.
FILE   (path below layout/client) each function's shipped address, neighbours and the real names behind the file's aliases."""
import bisect, collections, json, re, struct, sys
from pathlib import Path
import capstone, pefile
R = Path(__file__).resolve().parents[3]; L = R / 'rebuild/2008-06/layout'; OB = R / 'out/one-build'; CS = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)


class Exe:
    def __init__(s, p):
        pe = pefile.PE(str(p)); s.b = pe.OPTIONAL_HEADER.ImageBase; s.im = pe.get_memory_mapped_image(); s.end = s.b + len(s.im); t = pe.sections[0]
        s.lo, s.hi = s.b + t.VirtualAddress, s.b + t.VirtualAddress + t.Misc_VirtualSize
        s.imp = {i.address: (i.name or b'%s#%d' % (d.dll, i.ordinal or 0)).decode() for d in getattr(pe, 'DIRECTORY_ENTRY_IMPORT', []) for i in d.imports}
        s.w = [(s.b + x.VirtualAddress, s.b + x.VirtualAddress + x.Misc_VirtualSize) for x in pe.sections if x.Characteristics & 0x80000000]
    def raw(s, a, n): return bytes(s.im[a - s.b:a - s.b + n])
    def dis(s, a, n):
        x = list(CS.disasm(s.raw(a, n), a)); t = [int(h, 16) for i in x for h in re.findall(r'\+ 0x([0-9a-f]+)\]', i.op_str) if a < int(h, 16) < a + n]
        if t: x = [i for i in x if i.address < min(t)]
        while x and x[-1].mnemonic in ('int3', 'nop'): x.pop()
        return x
    def data(s, a, i):
        """readable value at a data address"""
        if a in s.imp: return 'i:' + s.imp[a]
        if i.mnemonic[0] == 'f': return 'f:%.7g' % struct.unpack('<d' if 'qword' in i.op_str else '<f', s.raw(a, 8 if 'qword' in i.op_str else 4))
        b = s.raw(a, 80).split(b'\0')[0]
        if len(b) > 2 and all(9 <= c < 127 for c in b): return 's:' + b.decode()[:60]
        return 'g' if any(lo <= a < hi for lo, hi in s.w) else 'ro'


class World:
    def __init__(s):
        m = sorted((OB / 'run').glob('srcgate-n*.map'), key=lambda p: p.stat().st_mtime)[-1]; s.ours, s.orig = Exe(m.with_suffix('.exe')), Exe(R / 'clients/2008-06/Roblox.exe')
        s.addr = json.loads((OB / 'addr.json').read_text()); s.at = {}; s.nm = collections.defaultdict(list)
        for l in open(m, errors='ignore'):
            k = re.match(r'\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+f', l)
            if k and not k[1].startswith('__catch$'): s.at[k[1]] = int(k[2], 16); s.nm[int(k[2], 16)].append(k[1])
        s.starts = sorted(s.nm); reg = json.loads((R / 'work/2008-06/identity-registry.json').read_text())
        s.rn = {int(a, 16): v.get('name') for a, v in reg.items() if v.get('kind') == 'code'}; s.rs = sorted(s.rn); s.who = collections.defaultdict(list)
        for n, (a, o) in s.addr.items(): s.who[int(a, 16)].append((n, o))
        s.wrong = json.loads((OB / 'addr_wrong.json').read_text())
        for w in s.wrong: s.who[int(w[2], 16)] += [(n, w[1]) for n in w[0]]
        s.toship = {s.at[n]: a for a, v in s.who.items() for n, _ in v if n in s.at}
        s.known = {'c:' + s.name(a) for a in s.toship.values()}
    def size(s, a, st): k = bisect.bisect(st, a); return min((st[k] if k < len(st) else a + 0x4000) - a, 0x4000)
    def body(s, a, ship): return (s.orig if ship else s.ours).dis(a, s.size(a, s.rs if ship else s.starts))
    def name(s, a): return s.who[a][0][0] if a in s.who else s.rn.get(a) or '%08x' % a
    def note(s, i, ship):
        e = s.orig if ship else s.ours; r = []
        for h in re.findall(r'0x([0-9a-f]{6,8})\b', i.op_str):
            h = int(h, 16)
            if e.lo <= h < e.hi:
                if i.mnemonic == 'call' or i.mnemonic == 'jmp' and not (i.address - 0x4000 < h < i.address + 0x4000): r.append('c:' + (s.name(h) if ship else s.name(s.toship[h]) if h in s.toship else s.nm.get(h, ['?'])[0]))
            elif e.b < h < e.end: r.append(e.data(h, i))
        return r
    def effects(s, x, ship):
        c = collections.Counter()
        for i in x:
            for v in s.note(i, ship):
                if v not in ('g', 'ro'): c[v] += 1
            if 'fs:[0]' in i.op_str: c['EH'] = 1
            if i.mnemonic == 'ret': c['ret ' + i.op_str] = 1
            if i.mnemonic in ('call', 'jmp') and '[' in i.op_str and '0x' in i.op_str:
                m = re.search(r'e[a-d]x \+ (0x[0-9a-f]+)', i.op_str)
                if m: c['virtual ' + m[1]] = 1
            for reg, d in re.findall(r'\[(e[a-ds][xi]|edi)(?: \+ e[a-z]{2}(?:\*\d)?)? \+ (0x[0-9a-f]{1,4}|\d)\]', i.op_str): c['+' + d] = 1
            m = re.search(r', (0x[0-9a-f]{1,5}|\d)$', i.op_str)
            if m and i.mnemonic in ('mov', 'cmp', 'and', 'or', 'test') : c['#' + m[1]] = 1
        return c
    def compare(s, w):
        n = next(n for n in w[0] if n in s.at); p, q = s.effects(s.body(int(w[2], 16), 1), 1), s.effects(s.body(s.at[n], 0), 0)
        miss, extra = [k for k in p if k not in q], [k for k in q if k not in p]; ship = s.known
        for k in [k for k in miss if k[:2] == 'c:' and k not in ship]:      # the same call, whose callee is not paired yet
            e = next((e for e in extra if e[:2] == 'c:' and e not in ship), None)
            if e: miss.remove(k); extra.remove(e)
        d = miss + extra; hard = [k for k in d if k[:2] in ('s:', 'f:', 'i:', 'EH', 're', 'vi') or k[0] == '#']
        cl = 'same' if not d else 'real' if hard else 'inline' if any(k[:2] == 'c:' for k in d) else 'field'
        return cl, miss, extra


def short(k): return re.sub(r'^c:\?*([^@]+)@([^@]*)@.*', r'c:\2::\1', k)[:58]


def source(n, obj):
    f = next((p for p in (L / 'client').rglob('*.cpp') if p.relative_to(L).as_posix().replace('/', '_') + '.obj' == obj.split(':')[-1]), None)
    if not f: return obj, ''
    t = f.read_text(encoding='latin-1').replace('\r\n', '\n'); b = n.lstrip('?@').split('@')[0].split('$')[-1]
    if n.startswith('??'): b = {'0': '::' + n[3:].split('@')[0] + '(', '1': '::~' + n[3:].split('@')[0]}.get(n[2], 'operator')
    ms = [m.start() for m in re.finditer(r'(?m)^[^\n;/#]*' + re.escape(b) + r'[^\n;]*(?:\n[^\n;{}]*)*\n?\s*\{', t)]
    out = []
    for i in ms[:2]:
        d = 0; j = t.index('{', i)
        for j in range(j, min(len(t), i + 6000)):
            d += (t[j] == '{') - (t[j] == '}')
            if not d: break
        out.append(t[i:j + 1])
    return f.relative_to(L / 'client').as_posix(), '\n'.join(out)


def near(W, a):
    c = collections.Counter(o for k in sorted(W.who, key=lambda k: abs(k - a))[1:24] for _, o in W.who[k][:1]); return ', '.join('%s x%d' % (o.replace('client_', '').replace('.obj', ''), n) for o, n in c.most_common(3))


def main(q, cls=None):
    W = World()
    if q == 'list':
        rows = []
        for w in W.wrong:
            if w[1].startswith('client_') and any(n in W.at for n in w[0]): cl, m, x = W.compare(w); rows.append((cl, len(m) + len(x), w[2], w[0][0], w[1], ' '.join(map(short, m[:6])), ' '.join(map(short, x[:6]))))
        rows.sort(key=lambda r: ({'real': 0, 'field': 1, 'inline': 2, 'same': 3}[r[0]], r[1])); (OB / 'triage.tsv').write_text('\n'.join('\t'.join(map(str, r)) for r in rows))
        print(dict(collections.Counter(r[0] for r in rows)))
        for r in rows:
            if cls == r[0]: print(r[2], r[3][:60], '|', r[4][7:-8], '| shipped only:', r[5][:150], '| ours only:', r[6][:150])
    elif q.endswith('.cpp'):
        o = 'client_' + q.replace('/', '_') + '.obj'; t = (L / 'client/app/util/LinkerAliases.cpp').read_text(encoding='latin-1'); src = (L / 'client' / q).read_text(encoding='latin-1')
        for a in sorted(W.who):
            for n, ob in W.who[a]:
                if ob == o: print('%08x' % a, n[:100], '| near:', near(W, a))
        import fold
        c = fold.Coff(fold.OBJ / o); ext = {n for n, v, sec, sc in c.syms.values() if sc == 2}
        for l, r in re.findall(r'/alternatename:([^=\s"]+)=([^"\s]+)', t):
            if l in ext or r in ext: print('alias', l[:110], '=', r[:120])
    else:
        a = int(q, 16); w = next((w for w in W.wrong if int(w[2], 16) == a), None); print('%08x' % a, *[n for n, _ in W.who[a]][:4], '\nregistry', W.rn.get(a), '\nnear', near(W, a))
        if w:
            cl, m, x = W.compare(w); print('class', cl, '\nshipped only:', *map(short, m), '\nours only:', *map(short, x))
        if W.who[a]: f, s = source(*W.who[a][0]); print('file', f); print(s[:3500])
        if W.who[a] and not s: print('no body found by name; see', f, 'and grep the native headers')
        T = lambda x, ship: [re.sub(r'0x[0-9a-f]{6,8}', '@', '%s %s' % (i.mnemonic, i.op_str.replace('dword ptr ', ''))) + ''.join(' ; ' + short(k) for k in W.note(i, ship) if k not in ('g', 'ro')) for i in x]
        if w and cls != 'full':
            n = next(n for n in w[0] if n in W.at); print('--- diff (- shipped, + ours; ADDR full prints the shipped body)')
            import difflib
            print('\n'.join(l for l in list(difflib.unified_diff(T(W.body(a, 1), 1), T(W.body(W.at[n], 0), 0), n=2, lineterm=''))[2:140]))
        else: print('--- shipped', *T(W.body(a, 1), 1), sep='\n')


if __name__ == '__main__': sys.path.insert(0, str(Path(__file__).parent)); main(*sys.argv[1:3])
