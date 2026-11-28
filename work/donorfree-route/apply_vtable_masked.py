"""Apply masked-equivalent vtable retargets to IR5Z, producing IR6.

Evidence: for each slot, the original target body is masked-identical at both
the current and expected candidate addresses; layout-shifted slots, IAT thunks,
and conflicting duplicate offsets are excluded. Strong slots have normalized
transfers matching the original; redirect-only slots have expected and actual
transfers matching each other. Runtime proof is still required.
"""
import hashlib
import json
import struct
from pathlib import Path

import pefile

H = Path(__file__).resolve().parent
pefile.MAX_IMPORT_SYMBOLS = 100000
source = H / 'run' / 'RobloxQTSweepIR5Z.exe'
target = H / 'run' / 'RobloxQTSweepIR6.exe'
plan_path = H / 'auto' / 'sweep-ir5z-20261128' / 'vtable-masked-candidates.json'
source_hash = '6109e75a18040a9f933e8910520bc1300ecd8402b91dd0c47734123ad37610bd'

raw = source.read_bytes()
assert hashlib.sha256(raw).hexdigest() == source_hash
image = bytearray(raw)
pe = pefile.PE(data=bytes(image), fast_load=True)

plan = json.loads(plan_path.read_text(encoding='utf-8'))
records = plan['strong'] + plan['redirect_only']
assert len(records) == 426, len(records)
by_offset = {}
for r in records:
    off = r['file_offset']
    assert off not in by_offset or by_offset[off] == r['to'], (off, by_offset.get(off), r['to'])
    by_offset[off] = r['to']
assert len(by_offset) == 426

for off, to_s in sorted(by_offset.items()):
    to = int(to_s, 16)
    frm = next(int(r['from'], 16) for r in records if r['file_offset'] == off)
    assert struct.unpack_from('<I', image, off)[0] == frm, (off, hex(frm))
    struct.pack_into('<I', image, off, to)

changed = [i for i, (a, b) in enumerate(zip(raw, image)) if a != b]
allowed = {byte for off in by_offset for byte in range(off, off + 4)}
assert changed and set(changed) <= allowed, [hex(x) for x in changed[:20] if x not in allowed]
target.write_bytes(image)
output_sha = hashlib.sha256(image).hexdigest()
manifest = {
    'name': 'vtable-masked-20261128',
    'source': str(source),
    'source_sha256': source_hash,
    'target': str(target),
    'output_sha256': output_sha,
    'patched_slots': len(by_offset),
    'strong_slots': len(plan['strong']),
    'redirect_only_slots': len(plan['redirect_only']),
    'criteria': 'original target body masked-identical at current and expected addresses; layout-shift and duplicate offsets excluded; normalized transfers match original or each other',
    'patch_pairs': sorted({(r['from'], r['to'], r['original_target']) for r in records}),
}
(H / 'auto' / 'ir6-manifest.json').write_text(json.dumps(manifest, indent=2), encoding='utf-8')
print(json.dumps({k: v for k, v in manifest.items() if k != 'patch_pairs'}, indent=2))
