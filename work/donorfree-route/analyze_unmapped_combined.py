"""Combine masked body equality with normalized transfer equality.

A retarget is behavior-preserving when either:
  strong: the original body is masked-identical at both current and expected
          addresses, and every normalized transfer in both resolves to the
          same original function/global as the original body;
  redirect-only: the original body is masked-identical at both addresses and
          the expected and current bodies have identical normalized transfers,
          even when those transfers differ from the original (the IR4 wrapper
          case).

All call sites must have masked-identical caller bodies.  These are static
leads only; each still needs a whole runtime sweep before acceptance.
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
report = {r['orig']: r for r in report_rows}
linked = {r['linked']: r for r in report_rows if r.get('linked')}
candidate_to_original = {r['linked']: r['orig'] for r in report_rows if r.get('linked')}
groups = json.loads((S / 'direct-groups.json').read_text())['groups']
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True


def body(pe, va, n):
    return pe.get_data(va - pe.OPTIONAL_HEADER.ImageBase, n)


def masked_equal(original_va, candidate_va, row):
    n = row['size']
    before, after = body(orig, original_va, n), body(cand, candidate_va, n)
    if len(before) != n or len(after) != n:
        return False
    mask = set()
    for off in row.get('relocs', []):
        if isinstance(off, int) and 0 <= off < n:
            mask.update(range(off, min(off + 4, n)))
    for i in md.disasm(before, original_va):
        if i.group(capstone.CS_GRP_CALL) or i.group(capstone.CS_GRP_JUMP):
            if i.imm_size and i.imm_offset:
                off = i.address - original_va + i.imm_offset
                mask.update(range(off, min(off + i.imm_size, n)))
    return all(a == b or k in mask for k, (a, b) in enumerate(zip(before, after)))


def norm_target(target, func_va, n, is_original):
    t = int(target, 16)
    if func_va <= t < func_va + n:
        return 'local:+%x' % (t - func_va)
    if not is_original:
        mapped = candidate_to_original.get('%08x' % t)
        if mapped:
            m = int(mapped, 16)
            return 'local:+%x' % (m - func_va) if func_va <= m < func_va + n else 'orig:' + mapped
        return 'cand:' + '%08x' % t
    return 'orig:' + '%08x' % t


def transfers(pe, va, original_function, n, is_original):
    out = []
    for i in md.disasm(body(pe, va, n), va):
        kind = 'call' if i.group(capstone.CS_GRP_CALL) else ('jmp' if i.group(capstone.CS_GRP_JUMP) else None)
        for op in i.operands:
            if kind and op.type == X86_OP_IMM:
                out.append((kind, norm_target('%08x' % (op.imm & 0xffffffff),
                                              int(original_function, 16), n, is_original)))
            if op.type == X86_OP_MEM and not op.mem.base and not op.mem.index:
                disp = op.mem.disp & 0xffffffff
                if disp == 0:
                    out.append(('abs', 'zero'))
                elif is_original:
                    out.append(('abs', 'orig:%08x' % disp))
                else:
                    mapped = candidate_to_original.get('%08x' % disp)
                    out.append(('abs', 'orig:' + mapped if mapped else 'cand:%08x' % disp))
    return out


strong, redirect_only, rejected = [], [], []
for g in groups:
    if g['actual'] == '00000000' or g['actual'] == g['expected']:
        continue
    if not all(s['caller_masked_equal'] for s in g['sites']):
        continue
    row = analysis.get(g['original_target'])
    if not row or not row.get('size'):
        continue
    n = row['size']
    orig_va = int(g['original_target'], 16)
    exp_va, act_va = int(g['expected'], 16), int(g['actual'], 16)
    if not (masked_equal(orig_va, exp_va, row) and masked_equal(orig_va, act_va, row)):
        continue
    o = transfers(orig, orig_va, g['original_target'], n, True)
    e = transfers(cand, exp_va, g['original_target'], n, False)
    a = transfers(cand, act_va, g['original_target'], n, False)
    record = {
        'original_target': g['original_target'],
        'expected': g['expected'],
        'actual': g['actual'],
        'sites': [s['linked_site'] for s in g['sites']],
        'site_count': len(g['sites']),
        'size': n,
        'original': o,
        'expected_transfers': e,
        'actual_transfers': a,
    }
    if e == o and a == o:
        strong.append(record)
    elif e == a:
        redirect_only.append(record)
    else:
        rejected.append(record)

for name, records in [('strong', strong), ('redirect_only', redirect_only)]:
    print('%s: %d groups, %d sites' % (name, len(records), sum(r['site_count'] for r in records)))
    for r in sorted(records, key=lambda x: -x['site_count']):
        print('  %s -> %s actual=%s sites=%d size=%d' %
              (r['original_target'], r['expected'], r['actual'], r['site_count'], r['size']))
        print('    sites:', ', '.join(r['sites']))
        print('    expected transfers:', r['expected_transfers'])
print('rejected:', len(rejected), 'groups', sum(r['site_count'] for r in rejected), 'sites')
out = S / 'unmapped-combined-candidates.json'
out.write_text(json.dumps({'strong': strong, 'redirect_only': redirect_only, 'rejected': rejected}, indent=2), encoding='utf-8')
print(out)
