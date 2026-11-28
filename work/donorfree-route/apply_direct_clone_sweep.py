"""Apply safe-looking direct-call clone consolidations to a fresh sweep variant.

Only groups where the candidate target bytes equal the expected target bytes and
every caller is already masked-equal are used.  This variant stays separate from
the main build and from the leased audit binaries.
"""
import hashlib
import json
import struct
from pathlib import Path

import pefile

pefile.MAX_IMPORT_SYMBOLS = 100000
H = Path(__file__).resolve().parent
A = H / 'auto' / 'linked-audit-20261128'
source = H / 'run' / 'RobloxQTSweep.exe'
target = H / 'run' / 'RobloxQTSweepMax.exe'
source_hash = hashlib.sha256(source.read_bytes()).hexdigest()
assert source_hash == 'a68c187322bb31068f983acb6ea05695942bf87c4047e62a5a128a9113939abd'
image = bytearray(source.read_bytes())
pe = pefile.PE(data=bytes(image), fast_load=True)

groups = json.loads((A / 'direct-groups.json').read_text())['groups']
eligible = [g for g in groups if g['actual_bytes_match_expected'] and g['sites']
            and all(s['caller_masked_equal'] for s in g['sites'])]
patched_groups = []
count = 0
for g in eligible:
    expected = int(g['expected'], 16)
    actual = int(g['actual'], 16)
    for site in g['sites']:
        address = int(site['linked_site'], 16)
        pos = pe.get_offset_from_rva(address - pe.OPTIONAL_HEADER.ImageBase)
        assert image[pos] == 0xe8, (site, '%02x' % image[pos])
        previous = address + 5 + struct.unpack_from('<i', image, pos + 1)[0]
        assert previous == actual, (site, '%08x' % previous)
        struct.pack_into('<i', image, pos + 1, expected - address - 5)
        count += 1
    patched_groups.append({'original_target': g['original_target'],
                           'expected': g['expected'], 'actual': g['actual'],
                           'sites': len(g['sites']),
                           'target_bytes_equal': g['actual_bytes_match_expected']})
assert count == 303, count
target.write_bytes(image)
manifest = {
    'name': 'direct-clone-sweep-20261128',
    'source': str(source),
    'source_sha256': source_hash,
    'target': str(target),
    'output_sha256': hashlib.sha256(image).hexdigest(),
    'criteria': 'direct groups with identical target bytes and all callers masked-equal',
    'patched_sites': count,
    'groups': patched_groups,
    'warning': 'Identical target bytes do not prove identical global-state or address-sensitive behavior; runtime verification required.',
}
out = H / 'auto' / 'direct-clone-sweep-manifest.json'
out.write_text(json.dumps(manifest, indent=2), encoding='utf-8')
print(json.dumps({k: v for k, v in manifest.items() if k != 'groups'}, indent=2))
print('groups', len(patched_groups), 'sites', count)
