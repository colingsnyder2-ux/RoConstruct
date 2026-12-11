"""dz3: typed overlays for data stand-ins whose original bytes are non-zero.
  python work/native-client/link/datazero3_build.py   -> writes overlays into one-build-extras/datazero-overlays.json, one-build-extras/OneBuildDataGaps_dz3.cpp,
  link/datazero3-aliases.txt, link/datazero3-swaps.txt (objects are compiled by the caller).
1) SCALARS: VA of toy-named const scalars found from the linked analog objs' relocations to them (SCALAR_VA, evidence in the table) and the value read from clients/2008-06/Roblox.exe.
2) POINTER TABLES (zero-stub in OneBuildDataZero_dz2 / pointer words zeroed in OneBuildDataGaps): each original pointer word that resolves to a symbol the link defines
   (_fn_<addr>, a real name from the identity registry that is in the map, or a stand-in at that address) becomes a typed initializer; private alias names
   _dz3t_<addr> -> real symbol go to datazero3-aliases.txt. Unresolved pointer words stay 0 (the target function/object is not in the link)."""
import json, re, struct, sys
from pathlib import Path
import pefile
H = Path(__file__).resolve().parent; NC = H.parent; ROOT = NC.parents[1]
sys.path.insert(0, str(NC))
import ob_util  # noqa: E402
pe = pefile.PE(str(ROOT / 'clients/2008-06/Roblox.exe'), fast_load=True)
B = pe.OPTIONAL_HEADER.ImageBase; img = pe.get_memory_mapped_image()
secs = [(s.Name.rstrip(b'\0').decode(), B + s.VirtualAddress, B + s.VirtualAddress + s.Misc_VirtualSize) for s in pe.sections]
def sec(a):
    for n, lo, hi in secs:
        if lo <= a < hi: return n
    return '?'
def rd(va, n): return bytes(img[va - B:va - B + n])
# --- 1) scalars: ident -> (type, VA, evidence). VA from relocation of the linked analog obj, mapped into the original function by instruction alignment.
SCALAR_VA = {
    'K_mul': ('float', 0x827490, 'fmul in analog UnclassifiedMiscBH @fn_0067f550 aligned to original fmul'),
    'K_scale': ('float', 0x819b48, 'fld in analog @fn_0067f550, exact opcode context at original function'),
    'g_floatConst': ('float', 0x8163a4, '6 relocs, all in original 0x4492d0 (fld)'),
    'kHalf': ('float', 0x819bac, 'fld/fmul in original 0x6825b0'),
    'timeScale': ('float', 0x8249f8, 'fmul in original 0x4add50'),
    'kPendingIdle': ('double', 0x8199d0, 'fld in original 0x45c890'),
    'limit': ('double', 0x82cef8, 'fcomp in original 0x53f9e0'),
    'sampleInterval': ('double', 0x94f640, 'fld in original 0x5a02e0'),
    'currentValue': ('float', 0x9326f8, 'fstp in original 0x45d4c0'),
    'g_float_0084e97c': ('float', 0x84e97c, 'address in identifier'),
    'g_renderFactoryType': ('int', 0x965cc0, 'mov in original 0x551920/0x551a30'),
    'showFrameRate': ('bool', 0x94065c, 'mov in original 0x4d71a0'),
}
STRING_VA = {'prefix0': 0x94c420, 'prefix1': 0x94c424, 'prefix2': 0x94c428}   # const char* const: pointer word at VA -> string in .rdata
ovl_f = NC / 'one-build-extras/datazero-overlays.json'
ovl = json.loads(ovl_f.read_text())
def lit(t, va):
    if t == 'float':
        f = struct.unpack('<f', rd(va, 4))[0]
        for pr in range(1, 10):   # shortest decimal that round-trips to the same float
            if struct.unpack('<f', struct.pack('<f', float('%.*g' % (pr, f))))[0] == f: break
        t_ = '%.*g' % (pr, f)
        return t_ + ('f' if '.' in t_ or 'e' in t_ else '.0f')
    if t == 'double':
        return repr(struct.unpack('<d', rd(va, 8))[0])
    if t == 'bool': return str(rd(va, 1)[0])
    w = struct.unpack('<I', rd(va, 4))[0]
    return '(int)%du' % w if w > 0x7fffffff else str(w)
nsc = 0
for ident, (t, va, ev) in SCALAR_VA.items():
    l = lit(t, va)
    iscon = ident in ('K_mul', 'K_scale', 'g_floatConst', 'kHalf', 'timeScale', 'kPendingIdle', 'limit')
    c = '   // INFERRED: original initial value at VA 0x%08x (%s)' % (va, ev)
    ovl[ident] = ('extern const %s %s; const %s %s = %s;' % (t, ident, t, ident, l) if iscon else '%s %s = %s;' % (t, ident, l)) + c
    nsc += 1
def cstr(va):
    b = rd(va, 64).split(b'\0')[0]; return b.decode('latin1')
for ident, pva in STRING_VA.items():
    p = struct.unpack('<I', rd(pva, 4))[0]
    ovl[ident] = 'extern const const char* %s; const const char* %s = "%s";   // INFERRED: original pointer word at VA 0x%08x -> string at 0x%08x' % (ident, ident, cstr(p), pva, p)
    nsc += 1
# --- 2) pointer tables
reg = ob_util.load_registry()
mapnames = set(); on = False
for l in open(ROOT / 'out/one-build/run/playsolo35.map', errors='replace'):
    if 'Publics by Value' in l: on = True; continue
    q = l.split()
    if on and len(q) >= 4 and ':' in q[0]: mapnames.add(q[1])
sys.path.insert(0, str(H))
import datazero3_coff as coff2
dz = coff2.symdata(str(ROOT / 'out/one-build/native-sources/OneBuildDataZero_dz2.obj'))
gp = coff2.symdata(str(ROOT / 'out/one-build/link/dupfix/OneBuildDataGaps.obj'))
stand = {}
for tbl in (dz, gp):
    for k in tbl:
        m = re.match(r'^_g_(?:data_)?([0-9a-f]{8})$', k)
        if m: stand[int(m.group(1), 16)] = (k[1:], len(tbl[k][1]))
aliases = {}
def resolve(w, local_gaps=False):
    """-> (expr, decl) or None"""
    h = '%08x' % w
    if sec(w) == '.text':
        if '_fn_' + h in mapnames: return ('(void*)fn_%s' % h, 'extern "C" void fn_%s(void);' % h)
        r = reg.get(h) or {}; n = r.get('name')
        if n and not r.get('placeholder') and n in mapnames:
            aliases['_dz3t_' + h] = n; return ('(void*)dz3t_%s' % h, 'extern "C" void dz3t_%s(void);' % h)
        return None
    for a, (k, l) in stand.items():
        if a <= w < a + l:
            return ('(char*)%s + %d' % (k, w - a) if w != a else '(void*)' + k, '' if local_gaps else 'extern "C" char %s[];' % k)
    r = reg.get(h) or {}; n = r.get('name')
    if n and not r.get('placeholder') and n in mapnames:
        aliases['_dz3t_' + h] = n; return ('(void*)dz3t_%s' % h, 'extern "C" char dz3t_%s[];' % h)
    return None
def textish(w):
    b = struct.pack('<I', w); nz = [x for x in b if x]
    return len(nz) >= 2 and b[0] and b[3] == 0 and all(65 <= x <= 90 or 97 <= x <= 122 or x in (35, 37) for x in nz)   # 'ddd', '%#S', 'MMM' (strings that look like image pointers)
def table(va, n, local_gaps=False):
    """-> (decls, init words, nres, nunres) from the original bytes at va"""
    decls, words, nres, nun = [], [], 0, 0
    for i in range(0, n - 3, 4):
        w = struct.unpack('<I', rd(va + i, 4))[0]
        if B <= w < B + len(img) and not textish(w):
            r = resolve(w, local_gaps)
            if r:
                words.append(r[0]); nres += 1
                if r[1]: decls.append(r[1])
            else:
                words.append('0'); nun += 1   # pointer to something the link does not define
        else:
            words.append('(void*)0x%x' % w if w else '0')
    return decls, words, nres, nun
def tdname(nm, size):
    """string literal if it fits with its NUL, else a char list (the stand-in window cut the name off)"""
    return '"%s"' % nm if len(nm) < size else '{ %s }' % ', '.join("'%s'" % c for c in nm[:size])
def row_diff(sym, tbl):
    va = int(re.search(r'([0-9a-f]{8})$', sym).group(1), 16); d = tbl[sym]
    return va, len(d[1]), rd(va, len(d[1])) != d[1] and not d[2]
import csv
R = [x for x in csv.DictReader(open(H / 'datazero-classify.tsv'), delimiter='\t') if x['kind'] == 'addr-data' and x['orig_zero'] == 'N']
fixed_dz, fixed_gp, left = [], [], []
gaps_new = {}   # symbol -> replacement source line(s)
for x in R:
    s = x['symbol']; ident = s[1:]
    tbl = dz if s in dz else gp
    if s not in tbl: left.append((s, 'no definition')); continue
    va, n, differs = row_diff(s, tbl)
    if not differs: continue
    local = tbl is gp
    decls, words, nres, nun = table(va, n, local)
    raw = rd(va, n)
    if tbl is dz:
        if raw[8:11] == b'.?A' and raw[4:8] == b'\0\0\0\0' and nres == 1 and struct.unpack('<I', raw[:4])[0] == 0x850180:
            nm = raw[8:].split(b'\0')[0].decode('latin1')
            ovl[ident] = ' '.join(dict.fromkeys(decls)) + ' struct { void* vftable; void* spare; char name[%d]; } %s = { %s, 0, %s };   // INFERRED: RTTI TypeDescriptor at VA 0x%08x' % (n - 8, ident, words[0], tdname(nm, n - 8), va)
            fixed_dz.append((s, 'rtti')); continue
        if nres == 0 and not nun:   # no pointer words: scalar data
            ovl[ident] = '__declspec(align(16)) unsigned int %s[%d] = { %s };   // INFERRED: original data words at VA 0x%08x' % (ident, n // 4, ', '.join('0x%x' % struct.unpack_from('<I', raw, i)[0] for i in range(0, n, 4)), va)
            fixed_dz.append((s, 'scalar')); continue
        if nres == 0: left.append((s, 'unresolved pointers (%d): targets not defined by the link' % nun)); continue
        ovl[ident] = ' '.join(dict.fromkeys(decls)) + ' __declspec(align(16)) void* %s[%d] = { %s };   // INFERRED: original words at VA 0x%08x%s' % (
            ident, n // 4, ', '.join(words), va, ('; %d pointer word(s) not defined by the link stay 0' % nun) if nun else '')
        fixed_dz.append((s, nres, nun))
    else:
        if raw[:2] != b'\0\0' and len(raw) == 4 and textish(struct.unpack('<I', raw)[0]):
            t = raw.split(b'\0')[0].decode('latin1').replace('%', '%')
            gaps_new[ident] = 'char %s[4] = "%s";   // INFERRED: original bytes are a format string (looked like an image pointer, so datagaps zeroed it)' % (ident, t)
            fixed_gp.append((s, 'string')); continue
        if nres == 0:
            left.append((s, 'no resolvable pointer (%d unresolved)' % nun)); continue
        if raw[8:11] == b'.?A' and raw[4:8] == b'\0\0\0\0' and nres == 1 and struct.unpack('<I', raw[:4])[0] == 0x850180:
            nm = raw[8:].split(b'\0')[0].decode('latin1')
            gaps_new[ident] = ' '.join(dict.fromkeys(decls)) + ' struct { void* vftable; void* spare; char name[%d]; } %s = { %s, 0, %s };   // INFERRED: RTTI TypeDescriptor at VA 0x%08x' % (n - 8, ident, words[0], tdname(nm, n - 8), va)
        else:
            gaps_new[ident] = '%s void* %s[%d] = { %s };   // INFERRED: original words at VA 0x%08x%s' % (' '.join(dict.fromkeys(decls)), ident, n // 4, ', '.join(words), va, ('; %d pointer word(s) not defined by the link stay 0' % nun) if nun else '')
        fixed_gp.append((s, nres, nun))
ovl_f.write_text(json.dumps(ovl, indent=1))
# gaps cpp: copy of the generated source with the fixed symbols replaced
src = (ROOT / 'out/one-build/link/dupfix/OneBuildDataGaps.cpp').read_text().splitlines()
out = []
decl_lines = []
for l in src:
    m = re.match(r'unsigned char (\w+)\[\d+\] = ', l)
    if m and m.group(1) in gaps_new:
        out.append(gaps_new[m.group(1)])
    else:
        out.append(l)
(NC / 'one-build-extras/OneBuildDataGaps_dz3.cpp').write_text('\n'.join(out) + '\n')
(H / 'datazero3-aliases.txt').write_text(''.join('"/alternatename:%s=%s"\n' % (k, v) for k, v in sorted(aliases.items())))
O = 'C:\\Users\\colin\\RoConstruct\\out\\one-build\\'
(H / 'datazero3-swaps.txt').write_text(O + 'native-sources\\OneBuildDataZero_dz2.obj=' + O + 'native-sources\\OneBuildDataZero_dz3.obj\n'
                                       + O + 'link\\dupfix\\OneBuildDataGaps.obj=' + O + 'native-sources\\OneBuildDataGaps_dz3.obj\n')
print('scalars overlaid', nsc, '| dz tables fixed', len(fixed_dz), '| gaps fixed', len(fixed_gp), '| aliases', len(aliases))
print('left', left)
