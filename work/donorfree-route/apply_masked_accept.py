"""Apply accepted masked-equality direct-call retargets to the IR2 candidate.

Default: the 21 sites in groups where original, actual and expected target
bodies are all masked-identical and every caller is masked-identical. With
--zeros, also repair the 3 calls to address zero whose original and expected
target bodies are masked-identical and whose callers are masked-identical.
"""
import argparse
import hashlib
import json
import struct
from pathlib import Path

import pefile

H = Path(__file__).resolve().parent
pefile.MAX_IMPORT_SYMBOLS = 100000
SOURCE_SHA = 'aed58ee1596a5e2790a0025e34f388b35e10813aaceac04dec53272d83400e2f'
S = H / 'auto' / 'sweep-ir2-20261128'

parser = argparse.ArgumentParser()
parser.add_argument('--zeros', action='store_true')
parser.add_argument('--output', default='run/RobloxQTSweepIR3.exe')
args = parser.parse_args()

source = H / 'run' / 'RobloxQTSweepIR2.exe'
raw = source.read_bytes()
assert hashlib.sha256(raw).hexdigest() == SOURCE_SHA
image = bytearray(raw)
pe = pefile.PE(data=bytes(image), fast_load=True)
base = pe.OPTIONAL_HEADER.ImageBase

groups = json.loads((S / 'direct-groups.json').read_text())['groups']
rows = {r['orig']: r for r in json.loads((S / 'report.json').read_text())['rows']}
by_linked = {r['linked']: r for r in rows.values() if r.get('linked')}

patches = []
for g in groups:
    expected_s = g['expected']
    actual_s = g['actual']
    exp_row = by_linked.get(expected_s)
    if not exp_row or not exp_row.get('masked_equal'):
        continue
    if not all(s['caller_masked_equal'] for s in g['sites']):
        continue
    if actual_s == '00000000':
        if not args.zeros:
            continue
        actual = 0
    else:
        act_row = by_linked.get(actual_s)
        if not act_row or not act_row.get('masked_equal'):
            continue
        original_row = rows.get(g['original_target'])
        if not original_row or not original_row.get('masked_equal'):
            continue
        actual = int(actual_s, 16)
    expected = int(expected_s, 16)
    for site in g['sites']:
        site_va = int(site['linked_site'], 16)
        off = pe.get_offset_from_rva(site_va - base)
        assert off is not None and image[off] == 0xe8, (site, off)
        before = site_va + 5 + struct.unpack_from('<i', image, off + 1)[0]
        assert before == actual, (site, hex(before), hex(actual))
        rel = expected - site_va - 5
        assert -0x80000000 <= rel < 0x80000000
        struct.pack_into('<i', image, off + 1, rel)
        after = site_va + 5 + struct.unpack_from('<i', image, off + 1)[0]
        assert after == expected
        patches.append({
            'site': '%08x' % site_va,
            'file_offset': off,
            'old_target': '%08x' % actual,
            'new_target': expected_s,
            'original_target': g['original_target'],
            'original_offset': site['original_offset'],
            'caller_masked_equal': site['caller_masked_equal'],
            'expected_masked_equal': bool(exp_row.get('masked_equal')),
            'actual_masked_equal': actual_s == '00000000' or bool(by_linked.get(actual_s, {}).get('masked_equal')),
        })

expected_count = 24 if args.zeros else 21
assert len(patches) == expected_count, (len(patches), expected_count)
changed = [i for i, (a, b) in enumerate(zip(raw, image)) if a != b]
allowed = {p['file_offset'] + i for p in patches for i in range(1, 5)}
assert set(changed) <= allowed, ([hex(x) for x in changed if x not in allowed][:20])

target = H / args.output
target.write_bytes(image)
name = Path(args.output).stem
manifest_path = H / 'auto' / (name + '-manifest.json')
manifest = {
    'name': name,
    'source': str(source),
    'source_sha256': SOURCE_SHA,
    'target': str(target),
    'output_sha256': hashlib.sha256(image).hexdigest(),
    'sites_patched': len(patches),
    'zero_sites_included': bool(args.zeros),
    'criteria': 'accepted masked-equality handler rule: masked-identical callers and target bodies; zero calls may target a masked-identical mapped function',
    'patches': patches,
}
manifest_path.write_text(json.dumps(manifest, indent=2), encoding='utf-8')
print(json.dumps({k: v for k, v in manifest.items() if k != 'patches'}, indent=2))
print('manifest', manifest_path)
