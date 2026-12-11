"""Verify the 302 direct-clone sites in RobloxQTSweepMax2.exe."""
import hashlib
import json
import struct
from pathlib import Path

import pefile

pefile.MAX_IMPORT_SYMBOLS = 100000
H = Path(__file__).resolve().parent
A = H / 'auto' / 'linked-audit-20261128'
source = H / 'run' / 'RobloxQTSweep.exe'
target = H / 'run' / 'RobloxQTSweepMax2.exe'
manifest = json.loads((H / 'auto' / 'direct-clone-sweep-safe-manifest.json').read_text())
before, after = source.read_bytes(), target.read_bytes()
assert hashlib.sha256(before).hexdigest() == manifest['source_sha256']
assert hashlib.sha256(after).hexdigest() == manifest['output_sha256']
before_pe, after_pe = pefile.PE(data=before, fast_load=True), pefile.PE(data=after, fast_load=True)
groups = {g['original_target']: g for g in json.loads((A / 'direct-groups.json').read_text())['groups']}
verified = []
for g in manifest['groups']:
    source_group = groups[g['original_target']]
    expected = int(g['expected'], 16)
    actual = int(g['actual'], 16)
    for site in source_group['sites']:
        address = int(site['linked_site'], 16)
        pos = after_pe.get_offset_from_rva(address - after_pe.OPTIONAL_HEADER.ImageBase)
        oldpos = before_pe.get_offset_from_rva(address - before_pe.OPTIONAL_HEADER.ImageBase)
        assert after[pos] == before[oldpos] == 0xe8
        old = address + 5 + struct.unpack_from('<i', before, oldpos + 1)[0]
        now = address + 5 + struct.unpack_from('<i', after, pos + 1)[0]
        assert old == actual and now == expected, (site, '%08x' % old, '%08x' % now)
        verified.append({'call_site': '%08x' % address, 'from': '%08x' % old, 'to': '%08x' % now})
assert len(verified) == 302
out = {'source_sha256': hashlib.sha256(before).hexdigest(),
       'output_sha256': hashlib.sha256(after).hexdigest(),
       'verified_sites': len(verified),
       'different_raw_bytes': sum(a != b for a, b in zip(before, after))}
path = H / 'auto' / 'sweep-max2-20261128' / 'byte-verification.json'
path.write_text(json.dumps({**out, 'sites': verified}, indent=2), encoding='utf-8')
print(json.dumps(out, indent=2))
