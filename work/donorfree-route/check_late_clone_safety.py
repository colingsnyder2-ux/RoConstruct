"""Apply the established clone-safety rule to late-emerging identical target pairs."""
import json
from pathlib import Path

import capstone
import pefile
from capstone.x86 import X86_OP_IMM

H = Path(__file__).resolve().parent
pefile.MAX_IMPORT_SYMBOLS = 100000
pe = pefile.PE(str(H / 'run' / 'RobloxQTSweepIR.exe'))
base = pe.OPTIONAL_HEADER.ImageBase
groups = json.loads((H / 'auto' / 'sweep-ir-20261128' / 'direct-groups.json').read_text())['groups']
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True


def transfers(va, size):
    code = pe.get_data(va - base, size)
    out = []
    for i in md.disasm(code, va):
        if i.group(capstone.CS_GRP_CALL) or i.group(capstone.CS_GRP_JUMP):
            for op in i.operands:
                if op.type == X86_OP_IMM:
                    out.append((i.address, i.mnemonic, op.imm & 0xffffffff))
    return out


for g in groups:
    if not (g.get('actual_bytes_match_expected') and g.get('sites')):
        continue
    if not all(s.get('caller_masked_equal') for s in g['sites']):
        continue
    expected = int(g['expected'], 16)
    actual = int(g['actual'], 16)
    size = g['target_size']
    e = transfers(expected, size)
    a = transfers(actual, size)
    e_external = [t for t in e if not (expected <= t[2] < expected + size)]
    a_external = [t for t in a if not (actual <= t[2] < actual + size)]
    same_bytes = pe.get_data(expected - base, size) == pe.get_data(actual - base, size)
    print(g['original_target'], 'expected', g['expected'], 'actual', g['actual'],
          'size', size, 'bytes_equal', same_bytes)
    print(' expected transfers', [(hex(x), m, hex(t)) for x, m, t in e])
    print(' actual transfers', [(hex(x), m, hex(t)) for x, m, t in a])
    print(' external expected', [(hex(x), m, hex(t)) for x, m, t in e_external])
    print(' external actual', [(hex(x), m, hex(t)) for x, m, t in a_external])
    print(' safe by established rule:', same_bytes and not e_external and not a_external)
