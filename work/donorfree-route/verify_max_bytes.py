"""Verify the 303 direct-clone sites in RobloxQTSweepMax.exe."""
import hashlib
import json
import struct
from pathlib import Path

import pefile

pefile.MAX_IMPORT_SYMBOLS = 100000
H = Path(__file__).resolve().parent
source = H / 'run' / 'RobloxQTSweep.exe'
target = H / 'run' / 'RobloxQTSweepMax.exe'
manifest = json.loads((H / 'auto' / 'direct-clone-sweep-manifest.json').read_text())
before = source.read_bytes()
after = target.read_bytes()
assert hashlib.sha256(before).hexdigest() == manifest['source_sha256']
assert hashlib.sha256(after).hexdigest() == manifest['output_sha256']
pe = pefile.PE(data=after, fast_load=True)
source_pe = pefile.PE(data=before, fast_load=True)
A = H / 'auto' / 'linked-audit-20261128'
groups = json.loads((A / 'direct-groups.json').read_text())['groups']
eligible = [g for g in groups if g['actual_bytes_match_expected'] and g['sites']
            and all(s['caller_masked_equal'] for s in g['sites'])]
by_key = {(g['original_target'], g['expected'], g['actual']): g for g in eligible}
verified = []
for g in manifest['groups']:
    key = (g['original_target'], g['expected'], g['actual'])
    assert key in by_key
    expected = int(g['expected'], 16)
    actual = int(g['actual'], 16)
    for site in by_key[key]['sites']:
        address = int(site['linked_site'], 16)
        pos = pe.get_offset_from_rva(address - pe.OPTIONAL_HEADER.ImageBase)
        assert after[pos] == 0xe8
        now = address + 5 + struct.unpack_from('<i', after, pos + 1)[0]
        old_pos = source_pe.get_offset_from_rva(address - source_pe.OPTIONAL_HEADER.ImageBase)
        old = address + 5 + struct.unpack_from('<i', before, old_pos + 1)[0]
        assert old == actual and now == expected, (site, '%08x' % old, '%08x' % now)
        verified.append({'call_site': '%08x' % address, 'from': '%08x' % old, 'to': '%08x' % now})
assert len(verified) == 303
out = {'source_sha256': hashlib.sha256(before).hexdigest(),
       'output_sha256': hashlib.sha256(after).hexdigest(),
       'verified_sites': len(verified),
       'different_raw_bytes': sum(a != b for a, b in zip(before, after))}
path = H / 'auto' / 'sweep-max-20261128' / 'byte-verification.json'
path.write_text(json.dumps({**out, 'sites': verified}, indent=2), encoding='utf-8')
print(json.dumps(out, indent=2))
