"""Check whether byte-identical clone targets contain address-sensitive relative transfers."""
import json
from pathlib import Path

import capstone
import pefile
from capstone.x86 import X86_OP_IMM, X86_OP_MEM

H = Path(__file__).resolve().parent
A = H / 'auto' / 'linked-audit-20261128'
pe = pefile.PE(str(H / 'run' / 'RobloxQTSweep.exe'))
analysis = {}
for line in (A / 'analysis.jsonl').open(encoding='utf-8'):
    row = json.loads(line)
    analysis[row['addr']] = row
groups = [g for g in json.loads((A / 'direct-groups.json').read_text())['groups']
          if g['actual_bytes_match_expected'] and g['sites']
          and all(s['caller_masked_equal'] for s in g['sites'])]
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True


def body(address, size):
    return pe.get_data(address - pe.OPTIONAL_HEADER.ImageBase, size)


def transfer_targets(instructions):
    return ['%08x' % (op.imm & 0xffffffff)
            for i in instructions
            if i.group(capstone.CS_GRP_CALL) or i.group(capstone.CS_GRP_JUMP)
            for op in i.operands if op.type == X86_OP_IMM]


out = []
for g in groups:
    size = analysis.get(g['original_target'], {}).get('size') or 0
    expected = int(g['expected'], 16)
    actual = int(g['actual'], 16)
    ebytes, abytes = body(expected, size), body(actual, size)
    assert ebytes == abytes, g
    expected_insns = list(md.disasm(ebytes, expected))
    actual_insns = list(md.disasm(abytes, actual))
    e_targets, a_targets = transfer_targets(expected_insns), transfer_targets(actual_insns)
    abs_mem = sum(1 for i in expected_insns for op in i.operands
                  if op.type == X86_OP_MEM and not op.mem.base and not op.mem.index)
    notes = []
    if e_targets != a_targets:
        notes.append({'reason': 'resolved call/jmp targets differ',
                      'expected': e_targets, 'actual': a_targets})
    out.append({'original_target': g['original_target'], 'expected': g['expected'],
                'actual': g['actual'], 'size': size, 'sites': len(g['sites']),
                'absolute_memory_operands': abs_mem,
                'direct_transfer_targets': e_targets,
                'address_sensitive_transfers': notes})

path = H / 'auto' / 'sweep-max-20261128' / 'clone-safety.json'
path.write_text(json.dumps(out, indent=2), encoding='utf-8')
for r in out:
    print(r['original_target'], 'sites', r['sites'], 'size', r['size'],
          'abs_mem', r['absolute_memory_operands'],
          'address_sensitive', len(r['address_sensitive_transfers']),
          'transfers', len(r['direct_transfer_targets']))
print(path)
