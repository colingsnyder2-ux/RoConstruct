"""FALLBACK for convert_binary_games.py (Lune stays primary; it cannot read newer property types such as Tags,
MaterialVariant, Color3uint8Internal, this parser skips unknown types). Convert a binary Roblox place ('<roblox!' header, chunks META/SSTR/INST/PROP/PRNT/END, LZ4 bodies) to the 2008 XML
dialect the June 2008 engine reads. Pure Python, no dependencies; the input is untrusted data (never executed).

Mapping (2008 forms as in the existing XML places / place_to_2008.py):
  string -> <string> (script Source -> <ProtectedString>, content-like names -> <Content><url>), bool, int, float, double,
  enum -> <token>, Vector3, CFrame -> <CoordinateFrame>, Ref -> <Ref>, Color3 -> packed 0xFFRRGGBB int,
  Color3uint8 "Color3uint8" -> <int name="BrickColor"> nearest 2008 BrickColor (palette from place_to_2008.palette()),
  BrickColor -> <int>, int64 -> <int>.  Types the 2008 serializer has no reader for (UDim/UDim2/Ray/Faces/Axis/Vector2/
  Rect/sequences/PhysicalProperties/...) are dropped and counted.
Usage: python convert_binary_place.py IN.rbxl OUT.rbxl      (prints a JSON summary: instances, dropped type counts)
"""
import json
import struct
import sys
from pathlib import Path
from xml.sax.saxutils import escape

sys.path.insert(0, str(Path(__file__).resolve().parent))
import place_to_2008 as p08

MAGIC = b'<roblox!\x89\xff\r\n\x1a\n'


def lz4_block(src, size):
    out = bytearray()
    i = 0
    n = len(src)
    while i < n:
        tok = src[i]; i += 1
        lit = tok >> 4
        if lit == 15:
            while True:
                b = src[i]; i += 1; lit += b
                if b != 255:
                    break
        out += src[i:i + lit]; i += lit
        if i >= n:
            break
        off = src[i] | (src[i + 1] << 8); i += 2
        ml = tok & 15
        if ml == 15:
            while True:
                b = src[i]; i += 1; ml += b
                if b != 255:
                    break
        ml += 4
        if off == 0 or off > len(out):
            raise ValueError('bad LZ4 offset')
        for _ in range(ml):   # overlapping copy
            out.append(out[-off])
    if len(out) != size:
        raise ValueError(f'LZ4 size {len(out)} != {size}')
    return bytes(out)


def zstd(blob):
    import subprocess
    r = subprocess.run(['node', '-e', "process.stdout.write(require('zlib').zstdDecompressSync(require('fs').readFileSync(0)))"],
                       input=blob, capture_output=True, timeout=120)
    if r.returncode:
        raise ValueError('zstd decode failed: ' + r.stderr.decode('latin1')[-120:])
    return r.stdout


def chunks(data):
    if not data.startswith(MAGIC):
        raise ValueError('not a binary place')
    _ver, nclass, ninst = struct.unpack_from('<Hii', data, 14)
    off = 32
    while off + 16 <= len(data):
        name = data[off:off + 4].decode('latin1').rstrip('\0 ')
        clen, ulen = struct.unpack_from('<II', data, off + 4)
        off += 16
        if clen == 0:
            body = data[off:off + ulen]; off += ulen
        elif data[off:off + 4] == bytes.fromhex('28b52ffd'):   # newer files: Zstandard chunks; Node's zlib (no new tool) decodes them
            body = zstd(data[off:off + clen]); off += clen
            if len(body) != ulen:
                raise ValueError('zstd size mismatch')
        else:
            body = lz4_block(data[off:off + clen], ulen); off += clen
        yield name, body
        if name == 'END':
            return


# ---- value decoders (n values of one type from `b` at `o`); every helper returns (list, new_offset)
def unil(b, o, n, width):   # `width`-byte big-endian values stored byte-plane by byte-plane
    out = [0] * n
    for k in range(width):
        for j in range(n):
            out[j] = (out[j] << 8) | b[o + k * n + j]
    return out, o + width * n


def unzig(v):
    return (v >> 1) ^ -(v & 1)


def ints(b, o, n):
    v, o = unil(b, o, n, 4)
    return [unzig(x) for x in v], o


def u32s(b, o, n):
    return unil(b, o, n, 4)


def floats(b, o, n):
    v, o = unil(b, o, n, 4)
    return [struct.unpack('<f', struct.pack('<I', ((x >> 1) | (x << 31)) & 0xFFFFFFFF))[0] for x in v], o


def refs(b, o, n):
    v, o = ints(b, o, n)
    acc = 0
    out = []
    for d in v:
        acc += d; out.append(acc)
    return out, o


# Axis-aligned rotation ids of the binary CFrame encoding (row-major R00..R22). Validated as the 24 proper rotations below.
ROT = {
    0x02: (1, 0, 0, 0, 1, 0, 0, 0, 1), 0x03: (1, 0, 0, 0, 0, -1, 0, 1, 0), 0x05: (1, 0, 0, 0, -1, 0, 0, 0, -1),
    0x06: (1, 0, 0, 0, 0, 1, 0, -1, 0), 0x07: (0, 1, 0, 1, 0, 0, 0, 0, -1), 0x09: (0, 0, 1, 1, 0, 0, 0, 1, 0),
    0x0A: (0, -1, 0, 1, 0, 0, 0, 0, 1), 0x0C: (0, 0, -1, 1, 0, 0, 0, -1, 0), 0x0D: (0, 1, 0, 0, 0, 1, 1, 0, 0),
    0x0E: (0, 0, -1, 0, 1, 0, 1, 0, 0), 0x10: (0, -1, 0, 0, 0, -1, 1, 0, 0), 0x11: (0, 0, 1, 0, -1, 0, 1, 0, 0),
    0x14: (-1, 0, 0, 0, 1, 0, 0, 0, -1), 0x15: (-1, 0, 0, 0, 0, 1, 0, 1, 0), 0x17: (-1, 0, 0, 0, -1, 0, 0, 0, 1),
    0x18: (-1, 0, 0, 0, 0, -1, 0, -1, 0), 0x19: (0, 1, 0, -1, 0, 0, 0, 0, 1), 0x1B: (0, 0, -1, -1, 0, 0, 0, 1, 0),
    0x1C: (0, -1, 0, -1, 0, 0, 0, 0, -1), 0x1E: (0, 0, 1, -1, 0, 0, 0, -1, 0), 0x1F: (0, 1, 0, 0, 0, -1, -1, 0, 0),
    0x20: (0, 0, 1, 0, 1, 0, -1, 0, 0), 0x22: (0, -1, 0, 0, 0, 1, -1, 0, 0), 0x23: (0, 0, -1, 0, -1, 0, -1, 0, 0),
}


def _check_rot():
    def det(m):
        a, b, c, d, e, f, g, h, i = m
        return a * (e * i - f * h) - b * (d * i - f * g) + c * (d * h - e * g)
    assert len(set(ROT.values())) == 24
    for m in ROT.values():
        assert det(m) == 1 and all(sum(m[r * 3 + k] * m[s * 3 + k] for k in range(3)) == (r == s) for r in range(3) for s in range(3))


_check_rot()

CONTENT_NAMES = ('Texture', 'MeshId', 'SoundId', 'Template', 'Skybox', 'Graphic', 'Image', 'LinkedSource')


def is_content(name):
    return any(k in name for k in CONTENT_NAMES)


def decode_prop(t, b, o, n):
    """-> (kind, values) or None for types the 2008 serializer has no reader for."""
    if t == 1:
        out = []
        for _ in range(n):
            ln = struct.unpack_from('<I', b, o)[0]; o += 4
            out.append(b[o:o + ln].decode('utf-8', 'replace')); o += ln
        return 'string', out
    if t == 2:
        return 'bool', [bool(x) for x in b[o:o + n]]
    if t == 3:
        return 'int', ints(b, o, n)[0]
    if t == 4:
        return 'float', floats(b, o, n)[0]
    if t == 5:
        return 'double', list(struct.unpack_from('<%dd' % n, b, o))
    if t == 11:
        return 'brickcolor', u32s(b, o, n)[0]
    if t == 12:
        r, o = floats(b, o, n); g, o = floats(b, o, n); bl, o = floats(b, o, n)
        return 'color3', list(zip(r, g, bl))
    if t == 14:
        x, o = floats(b, o, n); y, o = floats(b, o, n); z, o = floats(b, o, n)
        return 'vector3', list(zip(x, y, z))
    if t == 16:
        rots = []
        for _ in range(n):
            rid = b[o]; o += 1
            if rid == 0:
                rots.append(struct.unpack_from('<9f', b, o)); o += 36
            else:
                rots.append(ROT[rid])
        x, o = floats(b, o, n); y, o = floats(b, o, n); z, o = floats(b, o, n)
        return 'cframe', [(x[i], y[i], z[i], *rots[i]) for i in range(n)]
    if t == 18:
        return 'token', u32s(b, o, n)[0]
    if t == 19:
        return 'ref', refs(b, o, n)[0]
    if t == 26:
        r, g, bl = b[o:o + n], b[o + n:o + 2 * n], b[o + 2 * n:o + 3 * n]
        return 'c3u8', [(r[i] << 16) | (g[i] << 8) | bl[i] for i in range(n)]
    if t == 27:
        v, o = unil(b, o, n, 8)
        return 'int', [unzig(x) for x in v]
    return None


def fmt(f):
    return repr(float(f)) if f == f and abs(f) != float('inf') else '0'


def convert(data):
    pal = p08.palette()
    classes = {}     # class id -> (name, [referents])
    props = {}       # referent -> {name: (kind, value)}
    parent = {}
    order = []
    dropped = {}
    for name, body in chunks(data):
        if name == 'INST':
            cid, = struct.unpack_from('<I', body, 0)
            ln, = struct.unpack_from('<I', body, 4)
            cname = body[8:8 + ln].decode('latin1')
            o = 8 + ln + 1   # skip service flag
            cnt, = struct.unpack_from('<i', body, o); o += 4
            rf, _ = refs(body, o, cnt)
            classes[cid] = (cname, rf)
            for r in rf:
                props[r] = {}
                order.append(r)
        elif name == 'PROP':
            cid, = struct.unpack_from('<I', body, 0)
            ln, = struct.unpack_from('<I', body, 4)
            pname = body[8:8 + ln].decode('latin1')
            t = body[8 + ln]
            o = 9 + ln
            cname, rf = classes[cid]
            try:
                dec = decode_prop(t, body, o, len(rf))
            except (KeyError, struct.error, IndexError):
                dec = None
            if dec is None:
                dropped[f'{cname}.{pname}:type{t}'] = dropped.get(f'{cname}.{pname}:type{t}', 0) + 1
                continue
            for r, v in zip(rf, dec[1]):
                props[r][pname] = (dec[0], v)
        elif name == 'PRNT':
            cnt, = struct.unpack_from('<I', body, 1)
            ch, o = refs(body, 5, cnt)
            pa, o = refs(body, o, cnt)
            parent.update(zip(ch, pa))
    cls_of = {r: n for n, rf in classes.values() for r in rf}
    kids = {}
    for r in order:
        kids.setdefault(parent.get(r, -1), []).append(r)

    out = ['<roblox xmlns:xmime="http://www.w3.org/2005/05/xmlmime" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" '
           'xsi:noNamespaceSchemaLocation="http://www.roblox.com/roblox.xsd" version="4">', '\t<External>null</External>', '\t<External>nil</External>']

    def emit(r, depth):
        ind = '\t' * depth
        cname = cls_of[r]
        out.append(f'{ind}<Item class="{cname}" referent="RBX{r}">')
        out.append(f'{ind}\t<Properties>')
        pr = props[r]
        for pn, (kind, v) in sorted(pr.items()):
            q = f'{ind}\t\t'
            if kind == 'string':
                if pn == 'Source':
                    out.append(f'{q}<ProtectedString name="Source"><![CDATA[{v.replace("]]>", "]]]]><![CDATA[>")}]]></ProtectedString>')
                elif is_content(pn):
                    out.append(f'{q}<Content name="{pn}">' + (f'<url>{escape(v)}</url>' if v else '<null></null>') + '</Content>')
                else:
                    out.append(f'{q}<string name="{pn}">{escape(v)}</string>')
            elif kind == 'bool':
                out.append(f'{q}<bool name="{pn}">{"true" if v else "false"}</bool>')
            elif kind in ('int', 'brickcolor'):
                out.append(f'{q}<int name="{pn}">{v}</int>')
            elif kind in ('float', 'double'):
                out.append(f'{q}<{kind} name="{pn}">{fmt(v)}</{kind}>')
            elif kind == 'token':
                out.append(f'{q}<token name="{pn}">{v}</token>')
            elif kind == 'color3':
                packed = 0xFF000000 | sum(max(0, min(255, round(c * 255))) << s for c, s in zip(v, (16, 8, 0)))
                out.append(f'{q}<Color3 name="{pn}">{packed}</Color3>')
            elif kind == 'c3u8':
                if pn == 'Color3uint8':
                    out.append(f'{q}<int name="BrickColor">{p08.nearest(pal, v)}</int>')
            elif kind == 'vector3':
                out.append(f'{q}<Vector3 name="{pn}"><X>{fmt(v[0])}</X><Y>{fmt(v[1])}</Y><Z>{fmt(v[2])}</Z></Vector3>')
            elif kind == 'cframe':
                tags = ('X', 'Y', 'Z', 'R00', 'R01', 'R02', 'R10', 'R11', 'R12', 'R20', 'R21', 'R22')
                out.append(f'{q}<CoordinateFrame name="{pn}">' + ''.join(f'<{k}>{fmt(x)}</{k}>' for k, x in zip(tags, v)) + '</CoordinateFrame>')
            elif kind == 'ref':
                out.append(f'{q}<Ref name="{pn}">' + (f'RBX{v}' if v in cls_of else 'null') + '</Ref>')
        out.append(f'{ind}\t</Properties>')
        for c in kids.get(r, []):
            emit(c, depth + 1)
        out.append(f'{ind}</Item>')

    import sys as _s
    _s.setrecursionlimit(20000)
    for r in kids.get(-1, []):
        emit(r, 1)
    out.append('</roblox>')
    return '\n'.join(out) + '\n', {'instances': len(order), 'dropped': dropped}


def main(src, dst):
    xml, info = convert(Path(src).read_bytes())
    Path(dst).write_text(xml, encoding='utf-8')
    print(json.dumps(info))


if __name__ == '__main__':
    main(*sys.argv[1:3])
