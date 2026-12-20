"""rtti_namer.py OUT_OPS.json: name junk-named client units from RTTI in clients/2008-06/Roblox.exe.
Signals per unit: (1) the fn_/sub_ addresses it defines (from text) found in link/rtti-func-names.tsv / rtti-method-names.tsv
(virtual method of a class); (2) 0x00XXXXXX constants that are vtables in the exe (vtable[-1] -> COL -> TypeDescriptor name).
Proposes <Class>[_method].cpp in the same folder when one class wins. Writes layout_auto move ops; changes nothing."""
import collections, csv, json, re, struct, subprocess, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[2]
L = ROOT / 'rebuild/2008-06/layout'
exe = (ROOT / 'clients/2008-06/Roblox.exe').read_bytes()
pe = struct.unpack_from('<I', exe, 0x3c)[0]; nsec = struct.unpack_from('<H', exe, pe + 6)[0]; ohs = struct.unpack_from('<H', exe, pe + 20)[0]
base = struct.unpack_from('<I', exe, pe + 24 + 28)[0]
secs = [struct.unpack_from('<8sIIII', exe, pe + 24 + ohs + 40 * i) for i in range(nsec)]


def rd(va, n=4):
    for _, vs, v, rs, ro in secs:
        if base + v <= va < base + v + max(vs, rs):
            o = ro + va - base - v
            return exe[o:o + n] if o + n <= len(exe) else None
    return None


def u32(va):
    b = rd(va); return struct.unpack('<I', b)[0] if b else None


def vtable_class(va):
    col = u32(va - 4)
    if not col or u32(col) != 0:
        return None
    td = u32(col + 12)
    if not td:
        return None
    nm = rd(td + 8, 200)
    if not nm or not nm.startswith(b'.?A'):
        return None
    return nm.split(b'\0')[0].decode('latin-1')


GENERIC = {'holder', 'Creator', 'BoundFuncDesc', 'Table', 'EventData', 'Item', 'Impl', 'Node', 'functor_manager', 'WeakReferenceCountedPointer',
           'CComContainedObject', 'CComObject', 'CComAggObject', 'FactoryProduct', 'sp_counted_impl_p', 'sp_counted_impl_pd', 'Descriptor'}


def demangle_cls(m):   # '.?AVFoo@Bar@RBX@@' -> 'Foo' ; templates '?$X@VArg@...' -> X_Arg ; nested Creator@?$FactoryProduct@VArg -> Creator_Arg
    m = re.sub(r'^\.\?A[VU]', '', m)
    head = m[2:].split('@')[0] if m.startswith('?$') else m.split('@')[0]
    if head in GENERIC or m.startswith('?$'):
        a = re.search(r'(?:P[AB])?[VU]([A-Za-z_]\w+)@', m[len(head) + 2:])
        if a and a[1] not in GENERIC:
            return head + '_' + a[1]
        if head in GENERIC:
            return None
    return head


fn = {}
for r in csv.DictReader(open(ROOT / 'work/native-client/link/rtti-func-names.tsv'), delimiter='\t'):
    if r['n_vtables'] == '1':
        c = demangle_cls('.?AV' + r['class'] + '@')
        if c:
            fn[r['func_va']] = (c, None)
for r in csv.DictReader(open(ROOT / 'work/native-client/link/rtti-method-names.tsv'), delimiter='\t'):
    if r['confidence'] in ('high', 'medium'):
        c = demangle_cls('.?AV' + r['class'] + '@')
        if c:
            fn[r['addr']] = (c, r['method'])
junk = subprocess.run([sys.executable, str(HERE / 'junk_names.py'), '--list'], capture_output=True, text=True, cwd=ROOT).stdout.splitlines()[1:]
ops, taken = [], set()
for line in junk:
    rel = line.split()[-1]
    if 'OneBuildData' in rel:
        continue
    t = (L / rel).read_bytes().decode('latin-1')
    t = re.sub(r'//[^\n]*', '', t)
    defs = set(re.findall(r'\b(?:fn|sub)_(00[0-9a-f]{6})\s*\(', t)) | set(re.findall(r'_(00[0-9a-f]{6})', Path(rel).stem))
    votes, meth = collections.Counter(), collections.Counter()
    for a in defs:
        if a in fn:
            votes[fn[a][0]] += 3
            if fn[a][1]:
                meth[(fn[a][0], fn[a][1])] += 1
    for k in set(re.findall(r'0x(00[4-9][0-9a-f]{5})\b', t)):
        c = vtable_class(int(k, 16))
        c = c and demangle_cls(c)
        if c:
            votes[c] += 1
    if not votes:
        continue
    (c, v), *rest = votes.most_common(2) + [(None, 0)]
    if rest[0][1] == v or not re.match(r'^[A-Za-z_]\w{2,}$', c):
        continue
    m = [x for (cc, x), _ in meth.most_common() if cc == c]
    stem = c + ('_' + m[0] if m else '')
    d = str(Path(rel).parent.as_posix()); new = d + '/' + stem + '.cpp'; i = 2
    while (L / new).exists() or new in taken:
        new = '%s/%s_%d.cpp' % (d, stem, i); i += 1
    taken.add(new)
    ops.append({'op': 'move', 'from': rel, 'to': new})
Path(sys.argv[1]).write_text(json.dumps(ops, indent=1))
print(len(ops), 'of', len(junk)); [print(' ', Path(o['from']).name, '->', Path(o['to']).name) for o in ops]
