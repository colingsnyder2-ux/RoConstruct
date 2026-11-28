"""Apply the nine static-safe unmapped-target retargets to IR4/IR4Z.

Evidence: original body is masked-identical at both the current and expected
candidate addresses; all callers are masked-identical; relative call/jump and
absolute memory targets resolve identically at those two addresses.
"""
import argparse
import hashlib
import json
import struct
from pathlib import Path

import pefile

H = Path(__file__).resolve().parent
pefile.MAX_IMPORT_SYMBOLS = 100000
SOURCE = {
    'ir4': ('run/RobloxQTSweepIR4.exe',
            '93d5e2f57fdae0d0984bfd3ec09786c9e49fdf669c71393347a92e050d2c3c50',
            'run/RobloxQTSweepIR5.exe'),
    'ir4z': ('run/RobloxQTSweepIR4Z.exe',
             '0d03b8f27423aaf962db056887b841d665302407e17d3201715fa0bc53bab198',
             'run/RobloxQTSweepIR5Z.exe'),
}
CANDIDATES = H / 'auto' / 'sweep-ir4z-20261128' / 'unmapped-masked-candidates.json'

parser = argparse.ArgumentParser()
parser.add_argument('--source', choices=SOURCE, default='ir4')
args = parser.parse_args()
source_rel, source_hash, output_rel = SOURCE[args.source]
source = H / source_rel
raw = source.read_bytes()
assert hashlib.sha256(raw).hexdigest() == source_hash
image = bytearray(raw)
pe = pefile.PE(data=bytes(image), fast_load=True)
base = pe.OPTIONAL_HEADER.ImageBase
records = json.loads(CANDIDATES.read_text())['accepted']
assert len(records) == 8 and sum(len(r['sites']) for r in records) == 9, (len(records), sum(len(r['sites']) for r in records))


def call_target(va):
    off = pe.get_offset_from_rva(va - base)
    assert off is not None and image[off] == 0xe8, (hex(va), off)
    return va + 5 + struct.unpack_from('<i', image, off + 1)[0]


patches = []
for rec in records:
    expected = int(rec['expected'], 16)
    actual = int(rec['actual'], 16)
    for site_s in rec['sites']:
        site = int(site_s, 16)
        before = call_target(site)
        assert before == actual, (site_s, '%08x' % before, rec['actual'])
        off = pe.get_offset_from_rva(site - base)
        rel = expected - site - 5
        assert -0x80000000 <= rel < 0x80000000
        struct.pack_into('<i', image, off + 1, rel)
        after = call_target(site)
        assert after == expected, (site_s, '%08x' % after, rec['expected'])
        patches.append({
            'site': site_s,
            'file_offset': off,
            'old_target': rec['actual'],
            'new_target': rec['expected'],
            'original_target': rec['original_target'],
            'original_function_size': rec['size'],
            'relative_targets_equal': rec['relative_targets_equal'],
            'absolute_targets_equal': rec['absolute_targets_equal'],
        })

changed = [i for i, (a, b) in enumerate(zip(raw, image)) if a != b]
expected_offsets = {p['file_offset'] + k for p in patches for k in range(1, 5)}
assert changed and set(changed) <= expected_offsets, [hex(x) for x in changed[:20]]

target = H / output_rel
target.write_bytes(image)
name = Path(output_rel).stem
manifest = {
    'name': name,
    'source': str(source),
    'source_sha256': source_hash,
    'target': str(target),
    'output_sha256': hashlib.sha256(image).hexdigest(),
    'sites_patched': len(patches),
    'criteria': 'unmapped target bytes masked-identical to original at current and expected addresses; masked-identical callers; identical resolved relative transfers and absolute memory operands',
    'patches': patches,
}
(H / 'auto' / (name + '-manifest.json')).write_text(json.dumps(manifest, indent=2), encoding='utf-8')
print(json.dumps(manifest, indent=2))
