"""Inspect whether the remaining RectVisible import mismatch can be repaired safely."""
import hashlib
import json
import struct
from pathlib import Path

import capstone
import pefile
from capstone.x86 import X86_OP_MEM

H = Path(__file__).resolve().parent
A = H / 'auto' / 'linked-audit-20261128'
pefile.MAX_IMPORT_SYMBOLS = 100000
candidate = H / 'run' / 'RobloxQTSweepVT.exe'
sha = hashlib.sha256(candidate.read_bytes()).hexdigest()
assert sha == '779dec811de6e693eafe2a5cec048f1cca29932d59d0b945e3ea9b0b2a266980'

orig = pefile.PE(str(A / 'original.exe'))
cand = pefile.PE(str(candidate))
report = json.loads((A / 'report.json').read_text())
row = [x for x in report['rows'] if x['orig'] == '006ba6b0']
print('paired rows', row)
linked = row[0]['linked'] if row else None

def imports(pe):
    out = []
    for d in pe.DIRECTORY_ENTRY_IMPORT:
        dll = d.dll.decode().lower()
        for i in d.imports:
            name = i.name.decode() if i.name else '#' + str(i.ordinal)
            out.append({'dll': dll, 'name': name, 'iat': i.address,
                        'hint': i.hint, 'name_rva': i.name_offset,
                        'thunk_rva': i.thunk_rva, 'ordinal': i.import_by_ordinal})
    return out

oi = imports(orig)
ci = imports(cand)
print('orig RectVisible', [x for x in oi if x['name'] == 'RectVisible'])
print('cand GetMenuItemID', [x for x in ci if x['name'] == 'GetMenuItemID'])
print('gdi32 count orig/cand', sum(x['dll'] == 'gdi32.dll' for x in oi), sum(x['dll'] == 'gdi32.dll' for x in ci))
if linked:
    va = int(linked, 16)
    base = cand.OPTIONAL_HEADER.ImageBase
    code = cand.get_data(va - base, 64)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    print('candidate linked disasm', linked)
    for ins in md.disasm(code, va):
        print(' %08x %-8s %-30s' % (ins.address, ins.mnemonic, ins.op_str))
        for op in ins.operands:
            if op.type == X86_OP_MEM and not op.mem.base and not op.mem.index:
                t = op.mem.disp & 0xffffffff
                if t in {x['iat'] for x in ci}:
                    print('   IAT', [x for x in ci if x['iat'] == t])

# Data references to candidate unused gdi32 IAT slots (scan all analysis functions).
analysis = [json.loads(x) for x in (A / 'analysis.jsonl').open(encoding='utf-8')]
used = set()
for row in analysis:
    for x in row.get('data_refs', []) or []:
        try:
            used.add(int(x, 16) & 0xffffffff)
        except (ValueError, TypeError):
            pass
free = [x for x in ci if x['dll'] == 'gdi32.dll' and x['iat'] not in used and not x['ordinal']]
print('free-by-analysis gdi32 count', len(free))
for x in sorted(free, key=lambda y: -len(y['name']))[:20]:
    print(' ', x)
out = {
    'sha256': sha,
    'paired': row,
    'orig_rectvisible': [x for x in oi if x['name'] == 'RectVisible'],
    'candidate_getmenuitemid': [x for x in ci if x['name'] == 'GetMenuItemID'],
    'free_gdi32_slots': free,
}
(H / 'auto' / 'sweep-vt-20261128' / 'rectvisible-investigation.json').write_text(json.dumps(out, indent=2), encoding='utf-8')
