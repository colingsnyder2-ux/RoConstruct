"""Apply the planned standalone gdi32!RectVisible import repair to a new exe.

Never edits the source candidate or run/RobloxQT.exe. Output:
run/RobloxQTSweepIR.exe = VT candidate + relocated import descriptor array +
one extra gdi32 descriptor for RectVisible + one retargeted caller.
"""
import hashlib
import json
import struct
from pathlib import Path

import pefile

H = Path(__file__).resolve().parent
S = H / 'auto' / 'sweep-vt-20261128'
plan = json.loads((S / 'import-repair-plan.json').read_text())
source = Path(plan['source'])
target = H / 'run' / 'RobloxQTSweepIR.exe'
raw = source.read_bytes()
assert hashlib.sha256(raw).hexdigest() == plan['source_sha256']
buf = bytearray(raw)

old = plan['old_import_dir']
new = plan['new_import_dir']
old_off = plan['old_descriptor_file_offset']
new_off = plan['new_descriptor_file_offset']
ilt = plan['ilt']['file_offset']
iat = plan['iat']['file_offset']
hn = plan['hint_name']['file_offset']
call = plan['caller']['imm_file_offset']
iat_va = int(plan['iat']['va'])

# 1. Copy the original 600-byte descriptor array: 29 real descriptors in slots
#    0..28 and an all-zero terminator in slot 29. Replace the terminator with
#    the standalone gdi32 descriptor and leave slot 30 zero as the new one.
buf[new_off:new_off + old['size']] = buf[old_off:old_off + old['size']]
terminator_slot = 29  # 0-based descriptor index in the 600-byte original array
struct.pack_into('<IIIII', buf, new_off + 20 * terminator_slot,
                 plan['ilt']['rva'], 0, 0, plan['gdi_name_rva'], plan['iat']['rva'])
struct.pack_into('<IIIII', buf, new_off + 20 * (terminator_slot + 1), 0, 0, 0, 0, 0)

# 2. ILT and IAT thunks both point at the new hint/name entry. The loader
#    overwrites the IAT entry with the resolved RectVisible address.
struct.pack_into('<I', buf, ilt, plan['hint_name']['rva'])
struct.pack_into('<I', buf, iat, plan['hint_name']['rva'])

# 3. Hint/name entry: hint 581 + "RectVisible\\0".
struct.pack_into('<H', buf, hn, plan['hint_name']['hint'])
buf[hn + 2:hn + 14] = b'RectVisible\x00'

# 4. Move the import directory data directory to the relocated descriptor array.
struct.pack_into('<II', buf, new['file_offset'], new['rva'], new['size'])

# 5. Retarget the single mismatched caller from user32!GetMenuItemID to the
#    newly imported gdi32!RectVisible slot.
struct.pack_into('<I', buf, call, iat_va)

target.write_bytes(buf)
print('wrote', target, hashlib.sha256(buf).hexdigest(), len(buf), 'bytes')

# Structural verification through a fresh parser.
pefile.MAX_IMPORT_SYMBOLS = 100000
pe = pefile.PE(str(target))
dd = pe.OPTIONAL_HEADER.DATA_DIRECTORY[1]
assert (dd.VirtualAddress, dd.Size) == (new['rva'], new['size'])
assert len(pe.DIRECTORY_ENTRY_IMPORT) == 30  # 29 originals + RectVisible
base = pe.OPTIONAL_HEADER.ImageBase
slots = {}
for d in pe.DIRECTORY_ENTRY_IMPORT:
    for i in d.imports:
        slots[i.address] = (d.dll.decode().lower(),
                            i.name.decode() if i.name else '#' + str(i.ordinal))
assert slots.get(iat_va) == ('gdi32.dll', 'RectVisible'), slots.get(iat_va)
assert 0xaa3198 in slots and slots[0xaa3198] == ('user32.dll', 'GetMenuItemID')
# The original caller body still has the same instruction bytes apart from imm.
inst = bytes(buf[call - 2:call + 4])
assert inst == b'\xff\x15' + struct.pack('<I', iat_va)

# Compare against source: only planned regions may differ.
expected = set()
expected.update(range(new['file_offset'], new['file_offset'] + 8))
expected.update(range(new_off, new_off + new['size']))
expected.update(range(ilt, ilt + 4))
expected.update(range(iat, iat + 4))
expected.update(range(hn, hn + 14))
expected.update(range(call, call + 4))
changed = [i for i, (a, b) in enumerate(zip(raw, buf)) if a != b]
assert set(changed) <= expected, ('unexpected edits', [hex(x) for x in changed if x not in expected][:20])
print('changed bytes:', len(changed), 'expected region bytes:', len(expected))
print('import descriptors:', len(pe.DIRECTORY_ENTRY_IMPORT),
      'RectVisible VA:', hex(iat_va),
      'caller instruction:', inst.hex())
