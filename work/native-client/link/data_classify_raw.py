"""Classify symbols OneBuildDataZero*/DataGaps define AND the link uses (map) against the original exe.
python datazero_classify.py [map]  -> datazero-classify.tsv + counts on stdout."""
import re, sys, json, struct, collections, bisect
from pathlib import Path
import pefile
H = Path(__file__).resolve().parent; ROOT = H.parents[2]
sys.path.insert(0, str(H.parent)); import ob_util
MAP = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / 'out/one-build/run/playsolo33.map'
EXE = MAP.with_suffix('.exe')
pe = pefile.PE(str(ROOT / 'clients/2008-06/Roblox.exe')); B = pe.OPTIONAL_HEADER.ImageBase; img = pe.get_memory_mapped_image()
secs = [(s.Name.rstrip(b'\0').decode(), B + s.VirtualAddress, B + s.VirtualAddress + s.Misc_VirtualSize, s.SizeOfRawData) for s in pe.sections]
def sect(a):
    for n, lo, hi, raw in secs:
        if lo <= a < hi: return n, (a - lo >= raw)
    return '?', False
def orig(a, n):
    o = a - B; return bytes(img[o:o + n])
# new exe (for string content)
pn = pefile.PE(str(EXE)); Bn = pn.OPTIONAL_HEADER.ImageBase; imn = pn.get_memory_mapped_image()
# map rows
rows = []; allv = []
for l in open(MAP, errors='replace'):
    m = re.match(r'\s*(\w+:\w+)\s+(\S+)\s+([0-9a-f]{8})\s+(?:f\s+)?(?:i\s+)?(\S+)\s*$', l)
    if m:
        allv.append(int(m.group(3), 16))
        if m.group(4).startswith('OneBuildData'): rows.append((m.group(2), int(m.group(3), 16), m.group(4)))
allv = sorted(set(allv))
reg = ob_util.load_registry()
byname = {r['name']: a for a, r in reg.items() if r.get('name') and not r.get('placeholder')}
code = sorted((int(a, 16), r.get('owner_class')) for a, r in reg.items() if r.get('kind') == 'code')
code_a = [c[0] for c in code]
vt = collections.defaultdict(set)
for i, l in enumerate(open(H / 'rtti-vtables.tsv')):
    if i: p = l.split('\t'); vt[int(p[0], 16)].add(p[1])
text = [(lo, hi) for n, lo, hi, _ in secs if n == '.text']
tb = bytes(img[text[0][0] - B: text[0][1] - B]) if text else b''
SZ = {'_N': 1, 'D': 1, 'C': 1, 'E': 1, 'F': 2, 'G': 2, 'H': 4, 'I': 4, 'J': 4, 'K': 4, 'M': 4, 'N': 8, '_J': 8, '_K': 8}
def mtype(n):
    m = re.match(r'^\?[^@]+(?:@[^@]+)*?@@3(PA|PB|)(\w+?)([AB])$', n)
    if not m: return None
    return ('P' if m.group(1) else '') + m.group(2)
def strlen(n):
    m = re.match(r'\?\?_C@_[01]([0-9A-P]+?)@?[0-9A-Z]{8}@', n)
    m = re.match(r'\?\?_C@_0([^@]+)@', n)
    if not m: return None
    t = m.group(1)
    if t.isdigit() and len(t) == 1: return int(t) + 1
    v = 0
    for ch in t.rstrip('@'):
        v = v * 16 + (ord(ch) - 65)
    return v
def xref_owner(va):
    p = struct.pack('<I', va); out = collections.Counter(); i = tb.find(p); k = 0
    while i >= 0 and k < 200:
        x = text[0][0] + i; j = bisect.bisect_right(code_a, x) - 1
        if j >= 0 and code[j][1]: out[code[j][1]] += 1
        k += 1; i = tb.find(p, i + 1)
    return out.most_common(2), k
# class -> native file index
cdir = ROOT / 'rebuild/2008-06/native-classes'; cf = collections.defaultdict(collections.Counter)
rx = re.compile(r'\b([A-Za-z_]\w*(?:::[A-Za-z_]\w*)*)::~?[A-Za-z_]\w*\s*\(')
for f in cdir.glob('*.cpp'):
    if f.name.startswith('OneBuild'): continue
    t = f.read_text(errors='replace')
    for c, k in collections.Counter(rx.findall(t)).items():
        cf[c][f.name] += k
        cf[c.split('::')[-1]][f.name] += k
def owner_file(c):
    if c in cf: return cf[c].most_common(1)[0][0]
    return ''
out = []
for n, va, obj in rows:
    a = None; how = ''
    m = re.search(r'(?:^|[_?])(?:g|dat|vt|vtbl|data|flag|slot|prop)_(?:data_|flag_)?([0-9a-f]{6,8})\b', n)
    if not m: m = re.search(r'_([0-9a-f]{8})$', n)
    if not m: m = re.search(r'[a-z]C([0-9a-f]{6})@', n)
    if m: a = int(m.group(1), 16); a = a + 0x400000 if a < 0x400000 else a; how = 'name'
    if a is None:
        k = n[1:] if n.startswith('_') else n
        for cand in (n, k):
            if cand in byname: a = int(byname[cand], 16); how = 'registry'; break
    if a is None and n.startswith('??_C@'):
        L = strlen(n); nv = va - Bn
        if L:
            s = bytes(imn[nv:nv + L]); o = bytes(img).find(s)
            if o >= 0: a = B + o; how = 'strsearch'
    if a is not None and not (B <= a < secs[-1][2]): a = None
    nxt = allv[bisect.bisect_right(allv, va)] if bisect.bisect_right(allv, va) < len(allv) else va + 4
    sz = min(nxt - va, 64)
    t = mtype(n)
    nslot = max((int(r) for r in []), default=0)
    if t and t in SZ: sz = SZ[t]
    elif t and t.startswith('P'): sz = 4
    if n.startswith('??_C@'): sz = strlen(n) or sz
    if a is None: sec, bss, zero, fl = '?', False, '', ''
    else:
        sec, bss = sect(a)
        d = b'' if bss else orig(a, sz)
        zero = 'Y' if (bss or not any(d)) else 'N'
    # kind
    if n.startswith('??_7') or n.startswith('_vt_') or (a in vt): kind = 'vtable'
    elif n.startswith('??_R') or '_TI' in n[:6] or 'type_info' in n or n.startswith('??_8'): kind = 'rtti'
    elif re.search(r'(classC|class[A-Z]\w+@@2UCRuntimeClass|CRuntimeClass|_classInit)', n): kind = 'cruntimeclass'
    elif re.search(r'messageMap|_messageEntries|MessageMap', n): kind = 'messagemap'
    elif n.startswith('??_C@') or re.match(r'\?s[A-Z]\w+@.*@@3PADA', n): kind = 'string'
    elif t and (t in SZ or t.startswith('P')): kind = 'scalar'
    elif t: kind = 'struct'
    elif re.match(r'_g_(data_)?[0-9a-f]{8}$', n): kind = 'addr-data'
    else: kind = 'unknown'
    cls = ''
    if kind == 'vtable' and a in vt: cls = ','.join(sorted(vt[a]))
    own = ''; xr = ''
    if a is not None and zero == 'N' and not cls:
        top, nx = xref_owner(a); xr = '%d' % nx
        if top: cls = top[0][0]
    if not cls:
        mm = re.match(r'\?\w+@((?:\w+@)+)@3', n)
        if mm: cls = '::'.join(reversed(mm.group(1).strip('@').split('@')))
    own = owner_file(cls.split(',')[0]) if cls else ''
    if kind == 'string' and not own:
        mm = re.match(r'\?(s\w+)@', n)
    ptrs = ''
    if a is not None and not bss and sec != '?':
        d = orig(a, sz); ptrs = str(sum(1 for i in range(0, len(d) - 3, 4) if 0x401000 <= int.from_bytes(d[i:i + 4], 'little') < 0x9a0000))
    live = ''
    if a is not None and not bss and sec != '?' and zero == 'N':   # actual bytes in the linked exe vs original (pointer words: both inside the image = ok)
        d0 = orig(a, sz); d1 = bytes(imn[va - Bn:va - Bn + sz]); live = 'exact'
        for i in range(0, len(d0) - 3, 4):
            w0 = int.from_bytes(d0[i:i + 4], 'little'); w1 = int.from_bytes(d1[i:i + 4], 'little')
            if w0 != w1:
                if 0x401000 <= w0 < 0x9a0000 and 0x401000 <= w1 < 0xa80000 and w1: live = 'ptr-ok' if live != 'wrong' else live
                else: live = 'wrong'; break
        if len(d0) % 4 and d0[len(d0) // 4 * 4:] != d1[len(d0) // 4 * 4:len(d0)]: live = 'wrong'
    if live: init = live; out.append((n, obj, '%08x' % a if a else '', how, sec, sz, zero, kind, cls, own, xr, ptrs, init)); continue
    if obj == 'OneBuildDataGaps.obj': init = 'orig-bytes-ptrs-zeroed' if zero != 'Y' else 'zero'
    elif kind == 'string': init = 'string-literal'
    elif kind == 'scalar': init = 'pinned-scalar' if a else 'zero-unresolved'
    elif a is None: init = 'zero-unresolved'
    else: init = 'zero-stub'
    out.append((n, obj, '%08x' % a if a else '', how, sec, sz, zero, kind, cls, own, xr, ptrs, init))
H2 = ['symbol', 'obj', 'orig_va', 'va_how', 'section', 'size', 'orig_zero', 'kind', 'class', 'owner_file', 'xrefs', 'ptr_words', 'link_init']
(H / 'data-classify-raw.tsv').write_text('\n'.join(['\t'.join(H2)] + ['\t'.join(map(str, r)) for r in out]) + '\n')
print('used symbols', len(out), dict(collections.Counter(r[1] for r in out)))
print('va unresolved', sum(1 for r in out if not r[2]))
c = collections.Counter((r[7], r[6] or '?') for r in out)
for k in sorted(c): print(k, c[k])
c2 = collections.Counter((r[7], r[12]) for r in out if r[6] == 'N')
print('NONZERO in original, by kind/init (behaviour bugs today unless pinned/string):')
for k in sorted(c2): print('  ', k, c2[k])
print('unresolved-VA by kind', dict(collections.Counter(r[7] for r in out if not r[2])))
print('nonzero total', sum(1 for r in out if r[6] == 'N'), 'with owner file', sum(1 for r in out if r[6] == 'N' and r[9]))
