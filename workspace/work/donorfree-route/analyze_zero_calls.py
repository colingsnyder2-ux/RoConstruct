"""Inspect the three zero direct-call targets for a safe repair."""
import json
from pathlib import Path

import capstone
import pefile
from capstone.x86 import X86_OP_IMM

H = Path(__file__).resolve().parent
S = H / 'auto' / 'sweep-ir2-20261128'
orig = pefile.PE(str(S / 'original.exe'))
built = pefile.PE(str(S / 'rebuilt.exe'))
rep = json.loads((S / 'report.json').read_text())
rows = {r['orig']: r for r in rep['rows']}
analysis = {r['addr']: r for r in map(json.loads, (S / 'analysis.jsonl').open())}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True


def body(pe, va, n):
    return pe.get_data(va - pe.OPTIONAL_HEADER.ImageBase, n)


def insns(pe, va, n):
    return list(md.disasm(body(pe, va, n), va))


for site in json.loads((S / 'full-audit.json').read_text())['direct_calls']['zero_sites']:
    f = site['original_function']
    off = site['offset']
    va = int(f, 16)
    dst = int(rows[f]['linked'], 16)
    n = analysis[f]['size']
    oi = next(i for i in insns(orig, va, n) if i.address == va + off)
    ci = next(i for i in insns(built, dst, n) if i.address == dst + off)
    tgt = '%08x' % (oi.operands[0].imm & 0xffffffff)
    row = rows.get(tgt)
    exp = int(row['linked'], 16) if row else None
    same_caller = body(orig, va, n)[off:off + oi.size] == body(built, dst, n)[off:off + ci.size]
    print('\nfunction', f, 'linked', hex(dst), 'offset', off)
    print(' original call:', oi.mnemonic, oi.op_str, 'target', tgt, 'map row', row)
    print(' candidate call:', ci.mnemonic, ci.op_str, 'bytes', body(built, dst + off, ci.size).hex())
    print(' instruction same bytes:', same_caller, 'expected linked', hex(exp) if exp else None)
    if exp:
        a = analysis.get(tgt, {})
        size = a.get('size') or 0
        if a.get('kind') == 'code' and 0 < size <= 65536:
            ob = body(orig, int(tgt, 16), size)
            eb = body(built, exp, size)
            print(' target bytes', size, 'identical', ob == eb)
            et = [x.imm & 0xffffffff for x in insns(orig, int(tgt, 16), size)
                  if x.group(capstone.CS_GRP_CALL) or x.group(capstone.CS_GRP_JUMP)
                  for x in x.operands if x.type == X86_OP_IMM]
            xt = [x.imm & 0xffffffff for x in insns(built, exp, size)
                  if x.group(capstone.CS_GRP_CALL) or x.group(capstone.CS_GRP_JUMP)
                  for x in x.operands if x.type == X86_OP_IMM]
            print(' target transfers', [hex(t) for t in et], 'candidate', [hex(t) for t in xt])
