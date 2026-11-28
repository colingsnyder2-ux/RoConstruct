"""Inspect address-sensitive differences in unmapped masked-equivalent groups.

For each group the current and expected candidate bodies are both masked-identical
to the original, but their resolved transfers differ.  This script prints the
original targets and maps candidate transfer targets back to original function
addresses, so we can see whether an internal transfer repair could align them.
"""
import json
import sys
from pathlib import Path

import capstone
import pefile
from capstone.x86 import X86_OP_IMM, X86_OP_MEM

H = Path(__file__).resolve().parent
folder = sys.argv[1] if len(sys.argv) > 1 else 'sweep-ir4z-20261128'
exe = sys.argv[2] if len(sys.argv) > 2 else 'run/RobloxQTSweepIR5Z.exe'
S = H / 'auto' / folder
A = H / 'auto' / 'linked-audit-20261128'
orig = pefile.PE(str(A / 'original.exe'), fast_load=True)
cand = pefile.PE(str(H / exe), fast_load=True)
analysis = {}
for line in (A / 'analysis.jsonl').open(encoding='utf-8'):
    row = json.loads(line)
    analysis[row['addr']] = row
report_rows = json.loads((S / 'report.json').read_text())['rows']
candidate_to_original = {r['linked']: r['orig'] for r in report_rows if r.get('linked')}
rejected = json.loads((S / 'unmapped-masked-candidates.json').read_text())['rejected']
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True


def body(pe, va, n):
    return pe.get_data(va - pe.OPTIONAL_HEADER.ImageBase, n)


def transfers(pe, va, n, map_back=False):
    code = body(pe, va, n)
    out = []
    for i in md.disasm(code, va):
        if i.group(capstone.CS_GRP_CALL) or i.group(capstone.CS_GRP_JUMP):
            for op in i.operands:
                if op.type == X86_OP_IMM:
                    target = '%08x' % (op.imm & 0xffffffff)
                    if map_back:
                        target = candidate_to_original.get(target, target)
                    out.append(('%08x' % i.address, i.mnemonic, target))
        for op in i.operands:
            if op.type == X86_OP_MEM and not op.mem.base and not op.mem.index:
                target = '%08x' % (op.mem.disp & 0xffffffff)
                if map_back:
                    target = candidate_to_original.get(target, target)
                out.append(('%08x' % i.address, 'abs', target))
    return out


for r in sorted(rejected, key=lambda x: -x['site_count']):
    size = r['size']
    original = int(r['original_target'], 16)
    expected = int(r['expected'], 16)
    actual = int(r['actual'], 16)
    o = transfers(orig, original, size)
    e = transfers(cand, expected, size, True)
    a = transfers(cand, actual, size, True)
    print('\n%s -> %s actual=%s sites=%d size=%d %s' %
          (r['original_target'], r['expected'], r['actual'], r['site_count'], size, r['notes']))
    print('  original:', o)
    print('  expected:', e)
    print('  actual  :', a)
