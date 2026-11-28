"""Apply the one late-emerging safe direct-clone retarget to the import-repaired exe."""
import hashlib
import json
import struct
from pathlib import Path

import pefile

H = Path(__file__).resolve().parent
pefile.MAX_IMPORT_SYMBOLS = 100000
source = H / 'run' / 'RobloxQTSweepIR.exe'
target = H / 'run' / 'RobloxQTSweepIR2.exe'
sha = hashlib.sha256(source.read_bytes()).hexdigest()
assert sha == '8ddb079a43682d5bf70cd027b26d23fb9b74f46dc07f26ed708e933a97e473ef'
buf = bytearray(source.read_bytes())
pe = pefile.PE(data=bytes(buf), fast_load=True)
base = pe.OPTIONAL_HEADER.ImageBase
groups = json.loads((H / 'auto' / 'sweep-ir-20261128' / 'direct-groups.json').read_text())['groups']
g = [x for x in groups if x.get('original_target') == '006aebd0']
assert len(g) == 1 and g[0]['actual_bytes_match_expected'] and len(g[0]['sites']) == 1
assert all(s['caller_masked_equal'] for s in g[0]['sites'])
expected, actual = int(g[0]['expected'], 16), int(g[0]['actual'], 16)
site = int(g[0]['sites'][0]['linked_site'], 16)
off = pe.get_offset_from_rva(site - base)
assert buf[off] == 0xe8
before = site + 5 + struct.unpack_from('<i', buf, off + 1)[0]
assert before == actual, (hex(before), hex(actual))
struct.pack_into('<i', buf, off + 1, expected - site - 5)
after = site + 5 + struct.unpack_from('<i', buf, off + 1)[0]
assert after == expected
# Byte-identical clone bodies are unchanged.
size = g[0]['target_size']
assert pe.get_data(expected - base, size) == pe.get_data(actual - base, size)
target.write_bytes(buf)
manifest = {
    'name': 'late-clone-sweep-20261128',
    'source': str(source), 'source_sha256': sha,
    'target': str(target), 'output_sha256': hashlib.sha256(buf).hexdigest(),
    'site': hex(site), 'file_offset': off, 'old_target': hex(actual),
    'new_target': hex(expected), 'original_target': g[0]['original_target'],
    'criteria': 'byte-identical clone, caller masked-equal, internal relative transfer only',
}
path = H / 'auto' / 'late-clone-manifest.json'
path.write_text(json.dumps(manifest, indent=2), encoding='utf-8')
print(json.dumps(manifest, indent=2))
