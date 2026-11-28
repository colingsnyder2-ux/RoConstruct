"""Count all direct code and data references to selected import slots."""
import json
from pathlib import Path

import capstone
import pefile
from capstone.x86 import X86_OP_IMM, X86_OP_MEM

H = Path(__file__).resolve().parent
A = H / 'auto' / 'linked-audit-20261128'
pefile.MAX_IMPORT_SYMBOLS = 100000
pe = pefile.PE(str(H / 'run' / 'RobloxQTSweepVT.exe'))
base = pe.OPTIONAL_HEADER.ImageBase
imports = {}
for d in pe.DIRECTORY_ENTRY_IMPORT:
    dll = d.dll.decode().lower()
    for i in d.imports:
        imports[i.address] = (dll, i.name.decode() if i.name else '#' + str(i.ordinal))

selected = {0xaa3198: 'user32!GetMenuItemID'}
analysis = [json.loads(x) for x in (A / 'analysis.jsonl').open(encoding='utf-8')]
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True

code_hits = {k: [] for k in selected}
data_hits = {k: [] for k in selected}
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
                t = op.mem.disp & 0xffffffff
                if t in selected:
                    code_hits[t].append('%08x %s %s' % (ins.address, ins.mnemonic, ins.op_str))
            elif op.type == X86_OP_IMM:
                t = op.imm & 0xffffffff
                if t in selected:
                    code_hits[t].append('%08x %s %s' % (ins.address, ins.mnemonic, ins.op_str))
    for x in row.get('data_refs', []) or []:
        try:
            t = int(x, 16) & 0xffffffff
        except (TypeError, ValueError):
            continue
        if t in selected:
            data_hits[t].append('%08x' % va)

for slot, name in selected.items():
    print(name, '%08x' % slot, 'code refs', len(code_hits[slot]), code_hits[slot][:20])
    print('  data refs', len(data_hits[slot]), data_hits[slot][:20])
