"""Plan a surgical RectVisible import repair using an unused gdi32 import slot.

The only remaining import-call mismatch is a caller whose bytes match the
original except the four-byte import-address displacement. This script finds a
candidate-only gdi32 import whose IAT address is absent everywhere in the
candidate image, and whose hint/name string is long enough to become
RectVisible without touching any adjacent import name. Writes
auto/sweep-vt-20261128/rectvisible-fix-plan.json.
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
candidate = H / 'run' / 'RobloxQTSweepVT.exe'
sha = hashlib.sha256(candidate.read_bytes()).hexdigest()
assert sha == '779dec811de6e693eafe2a5cec048f1cca29932d59d0b945e3ea9b0b2a266980'
pe = pefile.PE(str(candidate))
raw = candidate.read_bytes()
img = pe.get_memory_mapped_image()
base = pe.OPTIONAL_HEADER.ImageBase

origin = pefile.PE(str(A / 'original.exe'))


def imports(pe):
    out = []
    for d in pe.DIRECTORY_ENTRY_IMPORT:
        dll = d.dll.decode().lower()
        for i in d.imports:
            name = i.name.decode() if i.name else None
            out.append({'dll': dll, 'name': name, 'ordinal': i.import_by_ordinal,
                        'iat': i.address, 'hint': i.hint,
                        'hint_name_rva': i.hint_name_table_rva, 'import': i})
    return out


oi = imports(origin)
ci = imports(pe)
orig_names = {(x['dll'], x['name']) for x in oi}
orig_rect = [x for x in oi if x['dll'] == 'gdi32.dll' and x['name'] == 'RectVisible']
assert len(orig_rect) == 1
orig_rect = orig_rect[0]

# Hint/name entries are shared only when two imports point at the same RVA.
rva_users = {}
for x in ci + oi:
    if x['hint_name_rva']:
        rva_users.setdefault(x['hint_name_rva'], []).append(x)

slots = []
for x in ci:
    if x['dll'] != 'gdi32.dll' or x['ordinal'] or not x['name']:
        continue
    if (x['dll'], x['name']) in orig_names:
        continue
    rva = x['hint_name_rva']
    if not rva or len(rva_users.get(rva, [])) != 1:
        continue
    off = pe.get_offset_from_rva(rva)
    if off is None or off + 2 >= len(raw):
        continue
    hint = struct.unpack_from('<H', raw, off)[0]
    end = raw.find(b'\0', off + 2)
    if end < 0:
        continue
    name_bytes = raw[off + 2:end]
    if len(name_bytes) < len(b'RectVisible'):
        continue
    # The IAT address must not appear anywhere in the image: no code call,
    # jump, data pointer, debug entry, or relocation payload may use it.
    pat = struct.pack('<I', x['iat'])
    hits = []
    at = img.find(pat)
    while at >= 0:
        hits.append(at)
        at = img.find(pat, at + 1)
    if hits:
        continue
    x.update({'hint_file_offset': off, 'name_file_offset': off + 2,
              'name_bytes': name_bytes.decode(errors='replace'),
              'raw_iat_address_hits': hits, 'eligible': True})
    slots.append(x)

report = json.loads((A / 'report.json').read_text())
pair = [x for x in report['rows'] if x['orig'] == '006ba6b0']
assert len(pair) == 1 and pair[0]['masked_equal'] and pair[0]['masked_bytes'] == 4
caller = int(pair[0]['linked'], 16)
call_imm_rva = caller - base + 11  # FF 15 at +9, imm32 at +11
call_file_off = pe.get_offset_from_rva(call_imm_rva)
assert raw[call_file_off - 2:call_file_off] == b'\xff\x15'
assert struct.unpack_from('<I', raw, call_file_off)[0] == 0xaa3198

# Original and linked caller differ only in the four import-address bytes.
o = origin.get_data(0x6ba6b0 - origin.OPTIONAL_HEADER.ImageBase, 18)
c = pe.get_data(caller - base, 18)
assert o[:11] == c[:11] and o[15:] == c[15:]
assert struct.unpack_from('<I', o, 11)[0] == orig_rect['iat']

print('caller', pair[0], 'call imm file offset', call_file_off)
print('RectVisible hint', orig_rect['hint'], 'hint/name RVA', hex(orig_rect['hint_name_rva']))
print('eligible slots', len(slots))
for x in sorted(slots, key=lambda y: y['name']):
    print(' ', x['name'], hex(x['iat']), 'name rva', hex(x['hint_name_rva']))

out = {
    'source_sha256': sha,
    'source': str(candidate),
    'original_caller': '006ba6b0',
    'linked_caller': pair[0]['linked'],
    'call_file_offset': call_file_off,
    'old_call_iat': '00aa3198',
    'rectvisible_hint': orig_rect['hint'],
    'rectvisible_name_rva': orig_rect['hint_name_rva'],
    'eligible_slots': [{k: v for k, v in x.items() if k != 'import'} for x in slots],
    'candidate_only_gdi32_names': sorted({x['name'] for x in ci
                                          if x['dll'] == 'gdi32.dll' and x['name'] and
                                          (x['dll'], x['name']) not in orig_names}),
}
path = S / 'rectvisible-fix-plan.json'
path.write_text(json.dumps(out, indent=2), encoding='utf-8')
print(path)
