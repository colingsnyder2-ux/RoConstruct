"""Apply the wrapper-clone redirect that becomes safe after the IR3 masked fix.

IR3 changes the call inside the expected wrapper clone at 0060e120 from 0060ab40
to 0060ab60. The actual wrapper clone at 0060e140 already calls 0060ab60, so
both wrappers now have the same resolved transfer target. Redirecting their sole
caller from the actual wrapper to the expected wrapper is therefore behavior
preserving and adds one static direct-call match.
"""
import argparse
import hashlib
import json
import struct
from pathlib import Path

import pefile

H = Path(__file__).resolve().parent
pefile.MAX_IMPORT_SYMBOLS = 100000
SOURCE_HASHES = {
    'ir3': '19b2c67f9e6ec921e649b4262bd546b422e946d600bdd7beddaa055ce85c3e0c',
    'ir3z': '0b9fe71b36cba307d721781eebcb6a1d5aa9711b1ca5b59f107a3bc9e1f39b09',
}
SITE = 0x00625b21
OLD_TARGET = 0x0060e140
NEW_TARGET = 0x0060e120
WRAPPER_A_CALL = 0x0060e131
WRAPPER_B_CALL = 0x0060e151
LEAF_TARGET = 0x0060ab60

parser = argparse.ArgumentParser()
parser.add_argument('--source', choices=SOURCE_HASHES, default='ir3')
parser.add_argument('--output', default='run/RobloxQTSweepIR4.exe')
args = parser.parse_args()

source = H / 'run' / ('RobloxQTSweepIR3Z.exe' if args.source == 'ir3z' else 'RobloxQTSweepIR3.exe')
raw = source.read_bytes()
assert hashlib.sha256(raw).hexdigest() == SOURCE_HASHES[args.source]
image = bytearray(raw)
pe = pefile.PE(data=bytes(image), fast_load=True)
base = pe.OPTIONAL_HEADER.ImageBase


def call_target(va):
    off = pe.get_offset_from_rva(va - base)
    assert off is not None and image[off] == 0xe8, (hex(va), off)
    return va + 5 + struct.unpack_from('<i', image, off + 1)[0]


def patch_call(va, old, new):
    off = pe.get_offset_from_rva(va - base)
    assert off is not None and image[off] == 0xe8
    before = va + 5 + struct.unpack_from('<i', image, off + 1)[0]
    assert before == old, (hex(va), hex(before), hex(old))
    rel = new - va - 5
    assert -0x80000000 <= rel < 0x80000000
    struct.pack_into('<i', image, off + 1, rel)
    after = va + 5 + struct.unpack_from('<i', image, off + 1)[0]
    assert after == new
    return off


assert call_target(WRAPPER_A_CALL) == LEAF_TARGET, hex(call_target(WRAPPER_A_CALL))
assert call_target(WRAPPER_B_CALL) == LEAF_TARGET, hex(call_target(WRAPPER_B_CALL))
off = patch_call(SITE, OLD_TARGET, NEW_TARGET)
changed = [i for i, (a, b) in enumerate(zip(raw, image)) if a != b]
allowed = set(range(off + 1, off + 5))
assert changed and set(changed) <= allowed, [hex(x) for x in changed]

target = H / args.output
target.write_bytes(image)
name = Path(args.output).stem
manifest = {
    'name': name,
    'source': str(source),
    'source_sha256': SOURCE_HASHES[args.source],
    'target': str(target),
    'output_sha256': hashlib.sha256(image).hexdigest(),
    'sites_patched': 1,
    'site': '%08x' % SITE,
    'file_offset': off,
    'old_target': '%08x' % OLD_TARGET,
    'new_target': '%08x' % NEW_TARGET,
    'rationale': 'IR3/IR3Z makes the expected wrapper call 0060ab60, matching the actual wrapper; redirect is now behavior preserving.',
    'wrapper_internal_targets': {'expected': '%08x' % call_target(WRAPPER_A_CALL),
                                 'actual': '%08x' % call_target(WRAPPER_B_CALL)},
}
(H / 'auto' / (name + '-manifest.json')).write_text(json.dumps(manifest, indent=2), encoding='utf-8')
print(json.dumps(manifest, indent=2))
