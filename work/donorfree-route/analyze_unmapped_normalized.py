"""Re-test unmapped groups with normalized transfer targets.

Internal branches are compared as offsets from the function start.  External
call/jump and absolute memory targets are mapped from candidate addresses back
to original function addresses when the report provides that mapping.  This
avoids treating a simple image-base shift as an address-sensitive difference.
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
groups = json.loads((S / 'direct-groups.json').read_text())['groups']
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True


def body(pe, va, n):
    return pe.get_data(va - pe.OPTIONAL_HEADER.ImageBase, n)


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


strong = []
redirect_only = []
rejected = []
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
    exp_va = int(g['expected'], 16)
    act_va = int(g['actual'], 16)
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
        'expected': e,
        'actual': a,
    }
    if e == o and a == o:
        strong.append(record)
    elif e == a:
        redirect_only.append(record)
    else:
        rejected.append(record)

print('strong (both semantically original):', len(strong), 'groups', sum(r['site_count'] for r in strong), 'sites')
for r in sorted(strong, key=lambda x: -x['site_count'])[:30]:
    print('  %s -> %s actual=%s sites=%d size=%d' %
          (r['original_target'], r['expected'], r['actual'], r['site_count'], r['size']))
print('redirect-only (expected and actual equal):', len(redirect_only), 'groups',
      sum(r['site_count'] for r in redirect_only), 'sites')
for r in sorted(redirect_only, key=lambda x: -x['site_count'])[:30]:
    print('  %s -> %s actual=%s sites=%d size=%d' %
          (r['original_target'], r['expected'], r['actual'], r['site_count'], r['size']))
    print('    expected:', r['expected'])
print('rejected:', len(rejected), 'groups', sum(r['site_count'] for r in rejected), 'sites')

out = S / 'unmapped-normalized-candidates.json'
out.write_text(json.dumps({'strong': strong, 'redirect_only': redirect_only, 'rejected': rejected}, indent=2), encoding='utf-8')
print(out)
