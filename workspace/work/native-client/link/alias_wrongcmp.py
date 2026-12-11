"""alias_wrongcmp.py [gate=l6]: classify alias-proof 'wrong' rows by masked body compare of original X (call target in original), original Y (TO's registry addr), our TO.
Reuses alias_proof.py setup via exec (patched to capture X and not rewrite its tsv). Writes rounds/alias-wrongcmp-GATE.tsv."""
import sys, re, collections
from pathlib import Path
H = Path(__file__).resolve().parent
gate = sys.argv[1] if len(sys.argv) > 1 else 'l6'
src = (H / 'alias_proof.py').read_text()
src = src.replace("BAD[:] = [byaddr.get(ot, '%08x' % ot)]", "BAD[:] = [byaddr.get(ot, '%08x' % ot)]; XA[:] = [ot]")
src = src.replace("BAD = []\n", "BAD = []; XA = []\n", 1)
src = src.replace("note = note or '%s+%x orig->%s' % (c, off, BAD[0] if BAD else '?')", "note = note or '%s+%x orig->%s' % (c, off, BAD[0] if BAD else '?'); XS[f] = XS.get(f) or XA[0]")
src = src.replace("rows = []\n", "rows = []; XS = {}\n", 1)
src = src.split("order = {")[0]  # skip tsv write
sys.argv = ['alias_proof.py', gate]
g = {'__file__': str(H / 'alias_proof.py'), '__name__': 'ap'}
exec(compile(src, 'alias_proof_patched', 'exec'), g)
rows, XS, ob, obase, gb, gbase, cs, by, sym, fs, toaddr_by = g['rows'], g['XS'], g['ob'], g['obase'], g['gb'], g['gbase'], g['cs'], g['by'], g['sym'], g['fs'], None
import bisect
codes, byaddr = g['codes'], g['byaddr']
def body(im, base, lo, hi):
    out = bytearray()
    d = bytes(im[lo - base:hi - base])
    for i in cs.disasm(d, lo):
        b = bytearray(i.bytes)
        if i.mnemonic == 'int3': break
        # mask rel32 branches and any 4-byte LE value in image range
        if b[0] in (0xe8, 0xe9) and i.size == 5: b[1:5] = b'\0\0\0\0'
        else:
            for k in range(len(b) - 3):
                v = int.from_bytes(b[k:k+4], 'little')
                if 0x400000 <= v < 0xA00000: b[k:k+4] = b'\0\0\0\0'
        out += b
        if i.mnemonic in ('ret',) and False: break
    return bytes(out)
def end_orig(a):
    j = bisect.bisect_right(codes, a); return min(codes[j] if j < len(codes) else a + 0x400, a + 0x1500)
def end_our(a):
    j = bisect.bisect_right(fs, a); return min(fs[j] if j < len(fs) else a + 0x400, a + 0x1500)
def eq(a, b):
    n = min(len(a), len(b)); return len(a) > 0 and len(b) > 0 and a[:n] == b[:n] and abs(len(a) - len(b)) <= 16
out = []
for r in rows:
    if r[0] != 'wrong': continue
    _, f, t, ta, nc, note = r
    ta = int(ta, 16); X = XS.get(f); Ys = sorted(by.get(t, ())); nm = re.search(r'(?:func_|sub_|fn_)([0-9a-f]{8})', t); Ys = Ys or ([int(nm[1], 16)] if nm else []); noY = not Ys
    caller = note.split('+')[0] if '+' in note else ''
    ob_t = body(ob, obase, ta, end_our(ta))
    bx = body(gb, gbase, X, end_orig(X)) if X else b''
    ys = [(y, body(gb, gbase, y, end_orig(y))) for y in Ys]
    tx = eq(ob_t, bx); ty = [y for y, b in ys if eq(ob_t, b)]
    xy = any(eq(bx, b) for _, b in ys)
    Xn = byaddr.get(X, '?') if X else '?'
    if not X: c = 'UNSURE'
    elif noY: c = 'RELABEL' if tx else 'WRONGALIAS'
    elif tx and X in Ys: c = 'TWIN'
    elif tx and ty and not X in Ys: c = 'TWIN'  # TO==X==Y bodies
    elif tx: c = 'RELABEL'
    elif not tx: c = 'WRONGALIAS'
    else: c = 'UNSURE'
    if c == 'WRONGALIAS' and (len(ob_t) < 6 or X in Ys): c = 'UNSURE'
    if c == 'WRONGALIAS' and len(ob_t) == len(bx): c = 'UNSURE'  # same length, masked bytes differ: inspect
    out.append((c, f, t, '%08x' % X if X else '', ','.join('%08x' % y for y in Ys), caller, ('Ynone ' if noY else '') + 'X=%s lens ours=%d X=%d Y=%s' % (Xn, len(ob_t), len(bx), ','.join(str(len(b)) for _, b in ys))))
out.sort()
with open(H / f'rounds/alias-wrongcmp-{gate}.tsv', 'w', encoding='utf-8') as o:
    o.write('class\tfrom\tto\tX\tY\tcaller\tnote\n')
    for r in out: o.write('\t'.join(r) + '\n')
print(collections.Counter(r[0] for r in out))
for r in out:
    if r[0] in ('WRONGALIAS', 'UNSURE'): print(r[0], r[1][:50], '->', r[2][:50], r[3], r[4], r[6][:80])
