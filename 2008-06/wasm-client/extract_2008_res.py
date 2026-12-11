"""Extract real 2008 Roblox Studio RT_MENU, RT_TOOLBAR, RT_BITMAP, and RT_STRING
resources from clients/2008-06/Roblox.exe into work/wasm-client/res-stage/ for
Emscripten --preload-file @/res. Generated artifacts stay in work/ only."""
import struct
import sys
from pathlib import Path
import pefile

ROOT = Path(__file__).resolve().parents[3]
EXE = ROOT / 'clients/2008-06/Roblox.exe'
OUT = ROOT / 'work/wasm-client/res-stage'


def read_utf16z(buf: bytes, off: int):
    chars = []
    while off + 1 < len(buf):
        ch, = struct.unpack_from('<H', buf, off)
        off += 2
        if ch == 0:
            break
        chars.append(chr(ch))
    return ''.join(chars), off


def parse_menu(data: bytes):
    version, header_size = struct.unpack_from('<HH', data, 0)
    off = 4 + header_size
    items = []
    if version != 0:
        return items

    def parse_level(depth: int):
        nonlocal off
        while off + 2 <= len(data):
            flags, = struct.unpack_from('<H', data, off)
            off += 2
            is_popup = bool(flags & 0x10)
            is_end = bool(flags & 0x80)
            cmd_id = 0
            if not is_popup:
                cmd_id, = struct.unpack_from('<H', data, off)
                off += 2
            text, off = read_utf16z(data, off)
            items.append((depth, is_popup, cmd_id, text))
            if is_popup:
                parse_level(depth + 1)
            if is_end:
                break

    parse_level(0)
    return items


def parse_toolbar(data: bytes):
    version, w, h, count = struct.unpack_from('<HHHH', data, 0)
    ids = list(struct.unpack_from(f'<{count}H', data, 8))
    return w, h, ids


def parse_string_table(pe):
    strings = {}
    for k in pe.DIRECTORY_ENTRY_RESOURCE.entries:
        if k.id != 6:
            continue
        for entry in k.directory.entries:
            if entry.id is None:
                continue
            block_id = entry.id
            lang = entry.directory.entries[0].data.struct
            data = pe.get_data(lang.OffsetToData, lang.Size)
            off = 0
            for idx in range(16):
                if off + 2 > len(data):
                    break
                slen, = struct.unpack_from('<H', data, off)
                off += 2
                if slen:
                    s = data[off:off + slen * 2].decode('utf-16le', errors='replace')
                    strings[(block_id - 1) * 16 + idx] = s
                off += slen * 2
    return strings


def dib_to_bmp(dib: bytes) -> bytes:
    header_size, = struct.unpack_from('<I', dib, 0)
    bit_count, = struct.unpack_from('<H', dib, 14)
    clr_used, = struct.unpack_from('<I', dib, 32) if header_size >= 40 else (0,)
    if clr_used == 0 and bit_count <= 8:
        clr_used = 1 << bit_count
    palette_bytes = clr_used * 4 if header_size >= 40 else 0
    pixel_off = 14 + header_size + palette_bytes
    file_hdr = struct.pack('<2sIHHI', b'BM', 14 + len(dib), 0, 0, pixel_off)
    return file_hdr + dib


def extract(exe_path: Path = EXE, out_dir: Path = OUT) -> int:
    pe = pefile.PE(str(exe_path), fast_load=True)
    pe.parse_data_directories([2])
    out_dir.mkdir(parents=True, exist_ok=True)

    # 1. String table (tooltips & status prompts)
    strings = parse_string_table(pe)
    str_lines = []
    for sid, text in sorted(strings.items()):
        clean = text.replace('\r', ' ').replace('\n', '\\n').replace('\t', ' ')
        str_lines.append(f'{sid}\t{clean}')
    (out_dir / 'strings.txt').write_text('\n'.join(str_lines) + '\n', encoding='utf-8')

    # 2. RT_MENU (0x80 = IDR_MAINFRAME / Studio menu bar)
    menu_lines = []
    for k in pe.DIRECTORY_ENTRY_RESOURCE.entries:
        if k.id != 4:
            continue
        for entry in k.directory.entries:
            if entry.id not in (0x80, 0x81):
                continue
            lang = entry.directory.entries[0].data.struct
            data = pe.get_data(lang.OffsetToData, lang.Size)
            for depth, is_popup, cmd_id, text in parse_menu(data):
                clean = text.replace('\r', '').replace('\n', '').replace('\t', '  ')
                menu_lines.append(f'{entry.id}\t{depth}\t{1 if is_popup else 0}\t{cmd_id}\t{clean}')
    (out_dir / 'menus.txt').write_text('\n'.join(menu_lines) + '\n', encoding='utf-8')

    # 3. RT_TOOLBAR (0x80, 0x87, 0x89, 0x91, 0x96, etc.)
    tb_ids = set()
    tb_lines = []
    for k in pe.DIRECTORY_ENTRY_RESOURCE.entries:
        if k.id != 241:
            continue
        for entry in k.directory.entries:
            if entry.id is None:
                continue
            tb_ids.add(entry.id)
            lang = entry.directory.entries[0].data.struct
            data = pe.get_data(lang.OffsetToData, lang.Size)
            w, h, ids = parse_toolbar(data)
            tb_lines.append(f'{entry.id}\t{w}\t{h}\t' + ','.join(str(x) for x in ids))
    (out_dir / 'toolbars.txt').write_text('\n'.join(tb_lines) + '\n', encoding='utf-8')

    # 4. RT_BITMAP strips matching toolbar IDs + Explorer class icons (132, 196)
    from io import BytesIO
    from PIL import Image
    bmp_ids = tb_ids | {132, 196}
    bmp_count = 0
    for k in pe.DIRECTORY_ENTRY_RESOURCE.entries:
        if k.id == 2:
            for entry in k.directory.entries:
                if entry.id in bmp_ids:
                    lang = entry.directory.entries[0].data.struct
                    dib = pe.get_data(lang.OffsetToData, lang.Size)
                    bmp_bytes = dib_to_bmp(dib)
                    img = Image.open(BytesIO(bmp_bytes)).convert('RGBA')
                    # Apply classic Win32 toolbar color-key (RGB(192,192,192) or magenta RGB(255,0,255)).
                    px = img.load()
                    w, h = img.size
                    key = px[0, 0][:3]
                    for y in range(h):
                        for x in range(w):
                            r, g, b, a = px[x, y]
                            if (r, g, b) in ((192, 192, 192), (255, 0, 255)) or (key in ((192, 192, 192), (255, 0, 255), (212, 208, 200)) and (r, g, b) == key):
                                px[x, y] = (r, g, b, 0)
                    raw = struct.pack('<II', w, h) + img.tobytes()
                    (out_dir / f'tb_{entry.id}.rgba').write_bytes(raw)
                    bmp_count += 1
    # 5. IDB_CLASSIMAGES (PNG 133) + ReflectionMetadata.xml class -> icon index map
    png_icon_map = {
        0x80bb: '"STOP_16"', 0x80bd: '"HOME_BROWN_16"', 0x80bc: '"REFRESH_DOC_16"',
        0x80ba: '"ARROWLEFT_GREEN_16"', 0x80b9: '"ARROWRIGHT_GREEN_16"',
        0xe100: '"NEW_DOCUMENT_16"', 0xe101: '"OPEN_DOCUMENT_16"', 0xe103: '"SAVE_16"',
        0xe12b: '"UNDO_16"', 0xe12c: '"REDO_16"', 0xe120: '"DELETE_X_16"',
        0xe122: '"COPY_CLIPBOARD_16"', 0xe123: '"CUT_CLIPBOARD_16"', 0xe125: '"PASTE_CLIPBOARD_16"',
        0x8040: '"PAINTCAN_16"', 0x8073: '"LOCK_16"', 0x8010: '"LOCK_16"', 0x8011: '"LOCK_OPEN_16"',
        0x80da: '"RECYCLE_16"', 0x80f1: '"SCRIPT_GO_16"', 0x80f3: '"REPORT_16"',
        0x800f: '"TABLE_16"', 0x80e2: '"TEXT_LIST_NUMBERS_16"', 0x80bf: '"WORLD_16"',
        0x8101: '"BUG_ERROR_16"', 0x8100: '"SHIELD_16"', 0x803a: '"UNGROUP_16"', 0x8039: '"GROUP_16"',
    }
    name_to_cmds = {}
    for cid, rname in png_icon_map.items():
        name_to_cmds.setdefault(rname, []).append(cid)
    png_count = 0
    for k in pe.DIRECTORY_ENTRY_RESOURCE.entries:
        if str(k.name) != 'PNG':
            continue
        for entry in k.directory.entries:
            lang = entry.directory.entries[0].data.struct
            raw_png = pe.get_data(lang.OffsetToData, lang.Size)
            if entry.id == 133:
                img = Image.open(BytesIO(raw_png)).convert('RGBA')
                (out_dir / 'class_images.rgba').write_bytes(struct.pack('<II', *img.size) + img.tobytes())
                png_count += 1
            elif entry.name and str(entry.name) in name_to_cmds:
                img = Image.open(BytesIO(raw_png)).convert('RGBA')
                blob = struct.pack('<II', *img.size) + img.tobytes()
                for cid in name_to_cmds[str(entry.name)]:
                    (out_dir / f'icon_{cid}.rgba').write_bytes(blob)
                    png_count += 1

    meta_path = ROOT / 'rebuild/2008-06/out/p6/ReflectionMetadata.xml'
    icon_lines = []
    if meta_path.is_file():
        cur_name = None
        for line in meta_path.read_text(encoding='utf-8', errors='replace').splitlines():
            if 'name="Name">' in line:
                cur_name = line.split('name="Name">', 1)[1].split('<', 1)[0].strip()
            elif 'name="ExplorerImageIndex">' in line and cur_name:
                idx = line.split('name="ExplorerImageIndex">', 1)[1].split('<', 1)[0].strip()
                icon_lines.append(f'{cur_name}\t{idx}')
    (out_dir / 'class_icons.txt').write_text('\n'.join(icon_lines) + '\n', encoding='utf-8')
    print(f'Extracted from {exe_path.name}: {len(strings)} strings, {len(menu_lines)} menu entries, {len(tb_lines)} toolbars, {bmp_count} BMP strips, {png_count} alpha PNGs, {len(icon_lines)} class icons -> {out_dir}')
    return 0


if __name__ == '__main__':
    raise SystemExit(extract())
