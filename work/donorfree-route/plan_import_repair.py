"""Plan an isolated import-table repair that adds gdi32!RectVisible.

The candidate has one import-call mismatch: original 006ba6b0 calls
gdi32!RectVisible, while linked 006cb640 calls user32!GetMenuItemID. The two
function bodies are identical except for the four-byte IAT displacement.

This plan relocates the import descriptor array to unused .data slack, appends a
standalone gdi32 descriptor for RectVisible, and retargets the single caller.
No existing import slot is renamed or removed. Writes
auto/sweep-vt-20261128/import-repair-plan.json.
"""
import hashlib
import json
import struct
from pathlib import Path

import pefile

H = Path(__file__).resolve().parent
A = H / 'auto' / 'linked-audit-20261128'
S = H / 'auto' / 'sweep-vt-20261128'
pefile.MAX_IMPORT_SYMBOLS = 100000
source = H / 'run' / 'RobloxQTSweepVT.exe'
sha = hashlib.sha256(source.read_bytes()).hexdigest()
assert sha == '779dec811de6e693eafe2a5cec048f1cca29932d59d0b945e3ea9b0b2a266980'
raw = source.read_bytes()
pe = pefile.PE(str(source))
base = pe.OPTIONAL_HEADER.ImageBase
img = pe.get_memory_mapped_image()

# Chosen inside the largest all-zero .data run; verified below to be unreferenced.
desc_rva = 0x93de10
old_dir = pe.OPTIONAL_HEADER.DATA_DIRECTORY[1]
old_count = old_dir.Size // 20
new_count = old_count + 1
ild_size = new_count * 20
ilt_rva = desc_rva + ild_size
iat_rva = ilt_rva + 8
hint_rva = iat_rva + 8
new_iat_va = base + iat_rva

sec = next(s for s in pe.sections
           if s.VirtualAddress <= desc_rva < s.VirtualAddress + s.Misc_VirtualSize)
assert sec.Name.rstrip(b'\0') == b'.data'
raw_delta = sec.VirtualAddress - sec.PointerToRawData


def off(rva):
    return rva - raw_delta


regions = [
    ('descriptors', desc_rva, ild_size), ('ilt', ilt_rva, 8),
    ('iat', iat_rva, 8), ('hint/name', hint_rva, 14),
]
for name, rva, size in regions:
    assert all(raw[off(rva) + i] == 0 for i in range(size)), name
    pat = struct.pack('<I', base + rva)
    at = img.find(pat)
    assert at < 0, ('VA referenced in image', name, hex(base + rva), hex(at))

# No base relocations may target the new area.
pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_BASERELOC']])
lo, hi = desc_rva, hint_rva + 14
for b in getattr(pe, 'DIRECTORY_ENTRY_BASERELOC', []):
    for e in b.entries:
        assert not (lo <= e.rva < hi), ('relocation in slack', hex(e.rva))

# No original-analysis data/global/virtual-slot reference may target it.
refs = set()
for line in (A / 'analysis.jsonl').open(encoding='utf-8'):
    row = json.loads(line)
    for key in ('data_refs', 'global_reads', 'global_writes', 'virtual_slots'):
        for x in row.get(key, []) or []:
            try:
                refs.add(int(x, 16) & 0xffffffff)
            except (ValueError, TypeError):
                pass
assert not [r for r in refs if lo <= r < hi]

# Reuse the existing GDI32.dll name string.
gdi_name_rva = next(d.struct.Name for d in pe.DIRECTORY_ENTRY_IMPORT
                    if d.dll.decode().lower() == 'gdi32.dll')
orig = pefile.PE(str(A / 'original.exe'))
rv = [i for d in orig.DIRECTORY_ENTRY_IMPORT for i in d.imports
      if i.name and i.name.decode() == 'RectVisible']
assert len(rv) == 1
hint = rv[0].hint
assert hint == 581

# Locate the only mismatched caller and confirm it differs only in the IAT bytes.
report = json.loads((A / 'report.json').read_text())
pair = [x for x in report['rows'] if x['orig'] == '006ba6b0']
assert len(pair) == 1 and pair[0]['masked_equal'] and pair[0]['masked_bytes'] == 4
caller = int(pair[0]['linked'], 16)
call_imm_rva = caller - base + 11
call_file_off = pe.get_offset_from_rva(call_imm_rva)
assert raw[call_file_off - 2:call_file_off] == b'\xff\x15'
assert struct.unpack_from('<I', raw, call_file_off)[0] == 0xaa3198

out = {
    'source': str(source), 'source_sha256': sha,
    'old_import_dir': {'rva': old_dir.VirtualAddress, 'size': old_dir.Size,
                       'file_offset': old_dir.__file_offset__, 'descriptors': old_count},
    'new_import_dir': {'rva': desc_rva, 'size': ild_size,
                       'file_offset': old_dir.__file_offset__, 'descriptors': new_count},
    'old_descriptor_file_offset': pe.get_offset_from_rva(old_dir.VirtualAddress),
    'new_descriptor_file_offset': off(desc_rva),
    'ilt': {'rva': ilt_rva, 'file_offset': off(ilt_rva)},
    'iat': {'rva': iat_rva, 'file_offset': off(iat_rva), 'va': new_iat_va},
    'hint_name': {'rva': hint_rva, 'file_offset': off(hint_rva),
                  'hint': hint, 'name': 'RectVisible'},
    'gdi_name_rva': gdi_name_rva,
    'caller': {'original': '006ba6b0', 'linked': pair[0]['linked'],
               'imm_file_offset': call_file_off, 'old_iat': '00aa3198',
               'new_iat': '%08x' % new_iat_va},
    'section': sec.Name.rstrip(b'\0').decode(),
}
path = S / 'import-repair-plan.json'
path.write_text(json.dumps(out, indent=2), encoding='utf-8')
print(json.dumps(out, indent=2))
