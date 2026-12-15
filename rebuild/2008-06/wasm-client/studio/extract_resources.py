"""Read-only extraction of the 2008-06 Roblox.exe Studio UI resources used by studio.js:
RT_BITMAP toolbar strips (128 standard, 135 tools, 137 run, 145 camera) -> PNG (top-left colour = transparent),
RT_MENU 128 (main frame menu) + 103 (Explorer right-click) + RT_STRING tooltips -> menu.json. Run: python studio/extract_resources.py (needs pefile, Pillow)."""
import io, json, struct, pathlib, pefile
from PIL import Image
ROOT = pathlib.Path(__file__).resolve().parents[4]
OUT = pathlib.Path(__file__).resolve().parent
pe = pefile.PE(str(ROOT / 'clients/2008-06/Roblox.exe'))
def table(tid):
    return [e for e in pe.DIRECTORY_ENTRY_RESOURCE.entries if e.struct.Id == tid][0].directory.entries
def res(tid, n):
    for e in table(tid):
        if e.struct.Id == n:
            d = e.directory.entries[0].data.struct
            return pe.get_data(d.OffsetToData, d.Size)
for n, name in ((128, 'standard'), (135, 'tools'), (137, 'run'), (145, 'camera')):
    b = res(2, n)
    bpp = struct.unpack_from('<H', b, 14)[0]
    pal = 4 * (1 << bpp) if bpp <= 8 else 0
    im = Image.open(io.BytesIO(struct.pack('<2sIHHI', b'BM', 14 + len(b), 0, 0, 14 + struct.unpack_from('<I', b, 0)[0] + pal) + b)).convert('RGBA')
    key = im.getpixel((0, 0))
    im.putdata([(0, 0, 0, 0) if p == key else p for p in im.getdata()])
    im.save(OUT / f'tb_{name}.png')
strs = {}
for e in table(6):
    d = e.directory.entries[0].data.struct; b = pe.get_data(d.OffsetToData, d.Size); p = 0
    for i in range(16):
        l = struct.unpack_from('<H', b, p)[0]; p += 2
        if l: strs[(e.struct.Id - 1) * 16 + i] = b[p:p + l * 2].decode('utf-16le')
        p += l * 2
b = res(4, 128); pos = 4
def cstr():
    global pos
    q = pos
    while b[q:q + 2] != b'\0\0' or (q - pos) % 2: q += 1
    t = b[pos:q].decode('utf-16le'); pos = q + 2; return t
def items():
    global pos
    out = []
    while True:
        fl = struct.unpack_from('<H', b, pos)[0]; pos += 2
        if fl & 0x10:
            t = cstr(); out.append({'t': t, 'sub': items()})
        else:
            cid = struct.unpack_from('<H', b, pos)[0]; pos += 2; t = cstr()
            out.append({'t': t, 'id': cid, 'tip': strs.get(cid, '').split('\n')[0], 'tt': (strs.get(cid, '').split('\n') + [''])[1]} if (t or cid) else {'sep': 1})
        if fl & 0x80: return out
tbs = {}
for n, name in ((128, 'standard'), (135, 'tools'), (137, 'run'), (145, 'camera')):
    t = res(241, n); c = struct.unpack_from('<H', t, 6)[0]
    tbs[name] = [{'id': i, 'tip': strs.get(i, '').split('\n')[0], 'tt': (strs.get(i, '').split('\n') + [''])[1]} if i else {'sep': 1} for i in struct.unpack_from('<%dH' % c, t, 8)]
# RT_ACCELERATOR 128 (frame): FVIRTKEY 1, FSHIFT 4, FCONTROL 8, FALT 0x10
a = res(9, 128)
accel = [dict(zip(('f', 'k', 'id'), struct.unpack_from('<HHH', a, i * 8))) for i in range(len(a) // 8)]
# IDB_CLASSIMAGES = "PNG" resource 133 (16x16 x 45, alpha): CRobloxTreeCtrl image list (Create 16x16 ILC_COLOR32, 0041323x).
png = [e for e in pe.DIRECTORY_ENTRY_RESOURCE.entries if e.struct.Id == 18592][0].directory.entries
for e in png:
    if e.struct.Id == 133:
        d = e.directory.entries[0].data.struct
        (OUT / 'explorer.png').write_bytes(pe.get_data(d.OffsetToData, d.Size))
# ReflectionMetadata.xml sits next to Roblox.exe (path string at 0x414bb0); same file as work/2008-06/original-p4-reference.
import xml.etree.ElementTree as ET
xml = ROOT / 'work/wasm-client/original-client/ReflectionMetadata.xml'
meta = {}
for it in ET.parse(xml).getroot().iter('Item'):
    if it.get('class') != 'ReflectionMetadataClass': continue
    p = {s.get('name'): (s.text or '') for s in it.find('Properties') if s.get('name')}
    meta[p['Name']] = {k: int(p[v]) for k, v in (('o', 'ExplorerOrder'), ('i', 'ExplorerImageIndex')) if v in p}
    # Metadata::Item flags (+0x130 Browsable default true, +0x131 Deprecated, +0x132 Preliminary): CInsertObjectDialog::addClasses filter
    meta[p['Name']].update({k: 1 for k, v, want in (('nb', 'Browsable', 'false'), ('d', 'Deprecated', 'true'), ('p', 'Preliminary', 'true')) if p.get(v) == want})
S = {k: strs[k] for k in (128, 130, 131, 133, 135, 186, 190, 191, 192, 193, 194, 200, 57345, 9501, 9502)}
(OUT / 'meta.json').write_text(json.dumps({'classes': meta, 'accel': accel, 'strings': S}, indent=0))
main = items()
b = res(4, 103); pos = 4   # RT_MENU 103 "Selection": CRobloxTreeCtrl right-click popup
ctx = items()[0]['sub']
(OUT / 'menu.json').write_text(json.dumps({'menu': main, 'ctx': ctx, 'toolbars': tbs}, indent=1))
