"""Stage a curated Novetus charcustom subset (hats, shirts, pants) for the browser avatar panel.

Source: <Novetus>/data/shareddata/charcustom (override with AVATAR_ASSET_ROOT). Each item is the Novetus .rbxm
(Hat / Shirt / Pants instance XML) plus the mesh and texture files the .rbxm names (rbxasset://../../../shareddata/charcustom/...,
which the client resolves to /shareddata/charcustom/..., see build_browser_client.py). The rbxm files are loaded unmodified by the
2008 engine through Player.CharacterAppearance -> loadCharacterAppearance 00495380 -> ContentProvider::load.
Output: work/wasm-client/avatar-stage/ (preloaded at /shareddata/charcustom) and avatar-stage/avatar_catalog.json.
Usage: python stage_avatar_assets.py   (called by build_browser_client.py; no-op when the source folder is absent)
"""
import json
import os
import re
import shutil
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
STAGE = ROOT / 'work/wasm-client/avatar-stage'
SOURCE = Path(os.environ.get('AVATAR_ASSET_ROOT',
              'C:/Users/colin/OneDrive/Documents/roblox junk/novetus-windows-beta/data/shareddata/charcustom'))
CURATED = {
    'hats': ['BlueBaseballCap', 'RedBaseballCap', 'GreenBaseballCap', 'YellowBaseballCap', 'Fedora', 'BusinessFedora',
             'BrownCowboyHat', 'PirateHat', 'WizardsHat', 'VikingHelm', 'PurpleTopHat', 'WhiteTopHat', 'PartyHat',
             'StrawHat', 'SantaHat', 'Helmet', 'TrafficCone', 'WitchHat', 'BunnyEars', '2008RobloxVisor'],
    'shirts': ['Armor', 'BCHoodie', 'BlueHoodie', 'ClassicBlackSuit', 'DarkSide', 'GuestShirt', 'WhiteShirt',
               'GoldenShirtOfBlingBling', 'StanfordHoodie', 'DominoSuit', 'WoodShirt', 'RobesOfPureSilver'],
    'pants': ['BCPants', 'ClassicBlackPants', 'Jeans', 'BlueCheckerboard', 'ShinyPants', 'WoodPants', 'BlueSkaterPants',
              'GreyWizardRobes', 'GoldenWizardRobes'],
}
URL = re.compile(r'rbxasset://\.\./+\.\./\.\./shareddata/charcustom/([^<]+)')   # tolerates the Novetus typo 'rbxasset://..//../../' (FloppyFish)


def repair_rbxm(xml):
    """Make a Novetus/place .rbxm parseable by the 2008 XML reader. A parse failure in any CharacterAppearance item makes the engine drop the
    WHOLE appearance (hat + shirt + pants), so these must never reach the client: CDATA string values ("tag expected" at '<![CDATA[') are
    rewritten as escaped text, and the '..//' typo in rbxasset urls is normalised so the file is staged and found."""
    from xml.sax.saxutils import escape
    xml = re.sub(r'<!\[CDATA\[(.*?)\]\]>', lambda m: escape(m.group(1)), xml, flags=re.S)
    return re.sub(r'rbxasset://\.\./+\.\./\.\./shareddata/', 'rbxasset://../../../shareddata/', xml)


def mesh_v1(data):
    """FileMesh 'version 2.xx' (binary; the 2008 reader only knows version 1.xx) -> 'version 1.00' text, same geometry. v1.00 stores
    positions at twice their size (the engine halves them, see avatar3d.js parseMesh); normals and uv carry over unchanged."""
    import struct
    if not data.startswith(b'version 2.'):
        return None
    nl = data.index(b'\n') + 1
    hs, vs, fs, nv, nf = struct.unpack_from('<HBBII', data, nl)
    vo = nl + hs
    fo = vo + nv * vs
    V = [struct.unpack_from('<8f', data, vo + i * vs) for i in range(nv)]
    g = lambda x: format(x, '.6g')
    out = []   # FileMesh::loadFromMeshFile (rbxview/FileMesh.cpp) fscanf's "[v][n][t]" per vertex: no separator between vertices
    for i in range(nf):
        for k in range(3):
            v = V[struct.unpack_from('<I', data, fo + i * fs + k * 4)[0]]
            out.append('[%s,%s,%s][%s,%s,%s][%s,%s,0]' % tuple(g(x * (2 if j < 3 else 1)) for j, x in enumerate(v)))
    return ('version 1.00\n%d\n' % nf + ''.join(out) + '\n').encode('ascii')


def stage_copy(src, dst):
    """Copy a charcustom file; version-2 meshes are converted to version 1.00."""
    b = src.read_bytes() if src.suffix == '.mesh' else None
    c = mesh_v1(b) if b else None
    if c is None:
        shutil.copy2(src, dst)
    else:
        dst.write_bytes(c)


def main():
    if not SOURCE.is_dir():
        print(f'avatar assets: {SOURCE} not found, skipped')
        return 0
    if STAGE.exists():
        shutil.rmtree(STAGE)
    catalog = {}
    total = 0
    for kind, names in CURATED.items():
        items = []
        for name in names:
            rbxm = SOURCE / kind / f'{name}.rbxm'
            if not rbxm.is_file():
                print(f'  missing {kind}/{name}.rbxm')
                continue
            text = rbxm.read_text(encoding='utf-8', errors='replace')
            files = [f'{kind}/{name}.rbxm'] + URL.findall(text)
            for rel in files:
                src = SOURCE / rel
                if not src.is_file():
                    raise SystemExit(f'{rbxm.name}: referenced file missing: {rel}')
                dst = STAGE / rel
                dst.parent.mkdir(parents=True, exist_ok=True)
                if not dst.exists():
                    shutil.copy2(src, dst)
                    total += src.stat().st_size
            desc = SOURCE / kind / f'{name}_desc.txt'
            items.append({'id': name, 'url': f'rbxasset://../../../shareddata/charcustom/{kind}/{name}.rbxm',
                          'desc': desc.read_text(encoding='utf-8', errors='replace').strip()[:160] if desc.is_file() else ''})
        catalog[kind] = items
    (STAGE / 'avatar_catalog.json').write_text(json.dumps(catalog, indent=1), encoding='utf-8')
    print(f'avatar assets: {sum(len(v) for v in catalog.values())} items, {total / 1e6:.1f} MB staged at {STAGE}')
    return 0


# ---------------------------------------------------------------------------------------------------------------------
# Full catalog (python stage_avatar_assets.py <dist>): every local charcustom item + classic faces/heads pack + Hat/Shirt/Pants/
# face Decal items found in the staged places. Files are fetched on demand by index.html into /shareddata/charcustom/<rel>
# (item "files", relative to <dist>/avatar/charcustom) and /shareddata/assets/<id> (item "assets", dist-relative paths), so
# nothing is preloaded. Thumbnails: work/wasm-client/avatar-thumbs/<kind>/<id>.png (render_avatar_thumbs.cjs) are published
# to <dist>/avatar-thumbs. Ids no local file holds: work/wasm-client/avatar-missing-ids.txt.
import hashlib
import zlib

WORK = ROOT / 'work/wasm-client'
PACK = WORK / 'asset-packs/roblox-classic-faces'
BRICKCOLOR_SRC = HERE.parent / 'layout/client/app/v8datamodel/BrickColor.cpp'
THUMBS = WORK / 'avatar-thumbs'
PLACE_DIRS = [WORK / 'browser-build/maps', WORK / 'browser-build/games']
ASSET_DIRS = [WORK / 'asset-cache', WORK / 'browser-build/assets', WORK / 'clothing-cache/tex']
HDR = ('<roblox xmlns:xmime="http://www.w3.org/2005/05/xmlmime" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" '
       'xsi:noNamespaceSchemaLocation="http://www.roblox.com/roblox.xsd" version="4">\n<External>null</External>\n<External>nil</External>\n')
ID_RE = re.compile(r'(?:asset/?\?(?:version=\d+&(?:amp;)?)?id=|shareddata/assets/|rbxassetid://)(\d+)', re.I)
CONTENT = re.compile(rb'<Content name="(\w+)">\s*<url>([^<]*)</url>')
ASSET_URL = 'rbxasset://../../../shareddata/assets/'


def camel(s):
    return re.sub(r'([a-z])([A-Z0-9])', r'\1 \2', s).replace('_', ' ').strip()


def find_asset(i, dist):
    for d in [dist / 'assets'] + ASSET_DIRS:
        f = d / str(i)
        if f.is_file():
            return f
    return None


MAX_ASSET_ID = 102_500_000   # ~ end of 2012 (Firefighter Hat 106.8M is Feb 2013)


TAGS = re.compile(rb'<Item\b|</Item>')


def sub_end(b, start):
    depth = 0
    for m in TAGS.finditer(b, start):   # pos= : no copy of the place per item
        depth += 1 if m.group(0) == b'<Item' else -1
        if depth == 0:
            return m.end()
    return -1


def scan_places():
    """-> {kind: {key: item-dict}} from every .rbxl; cached per file size/mtime."""
    cache_f = WORK / 'avatar-place-cache.json'
    cache = json.loads(cache_f.read_text('utf-8')) if cache_f.is_file() else {}
    out = {}
    for root in PLACE_DIRS:
        for d, _, fs in os.walk(root):
            for f in fs:
                if not f.endswith('.rbxl'):
                    continue
                p = Path(d) / f
                st = p.stat()
                key = f'{p.relative_to(WORK).as_posix()}|{st.st_size}|{int(st.st_mtime)}'
                if key not in cache:
                    cache[key] = scan_file(p.read_bytes(), p.stem)
                for it in cache[key]:
                    out.setdefault(it['kind'], {}).setdefault(it['key'], it)
    cache_f.write_text(json.dumps(cache), 'utf-8')
    return out


def prop(sub, name):
    m = re.search(rb'<string name="' + name + rb'">([^<]*)</string>', sub)
    return m.group(1).decode('latin1').strip() if m else ''


def scan_file(b, label):
    items = []
    for m in re.finditer(rb'<Item class="(Hat|Shirt|Pants|ShirtGraphic|Decal)"', b):
        cls = m.group(1).decode()
        e = sub_end(b, m.start())
        if e < 0:
            continue
        sub = b[m.start():e]
        name = prop(sub, b'Name')
        urls = [(k.decode(), u.decode('latin1')) for k, u in CONTENT.findall(sub)]
        if cls == 'Hat':
            for sm in list(re.finditer(rb'<Item class="(?:Local)?Script"', sub))[::-1]:   # a Hat is geometry only
                se = sub_end(sub, sm.start())
                if se > 0:
                    sub = sub[:sm.start()] + sub[se:]
            ids = [i for k, u in urls if k in ('MeshId', 'TextureId', 'BaseTextureId', 'OverlayTextureId') for i in ID_RE.findall(u)]
            if not any(k == 'MeshId' for k, _ in urls) or not ids:
                continue
            bad = [u for k, u in urls if u and not ID_RE.search(u) and not u.startswith(('rbxasset://fonts', 'rbxasset://textures'))]
            if bad:
                continue
            key = '|'.join(sorted(set(ids)))
            xml = sub.decode('utf-8', 'replace')
            xml = re.sub(r'<url>[^<]*?(?:asset/?\?(?:version=\d+&(?:amp;)?)?id=|shareddata/assets/|rbxassetid://)(\d+)</url>', lambda mm: '<url>' + ASSET_URL + mm.group(1) + '</url>', xml, flags=re.I)
            items.append({'kind': 'hats', 'key': key, 'name': name if name and name != 'Hat' else 'Hat ' + ids[0], 'ids': sorted(set(ids)),
                          'xml': xml, 'from': label})
        elif cls in ('Shirt', 'Pants', 'ShirtGraphic'):
            want = {'Shirt': 'ShirtTemplate', 'Pants': 'PantsTemplate', 'ShirtGraphic': 'Graphic'}[cls]
            ids = [i for k, u in urls if k == want for i in ID_RE.findall(u)]
            if len(ids) != 1 or ids[0] == '0':
                continue
            kind = {'Shirt': 'shirts', 'Pants': 'pants', 'ShirtGraphic': 'tshirts'}[cls]
            nm = name if name and name not in ('Shirt', 'Pants', 'Shirt Graphic') else {'shirts': 'Shirt ', 'pants': 'Pants ', 'tshirts': 'T-Shirt '}[kind] + ids[0]
            xml = f'<Item class="{cls}" referent="RBX0"><Properties><string name="Name">{cls if cls != "ShirtGraphic" else "Shirt Graphic"}</string>' \
                  f'<Content name="{want}"><url>{ASSET_URL}{ids[0]}</url></Content></Properties></Item>'
            items.append({'kind': kind, 'key': ids[0], 'name': nm, 'ids': ids, 'xml': xml, 'from': label, 'img': True})
        elif cls == 'Decal' and name.lower() == 'face':
            ids = [i for k, u in urls if k == 'Texture' for i in ID_RE.findall(u)]
            if len(ids) != 1 or ids[0] == '0':
                continue
            xml = '<Item class="Decal" referent="RBX0"><Properties><token name="Face">5</token><string name="Name">face</string>' \
                  f'<Content name="Texture"><url>{ASSET_URL}{ids[0]}</url></Content></Properties></Item>'
            items.append({'kind': 'faces', 'key': ids[0], 'name': 'Face ' + ids[0], 'ids': ids, 'xml': xml, 'from': label, 'img': True})
    return items


def is_img(f):
    h = f.read_bytes()[:4]
    return h[:4] == b'\x89PNG' or h[:2] == b'\xff\xd8' or h[:3] == b'GIF'


# Novetus heads are later-era BlockMesh / CylinderMesh instances with Bevel, Bevel Roundness and Bulge. The 2008 engine has none
# of these (its SpecialMesh only knows Head/Sphere/Cylinder/Brick/FileMesh), so each such head is baked into a FileMesh (version
# 1.00 text, positions x2 because the reader halves them) that 2008 loads as SpecialMesh MeshType 5, and the 3D preview draws the
# same file. Shapes are approximations tuned against the Novetus head thumbnails: BlockMesh = box with every edge chamfered by Bevel;
# CylinderMesh = Y-axis cylinder (diameter min(x, z)), rims chamfered (Roundness 0) or filleted (1) by Bevel, sides bowed by Bulge.
def _subdivide(tris, lim):
    """Split triangles until no edge is longer than lim studs (the face decal UVs are per vertex)."""
    out = []
    while tris:
        t = tris.pop()
        (p0, n0), (p1, n1), (p2, n2) = t
        d = [sum((a - b) ** 2 for a, b in zip(t[i][0], t[(i + 1) % 3][0])) for i in range(3)]
        k = max(range(3), key=lambda i: d[i])
        if d[k] <= lim * lim:
            out.append(t)
            continue
        a, b, c = t[k], t[(k + 1) % 3], t[(k + 2) % 3]
        mn = [(x + y) / 2 for x, y in zip(a[1], b[1])]
        ln = sum(x * x for x in mn) ** 0.5 or 1
        m = ([(x + y) / 2 for x, y in zip(a[0], b[0])], [x / ln for x in mn])
        tris += [(a, m, c), (m, b, c)]
    return out


def head_mesh_text(cls, scale, bevel, roundness, bulge):
    sx, sy, sz = (2 * scale[0], scale[1], scale[2])   # Head part 2x1x1 times the mesh Scale
    tris = []   # ((p, n), (p, n), (p, n)), counter-clockwise seen from outside (as the Novetus meshes are)
    if cls == 'BlockMesh':
        h = [sx / 2, sy / 2, sz / 2]
        b = max(0.0, min(bevel, *h))
        e = [x - b for x in h]
        corners = []
        for s in [(i, j, k) for i in (-1, 1) for j in (-1, 1) for k in (-1, 1)]:
            pts = []
            for ax in range(3):   # on the axis-ax face of this corner
                pts.append([s[i] * (h[i] if i == ax else e[i]) for i in range(3)])
            corners.append((s, pts))
        quads = []
        for ax in range(3):   # the 6 faces
            u, w = (ax + 1) % 3, (ax + 2) % 3
            for sg in (-1, 1):
                q = []
                for su, sw in ((-1, -1), (1, -1), (1, 1), (-1, 1)):
                    p = [0.0] * 3; p[ax] = sg * h[ax]; p[u] = su * e[u]; p[w] = sw * e[w]; q.append(p)
                quads.append(q)
        if b > 1e-6:
            for a1 in range(3):   # the 12 edges (between face a1 and face a2, running along axis k)
                for a2 in range(a1 + 1, 3):
                    k = 3 - a1 - a2
                    for s1 in (-1, 1):
                        for s2 in (-1, 1):
                            q = []
                            for sk, onA in ((-1, True), (1, True), (1, False), (-1, False)):
                                p = [0.0] * 3; p[k] = sk * e[k]
                                p[a1] = s1 * (h[a1] if onA else e[a1]); p[a2] = s2 * (e[a2] if onA else h[a2]); q.append(p)
                            quads.append(q)
            for _, pts in corners:
                quads.append(pts)
        for q in quads:
            for tri in [q[:3]] + ([[q[0], q[2], q[3]]] if len(q) == 4 else []):
                u = [tri[1][i] - tri[0][i] for i in range(3)]; w = [tri[2][i] - tri[0][i] for i in range(3)]
                n = [u[1] * w[2] - u[2] * w[1], u[2] * w[0] - u[0] * w[2], u[0] * w[1] - u[1] * w[0]]
                ln = sum(x * x for x in n) ** 0.5
                if ln < 1e-9:
                    continue
                n = [x / ln for x in n]
                c = [sum(p[i] for p in tri) / 3 for i in range(3)]
                if sum(n[i] * c[i] for i in range(3)) < 0:   # convex: outward = away from the centre
                    tri = [tri[0], tri[2], tri[1]]; n = [-x for x in n]
                tris.append(tuple((p, n) for p in tri))
        tris = _subdivide(tris, 0.25)   # big flat faces: enough vertices for the face decal
    else:   # CylinderMesh: revolve a (radius, y) profile around Y
        import math
        R, hy = min(sx, sz) / 2, sy / 2
        b = max(0.0, min(bevel, R, hy))
        rs = lambda y: R * (1 - 0.3 * bulge * (y / hy) ** 2)
        ns = 8 if bulge else 1
        side = [(rs(y), y) for y in (-hy + b + (2 * hy - 2 * b) * i / ns for i in range(ns + 1))]
        def rim(top):
            yb, ye = (hy - b, hy) if top else (-hy + b, -hy)
            rc = max(0.0, rs(ye) - b)
            pts, nr = [], 6 if roundness else 1
            for i in range(1, nr + 1):
                a = i / nr * math.pi / 2
                ch = (rs(yb) + (rc - rs(yb)) * i / nr, yb + (ye - yb) * i / nr)
                rd = (rc + (rs(yb) - rc) * math.cos(a), yb + (ye - yb) * math.sin(a))
                pts.append(tuple(c + (d - c) * roundness for c, d in zip(ch, rd)))
            return pts
        prof = [(0.0, -hy)] + rim(False)[::-1][1:] + side + rim(True) + [(0.0, hy)]
        prof = [p for i, p in enumerate(prof) if i == 0 or abs(p[0] - prof[i - 1][0]) + abs(p[1] - prof[i - 1][1]) > 1e-6]
        segn = []
        for (r0, y0), (r1, y1) in zip(prof, prof[1:]):   # outward normal of each profile segment (going up: (dy, -dr))
            dr, dy = r1 - r0, y1 - y0; ln = math.hypot(dr, dy); segn.append((dy / ln, -dr / ln))
        def vn(i, j):   # normal at profile point i for segment j: smooth with the neighbour unless the crease is sharp (> 35 deg)
            o = j - 1 if i == j else j + 1
            if 0 <= o < len(segn) and segn[o][0] * segn[j][0] + segn[o][1] * segn[j][1] > math.cos(math.radians(35)):
                n = (segn[o][0] + segn[j][0], segn[o][1] + segn[j][1]); ln = math.hypot(*n); return (n[0] / ln, n[1] / ln)
            return segn[j]
        S = 32
        for j in range(len(prof) - 1):
            (r0, y0), (r1, y1) = prof[j], prof[j + 1]
            n0, n1 = vn(j, j), vn(j + 1, j)
            for s in range(S):
                a0, a1 = 2 * math.pi * s / S, 2 * math.pi * (s + 1) / S
                P = lambda r, y, a: [math.sin(a) * r, y, math.cos(a) * r]
                N = lambda n, a: [math.sin(a) * n[0], n[1], math.cos(a) * n[0]]
                v00, v01 = (P(r0, y0, a0), N(n0, a0)), (P(r0, y0, a1), N(n0, a1))
                v10, v11 = (P(r1, y1, a0), N(n1, a0)), (P(r1, y1, a1), N(n1, a1))
                if r0 > 1e-6:
                    tris.append((v00, v01, v11))
                if r1 > 1e-6:
                    tris.append((v00, v11, v10))
        # revolve winding: (a0 -> a1) runs +X from +Z, i.e. counter-clockwise seen from +Y; check one triangle and flip all if inward
        (p0, n0), (p1, _), (p2, _) = tris[len(tris) // 2]
        u = [p1[i] - p0[i] for i in range(3)]; w = [p2[i] - p0[i] for i in range(3)]
        c = [u[1] * w[2] - u[2] * w[1], u[2] * w[0] - u[0] * w[2], u[0] * w[1] - u[1] * w[0]]
        if sum(c[i] * n0[i] for i in range(3)) < 0:
            tris = [(t[0], t[2], t[1]) for t in tris]
    f = lambda v: '[' + ','.join('%.5g' % x for x in v) + ']'
    body = ''.join(f([2 * x for x in p]) + f(n) + '[0,0,0]' for t in tris for p, n in t)
    return f'version 1.00\n{len(tris)}\n{body}'


DATES = WORK / 'novetus-dates.json'
FACE_CACHE = WORK / 'face-warp-cache'
# The 2008 head (HeadMesh decal, ViewNewHeadMesh.cpp CylinderTransform) shows a face texture only on the straight band of the head
# cylinder: u 0..1 over +-45 deg around the front, v 0.305 (top) .. 0.605 (bottom). Measured in-game with a u/v gradient texture
# (the LevelBuilder::buildFace template that sets the initial tex coordinates is not recovered; 0.305 = CylinderTransform's
# factor / 2 for the 1.25-stud head). Later faces were drawn for the 2010+ head, where the texture spans the whole head front.
FACE_V0, FACE_V1 = 0.305, 0.605


def warp_face(src):
    """Staged copy of a face texture squeezed into the band the 2008 head shows, so the whole face appears at classic size and
    place; None when the face already fits the band (faces drawn for 2008, like the default face.png at v 0.30..0.64)."""
    import hashlib
    from PIL import Image
    data = src.read_bytes()
    cached = FACE_CACHE / (hashlib.md5(data + b'warp2').hexdigest() + '.png')
    if cached.is_file():
        return cached if cached.stat().st_size else None
    FACE_CACHE.mkdir(parents=True, exist_ok=True)
    im = Image.open(src).convert('RGBA')
    w, h = im.size
    bb = im.getchannel('A').point(lambda a: 255 if a > 16 else 0).getbbox()
    top, bot = (bb[1] / h, bb[3] / h) if bb else (0.0, 1.0)
    if top >= 0.29 and bot <= 0.62:
        cached.write_bytes(b'')   # fits: keep the original
        return None
    # 2010+ head: v 1.0 = the 1.25-stud head height; 2008 band: 0.3 v = 0.625 studs. s = 0.6 keeps the face's physical size; shrink
    # further only when the content would not fit. The texture centre (v 0.5) stays at the head centre (the band centre).
    s = min(0.6, (FACE_V1 - FACE_V0) / (2 * max(0.5 - top, bot - 0.5, 1e-3)))
    c = (FACE_V0 + FACE_V1) / 2
    lo, hi = 0.5 - (c - FACE_V0) / s, 0.5 + (FACE_V1 - c) / s   # source rows that land on the band
    band = im.crop((0, round(lo * h), w, round(hi * h))).resize((w, round((FACE_V1 - FACE_V0) * h)), Image.LANCZOS)
    out = Image.new('RGBA', (w, h), (0, 0, 0, 0))
    out.paste(band, (0, round(FACE_V0 * h)))
    out.save(cached)
    return cached


def date_novetus():
    """Date the Novetus hats/heads/faces (they carry no asset id) into work/wasm-client/novetus-dates.json, read by publish():
    1. a referenced mesh/texture is byte-identical to a cached Roblox asset (ASSET_DIRS, named by id): that id dates it;
    2. else the Roblox catalog (creator Roblox, off-sale included) has an item of the same name (letters/digits compared), or exactly
       one item whose name starts with it: its creation date. Anything else stays undated (kept)."""
    import hashlib, time, urllib.parse, urllib.request
    old = json.loads(DATES.read_text('utf-8')) if DATES.is_file() else {}
    by_hash = {}
    for d in ASSET_DIRS:
        for f in (d.iterdir() if d.is_dir() else []):
            if f.is_file() and f.name.isdigit():
                by_hash.setdefault(hashlib.md5(f.read_bytes()).hexdigest(), int(f.name))
    norm = lambda x: re.sub(r'[^a-z0-9]', '', x.lower())

    def get(url):
        for i in range(5):
            try:
                with urllib.request.urlopen(urllib.request.Request(url, headers={'User-Agent': 'Mozilla/5.0'}), timeout=20) as r:
                    return json.loads(r.read())
            except Exception as e:   # 429: back off
                time.sleep(2 + 4 * i)
        return None
    out = {}
    for kind in ('hats', 'heads', 'faces'):
        for rbxm in sorted((SOURCE / kind).glob('*.rbxm')):
            key = f'{kind}/{rbxm.stem}'
            text = rbxm.read_text(encoding='utf-8', errors='replace')
            ids = [by_hash.get(hashlib.md5((SOURCE / f).read_bytes()).hexdigest()) for f in URL.findall(text) if (SOURCE / f).is_file()]
            ids = [i for i in ids if i]
            if ids:
                out[key] = {'how': 'bytes', 'id': max(ids)}
                continue
            if key in old and old[key].get('how') != 'bytes':
                out[key] = old[key]
                continue
            nm = prop(text.encode('latin1', 'replace'), b'Name') or ''
            names = {norm(camel(rbxm.stem))} | ({norm(nm)} if len(nm) > 3 and nm.lower() not in ('hat', 'face', 'mesh', 'handle') else set())
            q = urllib.parse.quote(camel(rbxm.stem))
            d = get(f'https://catalog.roblox.com/v1/search/items/details?Keyword={q}&CreatorName=Roblox&CreatorType=1&IncludeNotForSale=true&Limit=30')
            time.sleep(0.4)
            if d is None:
                continue
            rows = [r for r in d.get('data', []) if r.get('itemCreatedUtc')]
            hit = [r for r in rows if norm(r['name']) in names]
            how = 'name'
            if not hit:
                hit = [r for r in rows if any(norm(r['name']).startswith(n) for n in names if len(n) >= 6)]
                how = 'prefix'
                if len(hit) != 1:
                    hit = []
            if hit:
                r = min(hit, key=lambda r: r['itemCreatedUtc'])   # the original, not a later re-release
                out[key] = {'how': how, 'id': r['id'], 'name': r['name'], 'created': r['itemCreatedUtc'][:10]}
            else:
                out[key] = {'how': 'none'}
            print(key, out[key])
    DATES.write_text(json.dumps(out, indent=1, sort_keys=True), encoding='utf-8')
    return 0


# Owner picks (2026-12-08): keep these post-2012 hats; hide these items whatever their date.
OWNER_KEEP = {'hats/BlackIronBucket', 'hats/WorkclockHeadphones', 'hats/CampRoblox', 'hats/FirefighterHat', 'hats/StormtrooperHelmet'}
BROKEN = {'BiologyTextbook', 'GalaxyBall'}   # GalaxyBall carries a SelectionBox: a big purple wireframe box around whoever wears it   # the .rbxm is a bare SpecialMesh, not a Hat (GetObjects returns a mesh; nothing to wear)
OWNER_HIDE = {'ph100302996', 'pl_780fc1d8', 'NoHat', 'NoShirt', 'NoPants', 'NoTShirt'} | BROKEN   # iBot Head, AngryBirdsHeadphones, No Hat (owner 12-08)
# Hats: classic era up to the end of 2011 (owner 12-08); asset 70000000 was made 2012-01-14, 66000000 on 2011-11-19.
HAT_MAX_ASSET_ID = 68_500_000
# Shop (owner 12-08): every item costs PRICE Credits (serve.py /shop/buy) except these free ones (the guest look and a few classics).
PRICE = 10
FREE = {'shirts/GuestShirt', 'pants/ClassicBlackPants', 'faces/DefaultFace', 'faces/Smile', 'heads/DefaultHead',
        'hats/RedBaseballCap', 'hats/BlueBaseballCap', 'hats/Bucket', 'tshirts/IHasABucket'}


def item_newer(kind, x):
    """True when a catalog item's newest referenced asset id is past the era kept for its kind (OWNER_KEEP hats stay)."""
    if f'{kind}/{x["id"]}' in OWNER_KEEP:
        return False
    if kind == 'hats' and re.search(r'20(1[2-9]|2\d)', x['id'] + ' ' + x.get('name', '')):   # undated items named for a later year (2012Roblox Visor)
        return True
    newest = max((int(n) for n in re.findall(r'\d{4,}', x['id'] + ' ' + ' '.join(map(str, x.get('assets', []))))), default=0)
    return newest > (HAT_MAX_ASSET_ID if kind == 'hats' else MAX_ASSET_ID)


def shop_rules(cat):
    """Hide, date-filter and price a catalog dict in place (publish, and patching an already deployed catalog)."""
    for k, v in cat.items():
        if k == 'brickcolors' or not isinstance(v, list):
            continue
        cat[k] = [x for x in v if x['id'] not in OWNER_HIDE and not item_newer(k, x)]
        for x in cat[k]:
            x['price'] = 0 if f'{k}/{x["id"]}' in FREE else PRICE
    return cat


def novetus_newer(kind, stem, dates):
    """True when the dating above places a Novetus item after 2012."""
    # Name matches only count for hats, with a legacy asset id: the catalog search also returns 2022+ dynamic-head bundles (ids
    # < 1e7), 2023+ re-uploads (ids > 1e11) and unrelated items sharing a short face name ("Sad"), none of which date the original.
    # Prefix matches are too weak to hide anything.
    if f'{kind}/{stem}' in OWNER_KEEP:
        return False
    e = dates.get(f'{kind}/{stem}') or {}
    if e.get('how') == 'bytes':
        return e['id'] > (HAT_MAX_ASSET_ID if kind == 'hats' else MAX_ASSET_ID)
    return kind == 'hats' and e.get('how') == 'name' and 10 ** 7 < e['id'] < 10 ** 11 and e.get('created', '0') >= '2012'


def publish(dist):
    dist = Path(dist)
    out = dist / 'avatar'
    shutil.rmtree(out, ignore_errors=True)
    (out / 'charcustom').mkdir(parents=True, exist_ok=True)
    (out / 'assets').mkdir(exist_ok=True)
    cat = {k: [] for k in ('hats', 'shirts', 'pants', 'tshirts', 'faces', 'heads')}
    missing = {}

    def add_asset(i, kind, name):
        f = find_asset(i, dist)
        if not f:
            missing.setdefault(i, f'{kind} {name}')
            return None
        if f.parent == dist / 'assets':
            return f'assets/{i}'
        shutil.copy2(f, out / 'assets' / str(i))
        return f'avatar/assets/{i}'

    def put(kind, iid, xml, files=(), assets=(), name='', desc='', fh=None, **extra):
        # faces/heads (fh given): no rbxm. Player::loadCharacterAppearance only accepts CharacterAppearance/Accoutrement children
        # (setAppearanceParent 0048a690), so a face Decal / head mesh is applied by index.html through Lua (Head.face.Texture, Head.Mesh).
        th = THUMBS / kind / f'{iid}.png'
        if fh is None:
            rel = f'{kind}/{iid}.rbxm'
            dst = out / 'charcustom' / rel
            dst.parent.mkdir(parents=True, exist_ok=True)
            # Novetus .rbxm files that start with a BOM and <?xml?> declaration are already whole documents: strip the prolog
            # so the check below does not wrap them in a second <roblox> root (the 2008 parser stops with "tag expected").
            xml = re.sub(r'^﻿?\s*<\?xml[^>]*\?>\s*', '', xml)
            dst.write_text(xml if xml.lstrip().startswith('<roblox') else HDR + xml + '\n</roblox>\n', encoding='utf-8')
            it = {'id': iid, 'name': name, 'url': f'rbxasset://../../../shareddata/charcustom/{rel}', 'desc': desc,
                  'files': [rel, *files], 'assets': list(assets), **extra}
        else:
            if kind == 'faces':   # pre-distort for the 2008 head (warp_face); the original stays for anything that reads it
                t = fh['tex']
                src = out / 'charcustom' / t[len(CC):] if t.startswith(CC) else next((dist / a for a in assets if a.split('/')[-1] == t.split('/')[-1]), None)
                wf = warp_face(src) if src and src.is_file() and is_img(src) else None
                if wf:
                    rel = f'faces-gen/{iid}.png'
                    (out / 'charcustom/faces-gen').mkdir(parents=True, exist_ok=True)
                    shutil.copy2(wf, out / 'charcustom' / rel)
                    files, fh = [*files, rel], {**fh, 'tex': CC + rel, 'warped': 1}
            if kind == 'heads':   # 2008 Lua cannot set a Content property (MeshId) from a string: the head mesh ships as its own
                sp = fh['mesh']   # rbxm, which index.html loads with game:GetObjects (no Offset: 2008 SpecialMesh has none)
                rel = f'heads/gen/{iid}.rbxm'
                (out / 'charcustom/heads/gen').mkdir(parents=True, exist_ok=True)
                cont = ''.join(f'<Content name="{n}"><url>{sp[k]}</url></Content>' for k, n in (('mid', 'MeshId'), ('tid', 'TextureId')) if sp.get(k))
                x, y, z = sp.get('scale', [1, 1, 1])
                (out / 'charcustom' / rel).write_text(HDR + f'<Item class="SpecialMesh" referent="RBX0"><Properties><token name="MeshType">{sp["mt"]}</token>'
                                                      f'{cont}<string name="Name">Mesh</string><Vector3 name="Scale"><X>{x}</X><Y>{y}</Y><Z>{z}</Z></Vector3>'
                                                      '</Properties></Item>\n</roblox>\n', encoding='utf-8')
                files = [*files, rel]
                sp['rbxm'] = CC + rel
            it = {'id': iid, 'name': name, 'url': f'{kind[:-1]}:{iid}', 'desc': desc, 'files': list(files), 'assets': list(assets), **fh, **extra}
        if th.is_file():
            (dist / 'avatar-thumbs' / kind).mkdir(parents=True, exist_ok=True)
            shutil.copy2(th, dist / 'avatar-thumbs' / kind / f'{iid}.png')
            it['thumb'] = f'avatar-thumbs/{kind}/{iid}.png?v={int(th.stat().st_mtime)}'   # re-rendered thumbs bypass the browser cache
        cat[kind].append(it)

    CC = 'rbxasset://../../../shareddata/charcustom/'

    def vec(text, nm):
        m = re.search(r'<Vector3 name="' + nm + r'">\s*<X>([^<]*)</X>\s*<Y>([^<]*)</Y>\s*<Z>([^<]*)</Z>', text)
        return [float(m.group(i)) for i in (1, 2, 3)] if m else None

    def head_spec(text):
        """Mesh properties of a Novetus head .rbxm -> the dict index.html turns into Head.Mesh."""
        sp = {'cls': re.search(r'<Item class="(\w+)"', text).group(1)}
        mt = re.search(r'name="MeshType">(\d+)<', text)
        sp['mt'] = int(mt.group(1)) if mt else 0
        for key, nm in (('mid', 'MeshId'), ('tid', 'TextureId')):
            m = re.search(r'name="' + nm + r'"><url>([^<]+)</url>', text)
            if m:
                sp[key] = URL.sub(lambda mm: CC + mm.group(1), m.group(1))
        for key, nm in (('scale', 'Scale'), ('off', 'Offset')):
            if vec(text, nm):
                sp[key] = vec(text, nm)
        return sp

    # 1. Novetus charcustom (all kinds)
    seen_urls = set()
    dates = json.loads(DATES.read_text('utf-8')) if DATES.is_file() else {}   # python stage_avatar_assets.py --date-novetus
    hidden = []
    if SOURCE.is_dir():
        for kind in ('hats', 'shirts', 'pants', 'tshirts', 'faces', 'heads'):
            for rbxm in sorted((SOURCE / kind).glob('*.rbxm')):
                if novetus_newer(kind, rbxm.stem, dates):   # classic era only, as MAX_ASSET_ID below
                    hidden.append(f'{kind}/{rbxm.stem}')
                    continue
                text = repair_rbxm(rbxm.read_text(encoding='utf-8', errors='replace'))
                files = URL.findall(text)
                if any(not (SOURCE / f).is_file() for f in files):
                    print(f'  skip {kind}/{rbxm.name}: referenced file missing')
                    continue
                for f in files:
                    d = out / 'charcustom' / f
                    d.parent.mkdir(parents=True, exist_ok=True)
                    stage_copy(SOURCE / f, d)
                desc = SOURCE / kind / f'{rbxm.stem}_desc.txt'
                nm = prop(text.encode('latin1', 'replace'), b'Name')
                nm = nm if nm and nm.lower() not in ('hat', 'shirt', 'pants', 'face', 'mesh', 'shirt graphic') and len(nm) > 2 and ' ' not in rbxm.stem else camel(rbxm.stem)
                dsc = desc.read_text(encoding='utf-8', errors='replace').strip()[:160] if desc.is_file() else ''
                fh = None
                if kind == 'faces':
                    tm = re.search(r'<url>\s*([^<\s]+)\s*</url>', text)
                    if not tm:
                        print(f'  skip faces/{rbxm.name}: no texture url')
                        continue
                    fh = {'tex': URL.sub(lambda mm: CC + mm.group(1), tm.group(1))}
                elif kind == 'heads':
                    sp = head_spec(text)
                    if sp['cls'] in ('BlockMesh', 'CylinderMesh'):   # bake to a FileMesh (see head_mesh_text)
                        fl = lambda nm: float((re.search(r'name="' + nm + r'">([^<]*)<', text) or [0, 0])[1])
                        rel = f'heads/gen/{rbxm.stem}.mesh'
                        (out / 'charcustom/heads/gen').mkdir(parents=True, exist_ok=True)
                        (out / 'charcustom' / rel).write_text(head_mesh_text(sp['cls'], sp.get('scale', [1, 1, 1]), fl('Bevel'),
                                                                            fl('Bevel Roundness'), fl('Bulge')), encoding='ascii')
                        files = files + [rel]
                        sp = {'cls': 'SpecialMesh', 'mt': 5, 'mid': CC + rel, 'scale': [1, 1, 1], 'off': sp.get('off', [0, 0, 0]), 'face': 1,
                              'from': sp['cls']}
                    fh = {'mesh': sp}
                put(kind, rbxm.stem, text, files=files, name=nm, desc=dsc, fh=fh, src='novetus')
    # 2. classic faces / heads pack (data only)
    def pack_json(n):
        f = PACK / n
        return sorted(json.loads(f.read_text('utf-8')), key=lambda e: -e.get('favoriteCount', 0)) if f.is_file() else []
    for e in pack_json('classic-faces.json'):
        src = PACK / 'classic-faces' / f"{e['id']}.png"
        if not src.is_file():
            continue
        rel = f"faces-pack/{e['id']}.png"
        (out / 'charcustom/faces-pack').mkdir(exist_ok=True)
        shutil.copy2(src, out / 'charcustom' / rel)
        put('faces', f"pf{e['id']}", '', files=[rel], name=e['name'].strip() or f"Face {e['id']}", desc=(e.get('description') or '')[:160],
            fh={'tex': CC + rel}, src='classic-faces', fav=e.get('favoriteCount', 0))
    skipped_heads = 0
    for e in pack_json('classic-heads.json'):
        mesh = PACK / 'classic-heads' / f"{e['id']}.mesh"
        if not mesh.is_file():
            continue
        if not mesh.read_bytes()[:12].startswith(b'version 1.'):   # the 2008 FileMesh reader only knows version 1.xx
            skipped_heads += 1
            continue
        files = [f"heads-pack/{e['id']}.mesh"]
        (out / 'charcustom/heads-pack').mkdir(exist_ok=True)
        shutil.copy2(mesh, out / 'charcustom' / files[0])
        tex = (PACK / 'classic-heads' / f"{e['id']}.png").is_file()
        if tex:
            files.append(f"heads-pack/{e['id']}.png")
            shutil.copy2(PACK / 'classic-heads' / f"{e['id']}.png", out / 'charcustom' / files[1])
        sp = {'cls': 'SpecialMesh', 'mt': 5, 'mid': CC + files[0]}
        if tex:
            sp['tid'] = CC + files[1]
        put('heads', f"ph{e['id']}", '', files=files, name=e['name'].strip(), desc=(e.get('description') or '')[:160], fh={'mesh': sp},
            src='classic-heads', fav=e.get('favoriteCount', 0))
    # 3. places
    places = scan_places()
    for kind, d in places.items():
        for key, it in sorted(d.items(), key=lambda kv: kv[1]['name'].lower()):
            assets, ok = [], True
            for i in it['ids']:
                a = add_asset(i, kind, it['name'])
                if a is None:
                    ok = False
                elif it.get('img') and not is_img(dist / a if a.startswith('assets') else dist / a):
                    ok = False   # not an image (an asset wrapper): cannot be a template
                else:
                    assets.append(a)
            if not ok:
                continue
            if kind == 'hats':   # the 2008 FileMesh reader only knows version 1.xx text meshes
                mid = re.search(r'name="MeshId"><url>[^<]*?(\d+)</url>', it['xml'])
                mf = find_asset(mid.group(1), dist) if mid else None
                if mf and not mf.read_bytes()[:10].startswith(b'version 1.'):
                    continue
            h = hashlib.md5(key.encode()).hexdigest()[:8]
            fh = {'tex': ASSET_URL + it['ids'][0]} if kind == 'faces' else None
            put(kind, 'pl_' + h, it['xml'], assets=assets, name=it['name'][:40], desc='from place ' + it['from'], fh=fh, src='place')
    # 3b. popular classic clothing from Roblox's public catalog (fetch_classic_clothing.py -> work/wasm-client/clothing-cache/items.json):
    # shirts / pants / t-shirts as Shirt / Pants / ShirtGraphic items whose template image is the staged asset. Names, descriptions and
    # popularity come from the API; templates already staged from a place are not added twice.
    cl = WORK / 'clothing-cache/items.json'
    have = {(k, a.split('/')[-1]) for k, v in cat.items() if isinstance(v, list) for x in v for a in x.get('assets', [])}
    added = 0
    for aid, e in sorted(json.loads(cl.read_text('utf-8')).items(), key=lambda kv: -((kv[1] or {}).get('fav') or 0)) if cl.is_file() else []:
        if not e or (e['kind'], e['tid']) in have or int(e['tid']) > 68_500_000:
            continue
        a = add_asset(e['tid'], e['kind'], e['name'])
        if a is None or not is_img(dist / a):
            continue
        cls, want = {'shirts': ('Shirt', 'ShirtTemplate'), 'pants': ('Pants', 'PantsTemplate'), 'tshirts': ('ShirtGraphic', 'Graphic')}[e['kind']]
        xml = f'<Item class="{cls}" referent="RBX0"><Properties><string name="Name">{cls if cls != "ShirtGraphic" else "Shirt Graphic"}</string>'               f'<Content name="{want}"><url>{ASSET_URL}{e["tid"]}</url></Content></Properties></Item>'
        put(e['kind'], 'cc_' + aid, xml, assets=[a], name=(re.sub(r'\s*\*[^*]*\*', '', e['name'] or '').strip() or e['kind'][:-1] + ' ' + aid)[:40], desc=(e.get('desc') or '')[:160],
            src='classic-catalog', fav=e.get('fav') or 0)
        added += 1
    print('classic catalog clothing added:', added)
    # Classic era only: hide items whose newest Roblox asset id is past ~end of 2012 (Novetus items carry no id and stay).
    for k, v in cat.items():
        cat[k] = [x for x in v if x['id'] not in OWNER_HIDE]
    __import__('fetch_avatar_names').rename(cat)   # placeholder names ("Shirt 11632822") -> real names (fetch_avatar_names.py cache)
    shop_rules(cat)
    # de-dupe same display name+kind from novetus vs place only by id; sort by name (faces by popularity)
    for k, v in cat.items():
        v.sort(key=(lambda x: -x.get('fav', 0) if x.get('src') == 'classic-faces' else 0) if k == 'faces' else (lambda x: x['name'].lower()))
    # the engine's own BrickColor list: BrickColor::BrickMap::BrickMap() (v8datamodel/BrickColor.cpp, 2008-06), palette = insertPaletteItem
    bc = BRICKCOLOR_SRC.read_text('utf-8', errors='replace') if BRICKCOLOR_SRC.is_file() else ''
    pal = set(int(x) for x in re.findall(r'insertPaletteItem\(lego_(\d+)\)', bc))
    cat['brickcolors'] = [{'n': int(n), 'name': nm, 'rgb': '#%02x%02x%02x' % (int(r), int(g), int(b)), 'palette': int(n) in pal}
                          for n, r, g, b, nm in re.findall(r'insert\(lego_(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*"([^"]*)"\)', bc)]
    (dist / 'avatar_catalog.json').write_text(json.dumps(cat), encoding='utf-8')
    (WORK / 'avatar-missing-ids.txt').write_text(
        '# asset ids referenced by place hats/shirts/pants/faces that no local file holds (fetch with fetch_assets.py)\n' +
        ''.join(f'{i}\t{w}\n' for i, w in sorted(missing.items(), key=lambda kv: int(kv[0]))), encoding='utf-8')
    print('avatar catalog:', {k: len(v) for k, v in cat.items()}, f'missing ids={len(missing)} unsupported heads={skipped_heads} novetus after 2012={len(hidden)}')
    return 0


def patch_deployed(dist):
    """Apply repair_rbxm / mesh_v1 / BROKEN to an already deployed <dist>/avatar (+ avatar_catalog.json) in place, without a full publish
    (the deployed catalog carries hand patches). Item files missing from avatar/charcustom (FloppyFish texture) are copied from SOURCE."""
    dist = Path(dist)
    cc = dist / 'avatar/charcustom'
    cat = json.loads((dist / 'avatar_catalog.json').read_text('utf-8'))
    n = {'rbxm': 0, 'mesh': 0, 'files': 0, 'hidden': 0}
    for kind, items in cat.items():
        if kind == 'brickcolors':
            continue
        for it in items:
            for rel in list(it.get('files', [])):
                f = cc / rel
                if rel.endswith('.rbxm') and f.is_file():
                    t = f.read_text(encoding='utf-8', errors='replace')
                    t2 = repair_rbxm(t)
                    if t2 != t:
                        f.write_text(t2, encoding='utf-8')
                        n['rbxm'] += 1
                    for r2 in URL.findall(t2):
                        if r2 not in it['files'] and (SOURCE / r2).is_file():
                            (cc / r2).parent.mkdir(parents=True, exist_ok=True)
                            stage_copy(SOURCE / r2, cc / r2)
                            it['files'].append(r2)
                            n['files'] += 1
                elif rel.endswith('.mesh') and f.is_file():
                    c = mesh_v1((SOURCE / rel).read_bytes() if (SOURCE / rel).is_file() else f.read_bytes())   # from the Novetus original when present
                    if c:
                        f.write_bytes(c)
                        n['mesh'] += 1
    for k, v in cat.items():
        if k != 'brickcolors':
            keep = [x for x in v if x['id'] not in BROKEN]
            n['hidden'] += len(v) - len(keep)
            cat[k] = keep
    (dist / 'avatar_catalog.json').write_text(json.dumps(cat), encoding='utf-8')
    print('patched deployed avatar:', n)
    return 0


def merge_clothing(scratch, dist):
    """Copy the 'classic-catalog' items of a fresh publish into scratch (python stage_avatar_assets.py <scratch>) over to an already
    deployed <dist> (its catalog carries hand patches a full publish would overwrite): item files, template assets, catalog entries."""
    scratch, dist = Path(scratch), Path(dist)
    new = json.loads((scratch / 'avatar_catalog.json').read_text('utf-8'))
    cat = json.loads((dist / 'avatar_catalog.json').read_text('utf-8'))
    n = 0
    for kind, items in new.items():
        if kind == 'brickcolors':
            continue
        have = {x['id'] for x in cat[kind]}
        for it in items:
            if it.get('src') != 'classic-catalog' or it['id'] in have:
                continue
            for rel in it['files']:
                (dist / 'avatar/charcustom' / rel).parent.mkdir(parents=True, exist_ok=True)
                shutil.copy2(scratch / 'avatar/charcustom' / rel, dist / 'avatar/charcustom' / rel)
            for a in it['assets']:
                if a.startswith('avatar/'):
                    (dist / a).parent.mkdir(parents=True, exist_ok=True)
                    shutil.copy2(scratch / a, dist / a)
            cat[kind].append(it)
            n += 1
    for k, v in cat.items():
        if k != 'brickcolors':
            v.sort(key=(lambda x: -x.get('fav', 0) if x.get('src') == 'classic-faces' else 0) if k == 'faces' else (lambda x: x['name'].lower()))
    shop_rules(cat)
    (dist / 'avatar_catalog.json').write_text(json.dumps(cat), encoding='utf-8')
    print('merged classic-catalog items:', n)
    return 0


if __name__ == '__main__':
    sys.exit(date_novetus() if sys.argv[1:] == ['--date-novetus'] else patch_deployed(sys.argv[2]) if sys.argv[1:2] == ['--patch-deployed'] else merge_clothing(sys.argv[2], sys.argv[3]) if sys.argv[1:2] == ['--merge-clothing'] else publish(sys.argv[1]) if len(sys.argv) > 1 else main())
