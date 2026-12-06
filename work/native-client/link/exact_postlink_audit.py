"""exact_postlink_audit.py [EXE MAP] [ADDR ...]: after a gate, check every rounds/state.json 'exact' function (or ADDRs) in the shipped link.
Default EXE/MAP = canonical.gate build. Per function: map definer obj, ICF co-names, and three reloc-masked byte compares over the obj's own
function bytes (COMDAT section from the symbol to the next symbol/section end, catch blocks included): obj vs linked, obj vs original, linked vs original.
Class: ok = linked bytes == original (any bodydiff row is a tool artifact) | d = another obj defines the name (first definer wins) |
a = ICF: map VA carries other function names | c = linked == obj but obj != original (per-unit 'exact' compared something else) |
x = linked != obj (linker patched / wrong body) | unshipped = Fn_ADDR.obj not in canonical.rsp | gone = name not in map / obj missing. Prints one line per function + counts; exit 1 if any non-ok."""
import sys, os, re, json, glob, collections
import pefile
H = os.path.dirname(os.path.abspath(__file__)); R = os.path.dirname(os.path.dirname(os.path.dirname(H))); sys.path.insert(0, H)
import objdefs
a = sys.argv[1:]
if len(a) >= 2 and a[0].lower().endswith('.exe'): exe, mp, a = a[0], a[1], a[2:]
else:
    g = open(os.path.join(H, 'canonical.gate')).read().split()[1]; exe, mp = ['%s/out/one-build/run/%s.%s' % (R, g, x) for x in ('exe', 'map')]
reg = json.load(open(os.path.join(R, 'work/2008-06/identity-registry.json')))
S = json.load(open(os.path.join(H, 'rounds/state.json')))
todo = a or [k for k, v in S.items() if v['st'] == 'exact']
NS = os.path.join(R, 'out/one-build/native-sources')
rsp = {os.path.basename(l.strip().strip('"')).lower() for l in open(os.path.join(H, 'canonical.rsp'))}
byname = collections.defaultdict(list); byva = collections.defaultdict(list)
for l in open(mp, errors='ignore'):
    m = re.match(r'\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(f?)\s*i?\s*(\S*)', l)
    if m: va = int(m[2], 16); byname[m[1]].append((va, m[4])); byva[va].append(m[1])
def img(p):
    pe = pefile.PE(p, fast_load=True); return pe.get_memory_mapped_image(), pe.OPTIONAL_HEADER.ImageBase
ob, obase = img(exe); gb, gbase = img(os.path.join(R, 'clients/2008-06/Roblox.exe'))
def fnbytes(obj, name):
    """(bytes, reloc offsets) of NAME's body in OBJ, or None."""
    secs, syms, b = objdefs.symtab(obj)
    hit = [s for s in syms if s and s[0] == name and s[1] > 0]
    if not hit: return None
    _, si, _, _, val = hit[0]; n, ch, rp, nr, rsz = secs[si - 1]
    raw = dict(enumerate(objdefs.sections(obj), 1))[si][1]
    nxt = min([s[4] for s in syms if s and s[1] == si and s[4] > val and s[2] in (2, 3) and not s[0].startswith(('$', '__catch$', '.'))] + [rsz])
    rel = [o for o, _, _ in objdefs.relocs(obj).get(si, []) if val <= o < nxt]
    return raw[val:nxt], [o - val for o in rel]
def mask(bs, rel):
    bs = bytearray(bs)
    for o in rel: bs[o:o + 4] = b'\0\0\0\0'
    return bytes(bs)
cnt = collections.Counter(); bad = 0
for A in todo:
    name = (reg.get(A) or {}).get('name'); obj = os.path.join(NS, 'Fn_%s.obj' % A)
    if not name or not os.path.exists(obj): cls, why = 'gone', 'no registry name / Fn obj'
    elif not byname.get(name): cls, why = 'gone', 'name not in map'
    elif (fb := fnbytes(obj, name)) is None: cls, why = 'gone', 'name not defined in Fn_%s.obj' % A
    else:
        va, mobj = byname[name][0]; body, rel = fb; n = len(body); oa = int(A, 16)
        lk = mask(ob[va - obase:va - obase + n], rel); og = mask(gb[oa - gbase:oa - gbase + n], rel); mb = mask(body, rel)
        co = [x for x in byva[va] if x != name and not x.startswith(('__', '$'))]
        if lk == og: cls, why = 'ok', '%d bytes linked == original via %s%s' % (n, mobj, ' (ICF co-names %d)' % len(co) if co else '')
        elif os.path.basename(obj).lower() not in rsp: cls, why = 'unshipped', 'Fn_%s.obj not in canonical.rsp; map definer %s' % (A, mobj)
        elif mobj.lower() != os.path.basename(obj).lower(): cls, why = 'd', 'map definer %s' % mobj
        elif lk != mb: cls, why = 'x', 'linked != obj at +%x' % next(i for i in range(n) if lk[i] != mb[i])
        elif co: cls, why = 'a', 'ICF with %s' % co[0][:60]
        else: cls, why = 'c', 'obj != original at +%x of %d' % (next(i for i in range(n) if mb[i] != og[i]), n)
    cnt[cls] += 1; bad += cls != 'ok'
    print(A, cls, why, (name or '?')[:70], sep='\t')
print('audit:', dict(cnt), 'of', len(todo), file=sys.stderr)
sys.exit(1 if bad else 0)
