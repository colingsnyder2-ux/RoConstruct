"""Check whether the remaining gdi32/RectVisible import can be fixed safely."""
import collections
import json
from pathlib import Path

import capstone
import pefile
from capstone.x86 import X86_OP_MEM

H = Path(__file__).resolve().parent
A = H / 'auto' / 'linked-audit-20261128'
pefile.MAX_IMPORT_SYMBOLS = 100000
exe = H / 'run' / 'RobloxQTSweepVT.exe'
pe = pefile.PE(str(exe), fast_load=True)
pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
base = pe.OPTIONAL_HEADER.ImageBase
analysis = [json.loads(x) for x in (A / 'analysis.jsonl').open(encoding='utf-8')]
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True

gdi = []
for d in pe.DIRECTORY_ENTRY_IMPORT:
    dll = d.dll.decode().lower()
    if dll != 'gdi32.dll':
        continue
    for i in d.imports:
        name = i.name.decode() if i.name else '#' + str(i.ordinal)
        gdi.append({'name': name, 'iat': i.address,
                    'name_rva': i.name_offset if i.name else None,
                    'hint_name_table_rva': i.hint_name_table_rva if i.name else None})

# Count absolute memory references to each gdi32 IAT slot in mapped candidate code.
uses = collections.Counter()
use_sites = collections.defaultdict(list)
for row in analysis:
    if row.get('kind') != 'code' or not 0 < (row.get('size') or 0) <= 65536:
        continue
    va = int(row['addr'], 16)
    data = pe.get_data(va - base, row['size'])
    if data is None:
        continue
    for ins in md.disasm(data, va):
        for op in ins.operands:
            if op.type == X86_OP_MEM and not op.mem.base and not op.mem.index:
                target = op.mem.disp & 0xffffffff
                if target in {g['iat'] for g in gdi}:
                    uses[target] += 1
                    if len(use_sites[target]) < 5:
                        use_sites[target].append('%08x' % ins.address)

for g in gdi:
    g['code_refs'] = uses[g['iat']]
    g['sample_sites'] = use_sites[g['iat']]
print('gdi32 imports', len(gdi))
for g in sorted(gdi, key=lambda x: (x['code_refs'], x['name'])):
    print('%-24s iat=%08x refs=%d %s' % (g['name'], g['iat'], g['code_refs'], g['sample_sites']))
out = {'candidate': str(exe), 'gdi32_imports': gdi,
       'expected': 'gdi32.dll/RectVisible',
       'candidate_slot': '00aa3198',
       'candidate_slot_name': 'user32.dll/GetMenuItemID'}
path = H / 'auto' / 'sweep-vt-20261128' / 'import-slot-probe.json'
path.write_text(json.dumps(out, indent=2), encoding='utf-8')
print(path)
