"""Apply the two safe vtable clone retargets to a fresh isolated candidate."""
import hashlib
import json
import struct
from pathlib import Path

import pefile

pefile.MAX_IMPORT_SYMBOLS = 100000
H = Path(__file__).resolve().parent
source = H / 'run' / 'RobloxQTSweepMax2.exe'
target = H / 'run' / 'RobloxQTSweepVT.exe'
plan = json.loads((H / 'auto' / 'sweep-max2-20261128' / 'vtable-clone-sweep.json').read_text())
source_hash = hashlib.sha256(source.read_bytes()).hexdigest()
assert source_hash == plan['candidate_sha256']
image = bytearray(source.read_bytes())
pe = pefile.PE(data=bytes(image), fast_load=True)
for p in plan['patches']:
    off = p['file_offset']
    expected = int(p['to'], 16)
    current = int(p['from'], 16)
    assert struct.unpack_from('<I', image, off)[0] == current, p
    struct.pack_into('<I', image, off, expected)
target.write_bytes(image)
out = {
    'name': 'vtable-clone-sweep-20261128',
    'source': str(source),
    'source_sha256': source_hash,
    'target': str(target),
    'output_sha256': hashlib.sha256(image).hexdigest(),
    'patched_slots': len(plan['patches']),
    'criteria': plan['patches'],
}
path = H / 'auto' / 'sweep-max2-20261128' / 'vtable-clone-manifest.json'
path.write_text(json.dumps(out, indent=2), encoding='utf-8')
print(json.dumps({k: v for k, v in out.items() if k != 'criteria'}, indent=2))
