"""Test unmapped current targets against original and expected bodies with audit masking.

A group is a candidate for the accepted rule only if:
  * every call-site caller is masked-identical,
  * the original body is masked-identical at both expected and actual addresses,
  * relative call/jump targets in expected and actual resolve identically,
  * no absolute memory operands differ.

This extends the accepted masked-handler rule to unmapped candidate addresses;
it is still a static lead and needs a whole runtime sweep before acceptance.
"""
import json
import sys
from pathlib import Path

import capstone
import pefile
from capstone.x86 import X86_OP_IMM, X86_OP_MEM

H = Path(__file__).resolve().parent
folder = sys.argv[1] if len(sys.argv) > 1 else 'sweep-ir4z-20261128'
exe = sys.argv[2] if len(sys.argv) > 2 else 'run/RobloxQTSweepIR4Z.exe'
S = H / 'auto' / folder
A = H / 'auto' / 'linked-audit-20261128'
orig = pefile.PE(str(A / 'original.exe'), fast_load=True)
cand = pefile.PE(str(H / exe), fast_load=True)
analysis = {}
for line in (A / 'analysis.jsonl').open(encoding='utf-8'):
    row = json.loads(line)
    analysis[row['addr']] = row
groups = json.loads((S / 'direct-groups.json').read_text())['groups']
report = {r['orig']: r for r in json.loads((S / 'report.json').read_text())['rows']}
linked = {r['linked']: r for r in report.values() if r.get('linked')}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True


def body(pe, va, n):
    return pe.get_data(va - pe.OPTIONAL_HEADER.ImageBase, n)


def compare(original_va, candidate_va, row):
    n = row['size']
    before = body(orig, int(original_va, 16), n)
    after = body(cand, candidate_va, n)
    if len(before) != n or len(after) != n:
        return False, set(), []
    mask = set()
    for off in row.get('relocs', []):
        if isinstance(off, int) and 0 <= off < n:
            mask.update(range(off, min(off + 4, n)))
    insns = list(md.disasm(before, int(original_va, 16)))
    for i in insns:
        if i.group(capstone.CS_GRP_CALL) or i.group(capstone.CS_GRP_JUMP):
            if i.imm_size and i.imm_offset:
                off = i.address - int(original_va, 16) + i.imm_offset
                mask.update(range(off, min(off + i.imm_size, n)))
    equal = all(a == b or k in mask for k, (a, b) in enumerate(zip(before, after)))
    return equal, mask, insns


def targets(va, n):
    code = body(cand, va, n)
    return ['%08x' % (op.imm & 0xffffffff)
            for i in md.disasm(code, va)
            if i.group(capstone.CS_GRP_CALL) or i.group(capstone.CS_GRP_JUMP)
            for op in i.operands if op.type == X86_OP_IMM]


def absolute_targets(va, n):
    code = body(cand, va, n)
    return ['%08x' % (op.mem.disp & 0xffffffff)
            for i in md.disasm(code, va)
            for op in i.operands if op.type == X86_OP_MEM
            and not op.mem.base and not op.mem.index]

accepted = []
rejected = []
for g in groups:
    if g['actual'] == '00000000' or g['actual'] == g['expected']:
        continue
    if not all(s['caller_masked_equal'] for s in g['sites']):
        continue
    row = analysis.get(g['original_target'])
    expected = int(g['expected'], 16)
    actual = int(g['actual'], 16)
    if not row or not row.get('size'):
        continue
    expected_ok, _, _ = compare(g['original_target'], expected, row)
    actual_ok, _, _ = compare(g['original_target'], actual, row)
    if not (expected_ok and actual_ok):
        continue
    n = row['size']
    expected_targets, actual_targets = targets(expected, n), targets(actual, n)
    expected_abs, actual_abs = absolute_targets(expected, n), absolute_targets(actual, n)
    notes = []
    if expected_targets != actual_targets:
        notes.append('relative transfer targets differ')
    if expected_abs != actual_abs:
        notes.append('absolute memory targets differ')
    record = {
        'original_target': g['original_target'],
        'expected': g['expected'],
        'actual': g['actual'],
        'sites': [s['linked_site'] for s in g['sites']],
        'site_count': len(g['sites']),
        'size': n,
        'relative_targets_equal': expected_targets == actual_targets,
        'absolute_targets_equal': expected_abs == actual_abs,
        'notes': notes,
    }
    (accepted if not notes else rejected).append(record)

print('accepted candidates:', len(accepted), 'groups', sum(r['site_count'] for r in accepted), 'sites')
for r in sorted(accepted, key=lambda x: -x['site_count'])[:30]:
    print('  %s -> %s actual=%s sites=%d size=%d' %
          (r['original_target'], r['expected'], r['actual'], r['site_count'], r['size']))
    print('    sites:', ', '.join(r['sites']))
print('rejected byte-equivalent but address-sensitive:', len(rejected), 'groups',
      sum(r['site_count'] for r in rejected), 'sites')
for r in sorted(rejected, key=lambda x: -x['site_count'])[:20]:
    print('  %s -> %s actual=%s sites=%d %s' %
          (r['original_target'], r['expected'], r['actual'], r['site_count'], r['notes']))

out = S / 'unmapped-masked-candidates.json'
out.write_text(json.dumps({'accepted': accepted, 'rejected': rejected}, indent=2), encoding='utf-8')
print(out)
