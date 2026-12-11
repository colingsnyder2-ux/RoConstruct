"""Apply direct-clone consolidations excluding targets with external relative transfers."""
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
source_hash = hashlib.sha256(source.read_bytes()).hexdigest()
assert source_hash == 'a68c187322bb31068f983acb6ea05695942bf87c4047e62a5a128a9113939abd'
image = bytearray(source.read_bytes())
pe = pefile.PE(data=bytes(image), fast_load=True)

# clone-safety.json shows this target has a relative transfer outside the cloned span.
excluded = {'004789e0'}
groups = [g for g in json.loads((A / 'direct-groups.json').read_text())['groups']
          if g['actual_bytes_match_expected'] and g['sites']
          and all(s['caller_masked_equal'] for s in g['sites'])
          and g['original_target'] not in excluded]
patched_groups = []
count = 0
for g in groups:
    expected = int(g['expected'], 16)
    actual = int(g['actual'], 16)
    for site in g['sites']:
        address = int(site['linked_site'], 16)
        pos = pe.get_offset_from_rva(address - pe.OPTIONAL_HEADER.ImageBase)
        assert image[pos] == 0xe8
        previous = address + 5 + struct.unpack_from('<i', image, pos + 1)[0]
        assert previous == actual, (site, '%08x' % previous)
        struct.pack_into('<i', image, pos + 1, expected - address - 5)
        count += 1
    patched_groups.append({'original_target': g['original_target'],
                           'expected': g['expected'], 'actual': g['actual'],
                           'sites': len(g['sites']),
                           'target_bytes_equal': g['actual_bytes_match_expected']})
assert count == 302, count
target.write_bytes(image)
manifest = {
    'name': 'direct-clone-sweep-safe-20261128',
    'source': str(source),
    'source_sha256': source_hash,
    'target': str(target),
    'output_sha256': hashlib.sha256(image).hexdigest(),
    'criteria': 'byte-identical clone targets, all callers masked-equal, no external relative transfer in clone',
    'excluded_groups': sorted(excluded),
    'exclusion_reason': '004789e0 clone has a relative transfer outside its function span',
    'patched_sites': count,
    'groups': patched_groups,
}
out = H / 'auto' / 'direct-clone-sweep-safe-manifest.json'
out.write_text(json.dumps(manifest, indent=2), encoding='utf-8')
print(json.dumps({k: v for k, v in manifest.items() if k != 'groups'}, indent=2))
print('groups', len(patched_groups), 'sites', count)
