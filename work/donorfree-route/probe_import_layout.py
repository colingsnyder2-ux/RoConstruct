"""Inspect import directory slack for a possible standalone RectVisible descriptor."""
import pefile

H = __import__('pathlib').Path(__file__).resolve().parent
pefile.MAX_IMPORT_SYMBOLS = 100000
pe = pefile.PE(str(H / 'run' / 'RobloxQTSweepVT.exe'), fast_load=True)
pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
dir_rva = pe.OPTIONAL_HEADER.DATA_DIRECTORY[1].VirtualAddress
dir_size = pe.OPTIONAL_HEADER.DATA_DIRECTORY[1].Size
dir_off = pe.get_offset_from_rva(dir_rva)
raw = (H / 'run' / 'RobloxQTSweepVT.exe').read_bytes()
print('import dir rva=%08x size=%x off=%x entries=%d' %
      (dir_rva, dir_size, dir_off, dir_size // 20))
print('descriptor table raw:')
for n in range(dir_size // 20):
    at = dir_off + 20 * n
    print('%2d %08x %s' % (n, at, raw[at:at + 20].hex()))

# Show zero runs in the import-area file window.
for lo, hi, name in ((dir_off, dir_off + dir_size + 0x1000, 'after descriptors'),):
    runs = []
    start = None
    for i in range(lo, hi):
        if raw[i] == 0:
            if start is None:
                start = i
        else:
            if start is not None and i - start >= 16:
                runs.append((start, i - start))
            start = None
    if start is not None and hi - start >= 16:
        runs.append((start, hi - start))
    print(name, 'zero runs', [(hex(a), n) for a, n in runs[:20]])

# Dump 256 bytes after the descriptor table (expected start of thunk arrays).
print('after descriptors:')
for n in range(0, 0x200, 16):
    print('%08x %s' % (dir_off + dir_size + n, raw[dir_off + dir_size + n:dir_off + dir_size + n + 16].hex()))

# Full descriptor list and thunk array RVAs.
for n, d in enumerate(pe.DIRECTORY_ENTRY_IMPORT):
    s = d.struct
    print('%2d %-12s desc_off=%08x OFT=%08x FT=%08x Name=%08x n=%d' %
          (n, d.dll.decode(), s.__file_offset__, s.OriginalFirstThunk,
           s.FirstThunk, s.Name, len(d.imports)))
