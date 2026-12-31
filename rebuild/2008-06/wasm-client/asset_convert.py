"""Turn a Roblox asset body into something the 2008 client can read.

The 2008 mesh reader only knows text meshes "version 1.00"; later ids are 1.01 text or 2.00 - 5.00 binary, and decal ids name an
XML/binary Decal item, not the picture. to_2008(data) returns:
  ('data', bytes)  serve these bytes (converted, unzipped, or unchanged)
  ('id', '123')    the asset only points at picture 123: serve that one
Self-check: python asset_convert.py [asset-cache dir]
"""
import gzip
import math
import re
import struct
import sys
from pathlib import Path

MAX_FACES = 30000   # the text form of a bigger mesh stalls the 2008 parser; it is left unconverted
PIC = re.compile(rb'(?:asset/?\?(?:[\w=]+&(?:amp;)?)*id=|rbxassetid://|shareddata/assets/)\s*(\d+)', re.I)
ITEM = re.compile(rb'<Item\s+class="(\w+)"', re.I)
POINTERS = (b'Decal', b'Texture')


def _text(tris):
    """tris: list of (pos, normal, u, v) with v measured like the binary formats (from the top)."""
    out = ['version 1.00\n%d\n' % (len(tris) // 3)]
    for p, n, u, v in tris:   # 1.00 positions are stored at twice their size
        out.append('[%.5g,%.5g,%.5g][%.4g,%.4g,%.4g][%.5g,%.5g,0]' % (p[0] * 2, p[1] * 2, p[2] * 2, n[0], n[1], n[2], u, 1 - v))
    return ''.join(out).encode('ascii')


def _mesh101(data):
    head, count, body = data.split(b'\n', 2)
    out = [b'version 1.00\n', count.strip(), b'\n']
    for i, m in enumerate(re.finditer(rb'\[([^\]]*)\]', body)):
        if i % 3 == 0:
            x, y, z = (float(q) * 2 for q in m.group(1).split(b','))
            out.append(b'[%.5g,%.5g,%.5g]' % (x, y, z))
        else:
            out.append(m.group(0))
    return b''.join(out)


def _mesh_binary(data):
    ver, body = data[8:12], data[data.index(b'\n') + 1:]
    lods, bones = None, 0
    if ver == b'2.00':
        head, vsize, _, nv, nf = struct.unpack_from('<HBBII', body)
    elif ver[:1] == b'3':
        head, vsize, _, _, nlod, nv, nf = struct.unpack_from('<HBBHHII', body)
    else:   # 4.00, 4.01, 5.00
        head, _, nv, nf, nlod, bones = struct.unpack_from('<HHIIHH', body)
        vsize = 40
    at = head + nv * vsize + (nv * 8 if bones else 0)
    if vsize < 36 or len(body) < at + nf * 12:
        raise ValueError('short mesh')
    first, last = 0, nf
    if ver != b'2.00' and nlod >= 2:   # level 0 is the full mesh
        lods = struct.unpack_from('<%dI' % nlod, body, at + nf * 12)
        if lods[0] < lods[1] <= nf:
            first, last = lods[0], lods[1]
    if last - first > MAX_FACES:
        raise ValueError('too many faces')
    verts = []
    for i in range(nv):
        f = struct.unpack_from('<8f', body, head + i * vsize)
        if not all(map(math.isfinite, f)):
            raise ValueError('bad vertex')
        verts.append((f[0:3], f[3:6], f[6], f[7]))
    idx = struct.unpack_from('<%dI' % ((last - first) * 3), body, at + first * 12)
    return _text([verts[i] for i in idx])


def _binary_items(data):
    """(class names, picture ids) of a binary model, from its chunks."""
    from convert_binary_place import chunks
    classes, ids = [], []
    for name, chunk in chunks(data):
        name = name if isinstance(name, bytes) else name.encode()
        if name.startswith(b'INST'):
            n = struct.unpack_from('<I', chunk, 4)[0]
            classes.append(bytes(chunk[8:8 + n]))
        elif name.startswith(b'PROP'):
            ids += PIC.findall(bytes(chunk))
    return classes, ids


def to_2008(data):
    try:
        if data[:2] == b'\x1f\x8b':
            data = gzip.decompress(data)
        if data[:8] == b'version ':
            if data[8:12] == b'1.01':
                return 'data', _mesh101(data)
            if data[8:9] in b'2345':
                return 'data', _mesh_binary(data)
        elif data[:8] == b'<roblox!':
            if len(data) < 20000:
                classes, ids = _binary_items(data)
                if classes and set(classes) <= set(POINTERS) and ids:
                    return 'id', ids[0].decode()
        elif data.lstrip()[:7] == b'<roblox' and len(data) < 20000:
            classes, ids = ITEM.findall(data), PIC.findall(data)
            if classes and set(classes) <= set(POINTERS) and ids:
                return 'id', ids[0].decode()
    except (ValueError, struct.error, IndexError, OSError, EOFError, ImportError):
        pass
    return 'data', data


def demo(cache):
    quad = struct.pack('<HBBII', 12, 36, 12, 3, 1) + b''.join(struct.pack('<9f', *p, 0, 1, 0, 0.25, 0.75, 0) for p in ((0, 0, 0), (1, 0, 0), (0, 0, 1))) + struct.pack('<3I', 0, 1, 2)
    kind, out = to_2008(b'version 2.00\n' + quad)
    assert out.startswith(b'version 1.00\n1\n[0,0,0][0,1,0][0.25,0.25,0][2,0,0]'), out[:90]
    assert to_2008(b'version 1.01\n1\n' + b'[1,2,3][0,1,0][0,0,0]' * 3)[1].startswith(b'version 1.00\n1\n[2,4,6][0,1,0][0,0,0]')
    assert to_2008(b'<roblox version="4"><Item class="Decal"><url>http://www.roblox.com/asset/?version=1&amp;id=77</url></Item></roblox>') == ('id', '77')
    assert to_2008(b'<roblox version="4"><Item class="Hat"><url>http://www.roblox.com/asset/?id=77</url></Item></roblox>')[0] == 'data'
    if cache:
        from collections import Counter
        n = Counter()
        for f in Path(cache).iterdir():
            if not f.is_file():
                continue
            d = f.read_bytes()
            k, o = to_2008(d)
            tag = 'zip ' if d[:2] == b'\x1f\x8b' else ''
            if d[:2] == b'\x1f\x8b':
                d = gzip.decompress(d)
            if d[:8] == b'version ':
                n[tag + d[:12].decode() + (' ok' if o[:12] == b'version 1.00' else ' LEFT')] += 1
            elif d.lstrip()[:7] == b'<roblox':
                n[tag + ('binary' if d[7:8] == b'!' else 'xml') + (' pointer' if k == 'id' else ' item')] += 1
        print(dict(n))
    print('ok')


if __name__ == '__main__':
    demo(sys.argv[1] if len(sys.argv) > 1 else None)
