"""import_callers.py [GATE] : Stage 5 import axis -> functions. Reads rounds/imports-diff.tsv (written by stage5.py).
missing: original functions that reference the import's IAT slot (registry names) -> rounds/import-callers.tsv
extra:   our objs that use the import (IAT slot refs + calls to its jmp thunk, map definers) -> rounds/import-extra.tsv
One summary line each. Read-only."""
import sys, os, json, bisect, struct, collections, pefile
H = os.path.dirname(os.path.abspath(__file__)); R = os.path.abspath(os.path.join(H, '../../..'))
g = sys.argv[1] if len(sys.argv) > 1 else open(os.path.join(H, 'canonical.gate')).read().split()[1]
rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(H, 'rounds/imports-diff.tsv'))]
def iat(pe):
    return {(e.dll.decode().lower(), i.name.decode() if i.name else '#%d' % i.ordinal): i.address for e in pe.DIRECTORY_ENTRY_IMPORT for i in e.imports}
def text(pe):
    t = next(s for s in pe.sections if s.Name.startswith(b'.text')); return t.get_data(), pe.OPTIONAL_HEADER.ImageBase + t.VirtualAddress
def scan(pe, want, owner):
    """want: iat va -> key. Returns key -> Counter(owner). Abs dword refs (ff15/ff25/mov) + e8 calls into a ff25 thunk of a wanted slot."""
    d, tva = text(pe); hits = collections.defaultdict(collections.Counter); thunk = {}
    for k in range(len(d) - 5):
        if d[k] == 0xff and d[k + 1] == 0x25:
            v = struct.unpack_from('<I', d, k + 2)[0]
            if v in want: thunk[tva + k] = want[v]
    for k in range(len(d) - 5):
        v = struct.unpack_from('<I', d, k)[0]
        if v in want: hits[want[v]][owner(tva + k)] += 1
        if d[k] == 0xe8:
            t = tva + k + 5 + struct.unpack_from('<i', d, k + 1)[0]
            if t in thunk: hits[thunk[t]][owner(tva + k)] += 1
    return hits
# missing: original side, owner = registry function
po = pefile.PE(os.path.join(R, 'clients/2008-06/Roblox.exe')); reg = json.load(open(os.path.join(R, 'work/2008-06/identity-registry.json')))
codes = sorted(int(a, 16) for a, v in reg.items() if v.get('kind') == 'code'); io = iat(po)
want = {io[(d, n)]: (d, n) for k, d, n in rows if k == 'missing' and (d, n) in io}
own = lambda a: codes[bisect.bisect_right(codes, a) - 1]
hm = scan(po, want, own)
with open(os.path.join(H, 'rounds/import-callers.tsv'), 'w') as o:
    for (d, n), c in sorted(hm.items()):
        for f in sorted(c): o.write('%s\t%s\t%08x\t%s\n' % (d, n, f, reg.get('%08x' % f, {}).get('name', '')[:90]))
print('missing', len(want), 'caller fns', len({f for c in hm.values() for f in c}), '-> rounds/import-callers.tsv')
# extra: our side, owner = map definer obj
pu = pefile.PE(os.path.join(R, 'out/one-build/run/%s.exe' % g)); iu = iat(pu)
want = {iu[(d, n)]: (d, n) for k, d, n in rows if k == 'extra' and (d, n) in iu}
F = []
for l in open(os.path.join(R, 'out/one-build/run/%s.map' % g), errors='ignore'):
    p = l.split()
    if len(p) > 3 and p[0].startswith('0001:'):
        try: F.append((int(p[2], 16), p[-1]))
        except ValueError: pass
F.sort(); A = [a for a, _ in F]
he = scan(pu, want, lambda a: F[bisect.bisect_right(A, a) - 1][1])
with open(os.path.join(H, 'rounds/import-extra.tsv'), 'w') as o:
    for (d, n), c in sorted(he.items()):
        o.write('%s\t%s\t%s\n' % (d, n, ' '.join('%s=%d' % x for x in c.most_common(6) if ':%s' % d.split('.')[0].upper() not in x[0].upper())))
print('extra', len(want), '-> rounds/import-extra.tsv')
