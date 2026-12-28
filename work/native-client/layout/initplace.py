"""initplace.py [EXE]: which file each start-up initialiser belongs to. The C runtime's initialiser table keeps link order, so one file's
initialisers are contiguous in the client. Ours are paired with shipped ones by content (code, strings, code of the functions they point at);
an entry inside another file's run is a static defined in the wrong file. Prints runs; '!!' marks islands, '??' shipped entries without a partner."""
import collections, re, struct, sys; from pathlib import Path
import capstone, pefile
sys.path[:0] = [str(Path(__file__).parent)]; import fold
CS = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
class Img:
    def __init__(s, p):
        pe = pefile.PE(str(p), fast_load=True); s.b = pe.OPTIONAL_HEADER.ImageBase; s.m = pe.get_memory_mapped_image(); s.t = [(s.b + x.VirtualAddress, s.b + x.VirtualAddress + x.Misc_VirtualSize) for x in pe.sections]
    def u32(s, a): return struct.unpack_from('<I', s.m, a - s.b)[0]
    def text(s, a): return s.t[0][0] <= a < s.t[0][1]
    def str(s, a):
        if not s.t[1][0] <= a < s.t[2][1] or s.m[a - s.b - 1]: return None
        q = s.m[a - s.b:a - s.b + 200].split(b'\0')[0]; return q.decode() if len(q) > 2 and all(31 < c < 127 for c in q) else None
    def body(s, a, depth=1):
        """code with addresses masked, plus the strings it and (depth 1) the code it points at use"""
        o, st, end = [], [], a
        for i in CS.disasm(bytes(s.m[a - s.b:a - s.b + (700 if depth else 300)]), a):
            def sub(m):
                v = int(m[0], 16)
                if v < s.b or v >= s.b + len(s.m): return m[0]
                if s.text(v):
                    if depth: st.append('%s' % (s.body(v, 0),) if i.mnemonic == 'mov' else str(s.body(v, 0)[1]))
                    return 'F'
                if s.str(v): st.append(s.str(v))
                return 'A'
            jump = i.mnemonic[0] == 'j'; o.append(i.mnemonic + ' ' + ('J' if jump else re.sub(r'0x[0-9a-f]+', sub, i.op_str)))
            if jump and i.op_str.startswith('0x') and a < int(i.op_str, 16) < a + 700: end = max(end, int(i.op_str, 16))
            if i.mnemonic == 'int3' or i.mnemonic in ('ret', 'jmp') and i.address >= end: break
        return '\n'.join(o), tuple(st)
def table(img, known):
    lo, hi = img.t[1]; a = next(x for x in range(lo, hi - 4, 4) if img.u32(x) == known); ok = lambda v: v == 0 or img.text(v)
    while ok(img.u32(a - 4)): a -= 4
    r = []
    while ok(img.u32(a)): r.append(img.u32(a)); a += 4
    return [x for x in r if x]
if __name__ == '__main__':
    A = sys.argv[1:]
    e = Path(A[0]) if A else max((fold.ROOT / 'out/one-build/run').glob('srcgate-n*.exe'), key=lambda q: q.stat().st_mtime); mp = e.with_suffix('.map')
    sym = {}
    for l in mp.read_text(errors='ignore').splitlines():
        m = re.match(r'\s*\w{4}:\w{8}\s+(\S+)\s+(\w{8}).*?(\S+)\s*$', l)
        if m: sym.setdefault(int(m[2], 16), (m[1], m[3].replace('client_', '').replace('.cpp.obj', '')))
    S, O = Img(fold.ROOT / 'clients/2008-06/Roblox.exe'), Img(e)
    k = next(a for a, (n, u) in sym.items() if n.startswith('??__Eprop_RotVelocity'))
    lo = min(a for a, (n, u) in sym.items() if n.startswith('??__E'))      # the walk also meets import thunks
    ts, to = [x for x in table(S, 0x7f4450) if x >= 0x7e0000], [x for x in table(O, k) if x >= lo]; print(len(ts), 'shipped,', len(to), 'ours', e.name)
    by = collections.defaultdict(list)
    for a in to: by[O.body(a)].append(a)
    only = lambda b: tuple(x for x in b[1] if x[0] != '(' and x.isprintable()); st = collections.defaultdict(list)
    for a in to: st[only(O.body(a))].append(a)
    un = []; weak = set()
    for a in ts:
        c = by.get(S.body(a), [])
        if not c and only(S.body(a)): c = st.get(only(S.body(a)), []); weak.add(a)      # same strings, other code
        us = {sym.get(x, ('?', '?'))[1] for x in c}; un.append((a, c, us))
    lab = [next(iter(us)) if len(us) == 1 else None for a, c, us in un]
    for i, (a, c, us) in enumerate(un):      # ambiguous: the file of the nearest certain neighbour, when it is a candidate
        if len(us) > 1:
            for d in range(1, 40):
                h = [lab[j] for j in (i - d, i + d) if 0 <= j < len(lab) and lab[j] in us]
                if h: lab[i] = h[0]; break
    last = None
    for i, (a, c, us) in enumerate(un):
        u = lab[i] or '??'; near = [lab[j] for j in range(i - 6, i + 7) if 0 <= j < len(lab) and j != i and lab[j]]
        isl = '!!' if u != '??' and near and near.count(u) == 0 else '  '
        if u != last: print('== ' + u); last = u
        n = next((sym[x][0] for x in c if x in sym and sym[x][1] == u), ''); print('  %s%s%06x %s' % (isl, '~' if a in weak and c else ' ', a, n[:110] or ' '.join(x for x in S.body(a)[1] if x[0] != '(')[:90]))
    left = [x for x in to if not any(x in c for _, c, _ in un)]; print('ours without a shipped partner', len(left))
    for x in left: print('   ', *sym.get(x, ('?',)))
