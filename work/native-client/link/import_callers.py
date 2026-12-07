"""import_callers.py [TSV] : for each 'missing' import in rounds/imports-diff.tsv (stage5 axis), the original functions that reference
its IAT slot (call/jmp/mov [iat]) -> rounds/import-callers.tsv (import, caller addr, registry name). Read-only."""
import sys, os, json, bisect, struct, collections, pefile
H = os.path.dirname(os.path.abspath(__file__)); R = os.path.abspath(os.path.join(H, '../../..'))
tsv = sys.argv[1] if len(sys.argv) > 1 else os.path.join(H, 'rounds/imports-diff.tsv')
pe = pefile.PE(os.path.join(R, 'clients/2008-06/Roblox.exe')); base = pe.OPTIONAL_HEADER.ImageBase
iat = {}
for e in pe.DIRECTORY_ENTRY_IMPORT:
    for i in e.imports: iat[(e.dll.decode().lower(), i.name.decode() if i.name else '#%d' % i.ordinal)] = i.address
want = {iat[(d, n)]: (d, n) for k, d, n in (l.rstrip('\n').split('\t') for l in open(tsv)) if k == 'missing' and (d, n) in iat}
reg = json.load(open(os.path.join(R, 'work/2008-06/identity-registry.json')))
codes = sorted(int(a, 16) for a, v in reg.items() if v.get('kind') == 'code')
text = next(s for s in pe.sections if s.Name.startswith(b'.text')); data = text.get_data(); tva = base + text.VirtualAddress
hits = collections.defaultdict(set)
for k in range(len(data) - 3):  # absolute dword == IAT slot (operand of ff15/ff25/8b-mov): 4-byte scan is enough for a list of callers
    v = struct.unpack_from('<I', data, k)[0]
    if v in want:
        a = tva + k; f = codes[bisect.bisect_right(codes, a) - 1]; hits[want[v]].add(f)
with open(os.path.join(H, 'rounds/import-callers.tsv'), 'w') as o:
    for (d, n), fs in sorted(hits.items()):
        for f in sorted(fs): o.write('%s\t%s\t%08x\t%s\n' % (d, n, f, reg.get('%08x' % f, {}).get('name', '')[:90]))
print('missing imports', len(want), 'with callers', len(hits), 'caller fns', len({f for fs in hits.values() for f in fs}))
