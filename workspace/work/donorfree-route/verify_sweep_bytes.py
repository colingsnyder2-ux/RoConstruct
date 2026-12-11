"""Verify all 33 whole-sweep patches at their exact audited addresses."""
import hashlib
import json
import struct
from pathlib import Path

import pefile

pefile.MAX_IMPORT_SYMBOLS = 100000
H = Path(__file__).resolve().parent
A = H / 'auto' / 'linked-audit-20261128'
base_path = A / 'rebuilt.exe'
cand_path = H / 'run' / 'RobloxQTSweep.exe'
base = base_path.read_bytes()
cand = cand_path.read_bytes()
base_pe = pefile.PE(str(base_path))
cand_pe = pefile.PE(str(cand_path))
assert hashlib.sha256(base).hexdigest() == '2f52de7b6f9e3e13d3237b40f7d94257a90eab2f16b5da55f2b139d0809e3fa4'
assert hashlib.sha256(cand).hexdigest() == 'a68c187322bb31068f983acb6ea05695942bf87c4047e62a5a128a9113939abd'


def dword(pe, data, address):
    pos = pe.get_offset_from_rva(address - pe.OPTIONAL_HEADER.ImageBase)
    return struct.unpack_from('<I', data, pos)[0]


def slots(pe):
    return {(d.dll.decode().lower(), i.name.decode() if i.name else '#' + str(i.ordinal)): i.address
            for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports}


base_slots, cand_slots = slots(base_pe), slots(cand_pe)
verified = {'import_calls': [], 'direct_handlers': [], 'tokenizer': [], 'skipped': []}

# 23 import-call IAT slots.  The audited operand is the IAT VA, not a file offset.
report = json.loads((A / 'import-call-audit.json').read_text())
rows = {int(r['orig'], 16): r for r in json.loads((A / 'report.json').read_text())['rows']}
for item in report['examples']:
    row = rows[int(item['original_function'], 16)]
    expected = tuple(item['expected'])
    options = [cand_slots[expected]] if expected in cand_slots else []
    actual = tuple(item['actual']) if item.get('actual') else None
    address = int(row['linked'], 16) + int(item['offset'], 16)
    operand = address + 2
    if not row['masked_equal'] or len(options) != 1:
        assert dword(base_pe, base, operand) == dword(cand_pe, cand, operand)
        verified['skipped'].append({'call_instruction': '%08x' % address,
                                    'expected': expected, 'actual': actual})
        continue
    before = dword(base_pe, base, operand)
    after = dword(cand_pe, cand, operand)
    assert before == int(item['linked_slot'], 16), (item, '%08x' % before)
    assert after == options[0], (item, '%08x' % after)
    verified['import_calls'].append({'call_instruction': '%08x' % address,
                                    'linked_slot': item['linked_slot'],
                                    'from': list(actual) if actual else None,
                                    'to': list(expected)})

# 9 direct MFC handler calls.
group = next(g for g in json.loads((A / 'direct-groups.json').read_text())['groups']
             if g['original_target'] == '00401680')
expected_target = int(group['expected'], 16)
actual_target = int(group['actual'], 16)
for site in group['sites']:
    address = int(site['linked_site'], 16)
    call_before = address + 5 + struct.unpack('<i', struct.pack('<I', dword(base_pe, base, address + 1)))[0]
    call_after = address + 5 + struct.unpack('<i', struct.pack('<I', dword(cand_pe, cand, address + 1)))[0]
    assert call_before == actual_target, (site, '%08x' % call_before)
    assert call_after == expected_target, (site, '%08x' % call_after)
    verified['direct_handlers'].append({'call_site': '%08x' % address,
                                        'from': '%08x' % call_before,
                                        'to': '%08x' % call_after})

# 1 tokenizer data reference.
tok_instruction = 0x751aa0 + 213
before = dword(base_pe, base, tok_instruction + 2)
after = dword(cand_pe, cand, tok_instruction + 2)
assert before == base_slots[('msvcr90.dll', 'strtok_s')]
assert after == cand_slots[('msvcr90.dll', '_mbstok_s')]
verified['tokenizer'].append({'instruction': '%08x' % tok_instruction,
                              'operand': '%08x' % (tok_instruction + 2),
                              'from': ['msvcr90.dll', 'strtok_s'],
                              'to': ['msvcr90.dll', '_mbstok_s']})

assert len(verified['import_calls']) == 23
assert len(verified['direct_handlers']) == 9
assert len(verified['tokenizer']) == 1
assert len(verified['skipped']) == 1
diffs = sum(a != b for a, b in zip(base, cand))
result = {'baseline_sha256': hashlib.sha256(base).hexdigest(),
          'candidate_sha256': hashlib.sha256(cand).hexdigest(),
          'different_raw_bytes': diffs,
          'verified_patches': sum(len(verified[k]) for k in ('import_calls', 'direct_handlers', 'tokenizer')),
          **verified}
path = H / 'auto' / 'sweep-20261128' / 'byte-verification.json'
path.write_text(json.dumps(result, indent=2), encoding='utf-8')
print(json.dumps({k: v for k, v in result.items() if k not in ('import_calls', 'direct_handlers', 'tokenizer', 'skipped')}, indent=2))
print('import_calls=%d direct_handlers=%d tokenizer=%d skipped=%d' %
      (len(verified['import_calls']), len(verified['direct_handlers']),
       len(verified['tokenizer']), len(verified['skipped'])))
print(path)
