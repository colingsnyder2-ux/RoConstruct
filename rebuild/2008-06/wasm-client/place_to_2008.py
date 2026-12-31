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


MODERN = {1: 0xF2F3F3, 2: 0xA1A5A2, 3: 0xF9E999, 5: 0xD7C59A, 6: 0xC2DAB8, 9: 0xE8BAC8, 11: 0x80BBDB, 12: 0xCB8442, 18: 0xCC8E69, 21: 0xC4281C, 22: 0xC470A0, 23: 0x0D69AC, 24: 0xF5CD30, 25: 0x624732, 26: 0x1B2A35, 27: 0x6D6E6C, 28: 0x287F47, 29: 0xA1C48C, 36: 0xF3CF9B, 37: 0x4B974B, 38: 0xA05F35, 39: 0xC1CADE, 40: 0xECECEC, 41: 0xCD544B, 42: 0xC1DFF0, 43: 0x7BB6E8, 44: 0xF7F18D, 45: 0xB4D2E4, 47: 0xD9856C, 48: 0x84B68D, 49: 0xF8F184, 50: 0xECE8DE, 100: 0xEEC4B6, 101: 0xDA867A, 102: 0x6E99CA, 103: 0xC7C1B7, 104: 0x6B327C, 105: 0xE29B40, 106: 0xDA8541, 107: 0x008F9C, 108: 0x685C43, 110: 0x435493, 111: 0xBFB7B1, 112: 0x6874AC, 113: 0xE5ADC8, 115: 0xC7D23C, 116: 0x55A5AF, 118: 0xB7D7D5, 119: 0xA4BD47, 120: 0xD9E4A7, 121: 0xE7AC58, 123: 0xD36F4C, 124: 0x923978, 125: 0xEAB892, 126: 0xA5A5CB, 127: 0xDCBC81, 128: 0xAE7A59, 131: 0x9CA3A8, 133: 0xD5733D, 134: 0xD8DD56, 135: 0x74869D, 136: 0x877C90, 137: 0xE09864, 138: 0x958A73, 140: 0x203A56, 141: 0x27462D, 143: 0xCFE2F7, 145: 0x7988A1, 146: 0x958EA3, 147: 0x938767, 148: 0x575857, 149: 0x161D32, 150: 0xABADAC, 151: 0x789082, 153: 0x957977, 154: 0x7B2E2F, 157: 0xFFF67B, 158: 0xE1A4C2, 168: 0x756C62, 176: 0x97695B, 178: 0xB48455, 179: 0x898788, 180: 0xD7A94B, 190: 0xF9D62E, 191: 0xE8AB2D, 192: 0x694028, 193: 0xCF6024, 194: 0xA3A2A5, 195: 0x4667A4, 196: 0x23478B, 198: 0x8E4285, 199: 0x635F62, 200: 0x828A5D, 208: 0xE5E4DF, 209: 0xB08E44, 210: 0x709578, 211: 0x79B5B5, 212: 0x9FC3E9, 213: 0x6C81B7, 216: 0x904C2A, 217: 0x7C5C46, 218: 0x96709F, 219: 0x6B629B, 220: 0xA7A9CE, 221: 0xCD6298, 222: 0xE4ADC8, 223: 0xDC9095, 224: 0xF0D5A0, 225: 0xEBB87F, 226: 0xFDEA8D, 232: 0x7DBBDD, 268: 0x342B75, 301: 0x506D54, 302: 0x5B5D69, 303: 0x0010B0, 304: 0x2C651D, 305: 0x527CAE, 306: 0x335882, 307: 0x102ADC, 308: 0x3D1585, 309: 0x348E40, 310: 0x5B9A4C, 311: 0x9FA1AC, 312: 0x592259, 313: 0x1F801D, 314: 0x9FADC0, 315: 0x0989CF, 316: 0x7B007B, 317: 0x7C9C6B, 318: 0x8AAB85, 319: 0xB9C4B1, 320: 0xCACBD1, 321: 0xA75E9B, 322: 0x7B2F7B, 323: 0x94BE81, 324: 0xA8BD99, 325: 0xDFDFDE, 327: 0x970000, 328: 0xB1E5A6, 329: 0x98C2DB, 330: 0xFF98DC, 331: 0xFF5959, 332: 0x750000, 333: 0xEFB838, 334: 0xF8D96D, 335: 0xE7E7EC, 336: 0xC7D4E4, 337: 0xFF9494, 338: 0xBE6862, 339: 0x562424, 340: 0xF1E7C7, 341: 0xFEF3BB, 342: 0xE0B2D0, 343: 0xD490BD, 344: 0x965555, 345: 0x8F4C2A, 346: 0xD3BE96, 347: 0xE2DCBC, 348: 0xEDEAEA, 349: 0xE9DADA, 350: 0x883E3E, 351: 0xBC9B5D, 352: 0xC7AC78, 353: 0xCABFA3, 354: 0xBBB3B2, 355: 0x6C584B, 356: 0xA0844F, 357: 0x958988, 358: 0xABA89E, 359: 0xAF9483, 360: 0x966766, 361: 0x564236, 362: 0x7E683F, 363: 0x69665C, 364: 0x5A4C42, 365: 0x6A3909, 1001: 0xF8F8F8, 1002: 0xCDCDCD, 1003: 0x111111, 1004: 0xFF0000, 1005: 0xFFB000, 1006: 0xB480FF, 1007: 0xA34B4B, 1008: 0xC1BE42, 1009: 0xFFFF00, 1010: 0x0000FF, 1011: 0x002060, 1012: 0x2154B9, 1013: 0x04AFEC, 1014: 0xAA5500, 1015: 0xAA00AA, 1016: 0xFF66CC, 1017: 0xFFAF00, 1018: 0x12EED4, 1019: 0x00FFFF, 1020: 0x00FF00, 1021: 0x3A7D15, 1022: 0x7F8E64, 1023: 0x8C5B9F, 1024: 0xAFDDFF, 1025: 0xFFC9C9, 1026: 0xB1A7FF, 1027: 0x9FF3E9, 1028: 0xCCFFCC, 1029: 0xFFFFCC, 1030: 0xFFCC99, 1031: 0x6225D1, 1032: 0xFF00BF}

# BrickColor-valued property names (2008 stores them as <int>).
BRICK_PROPS = {'BrickColor', 'TeamColor', 'HeadColor', 'TorsoColor', 'LeftArmColor', 'RightArmColor', 'LeftLegColor', 'RightLegColor'}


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
    # Color3uint8 on a part is its BrickColor; on other properties (ParticleEmitter.Color, ...) the
    # 2008 class expects a Color3, so keep the colour as the packed 0xFFRRGGBB 2008 form.
    xml = re.sub(r'<Color3uint8 name="([^"]+)">(\d+)</Color3uint8>',
                 lambda m: ('<int name="BrickColor">%d</int>' % nearest(pal, int(m.group(2)) & 0xFFFFFF)) if m.group(1) == 'Color3uint8'
                 else ('<Color3 name="%s">%d</Color3>' % (m.group(1), 0xFF000000 | (int(m.group(2)) & 0xFFFFFF))), xml)
    xml = re.sub(r'<(/?)ProtectedString\b', r'<\1string', xml)
    xml = re.sub(r'<(/?)int64\b', r'<\1int', xml)
    # BrickColor numbers added after 2008 (the modern 1000+ ids) have no 2008 entry and render
    # grey: map them to the nearest 2008 palette colour. Known numbers are left untouched.
    known = {c[0] for c in pal}
    remap = {}
    def brick(n):
        if n in known:
            return n
        if n not in remap:
            rgb = MODERN.get(n)
            remap[n] = n if rgb is None else nearest(pal, rgb)
        return remap[n]
    xml = re.sub(r'<BrickColor name="([^"]+)">(-?\d+)</BrickColor>', r'<int name="\1">\2</int>', xml)
    xml = re.sub(r'<int name="([^"]+)">(-?\d+)</int>',
                 lambda m: m.group(0) if m.group(1) not in BRICK_PROPS else '<int name="%s">%d</int>' % (m.group(1), brick(int(m.group(2)))), xml)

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
