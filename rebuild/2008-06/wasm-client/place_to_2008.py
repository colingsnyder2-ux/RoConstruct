"""Convert a newer Roblox place (binary or post-2008 XML) to the June 2008 XML dialect, in place.

Binary places (`<roblox!`) are first written as XML by Lune (roblox.deserializePlace / serializePlace). The newer XML is
then rewritten to what the 2008 SerializerV2 reads:
  Content/ContentId <uri>X</uri>     -> <Content name=..><url>X</url></Content> (empty -> <null></null>)
  Color3 <R><G><B> children          -> packed 0xFFRRGGBB integer (2008 form, e.g. ClearColor 4278190080)
  Color3uint8 "Color3uint8" (part)   -> <int name="BrickColor"> nearest 2008 BrickColor (palette read from
                                        native-classes/BrickColorMapPopulation.cpp)
  ProtectedString                    -> string;  int64 -> int
  property types 2008 has no reader for (Font, UDim2, Vector2, NumberSequence, ...) are dropped, so they keep defaults.
Usage: python place_to_2008.py FILE.rbxl [...]
"""
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
KEEP = {'string', 'bool', 'int', 'float', 'double', 'token', 'Vector3', 'CoordinateFrame', 'Ref', 'Content', 'Color3',
        'Vector2int16', 'Vector3int16', 'BinaryString'}
LUNE = '''local fs = require("@lune/fs") local roblox = require("@lune/roblox") local process = require("@lune/process")
for _, p in process.args do fs.writeFile(p, roblox.serializePlace(roblox.deserializePlace(fs.readFile(p)), true)) end'''


def palette():
    text = (ROOT / 'rebuild/2008-06/native-classes/BrickColorMapPopulation.cpp').read_text(encoding='utf-8')
    return [(int(n), int(r), int(g), int(b)) for n, r, g, b in
            re.findall(r'insert\(lego_(\d+),\s*(\d+),\s*(\d+),\s*(\d+),', text)]


def nearest(pal, rgb):
    r, g, b = (rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255
    return min(pal, key=lambda c: (c[1] - r) ** 2 + (c[2] - g) ** 2 + (c[3] - b) ** 2)[0]


def to_2008(xml, pal):
    def content(m):
        url = re.sub(r'^<!\[CDATA\[|\]\]>$', '', (m.group(2) or m.group(3) or '').strip()).strip()
        return f'<Content name="{m.group(1)}">' + (f'<url>{url}</url>' if url else '<null></null>') + '</Content>'
    xml = re.sub(r'<(?:Content|ContentId) name="([^"]+)">\s*(?:<uri>((?:<!\[CDATA\[.*?\]\]>|[^<])*)</uri>|<null>\s*</null>|<url>((?:<!\[CDATA\[.*?\]\]>|[^<])*)</url>)?\s*</(?:Content|ContentId)>',
                 content, xml, flags=re.S)
    xml = re.sub(r'<Color3 name="([^"]+)">\s*<R>([^<]+)</R>\s*<G>([^<]+)</G>\s*<B>([^<]+)</B>\s*</Color3>',
                 lambda m: '<Color3 name="%s">%d</Color3>' % (m.group(1), 0xFF000000 | sum(
                     max(0, min(255, round(float(v) * 255))) << s for v, s in zip(m.group(2, 3, 4), (16, 8, 0)))), xml)
    xml = re.sub(r'<Color3uint8 name="Color3uint8">(\d+)</Color3uint8>',
                 lambda m: '<int name="BrickColor">%d</int>' % nearest(pal, int(m.group(1))), xml)
    xml = re.sub(r'<(/?)ProtectedString\b', r'<\1string', xml)
    xml = re.sub(r'<(/?)int64\b', r'<\1int', xml)

    def drop(m):
        return m.group(0) if m.group(1) in KEEP else ''
    # Property elements directly inside <Properties> (one level; the kept types above never nest a same-named tag).
    xml = re.sub(r'<([A-Za-z0-9_]+) name="[^"]*"(?:\s*/>|>.*?</\1>)', drop, xml, flags=re.S)
    return xml


def main(paths):
    pal = palette()
    assert len(pal) > 60, 'BrickColor palette not found'
    binary = [p for p in paths if Path(p).read_bytes()[:8] == b'<roblox!']
    if binary:
        with tempfile.TemporaryDirectory() as tmp:
            script = Path(tmp) / 'to_xml.luau'
            script.write_text(LUNE, encoding='utf-8')
            subprocess.run(['lune', 'run', str(script), *binary], check=True)
    for p in paths:
        path = Path(p)
        path.write_text(to_2008(path.read_text(encoding='utf-8', errors='replace'), pal), encoding='utf-8')
        print('converted', path.name)


if __name__ == '__main__':
    if len(sys.argv) < 2:
        raise SystemExit(__doc__)
    main(sys.argv[1:])
