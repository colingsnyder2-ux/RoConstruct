"""Validate masked-equality direct-call groups under the accepted handler rule.

Safety rule (same as the accepted nine-handler patch):
  - every call-site caller body is masked-identical
  - original, actual and expected target bodies are masked-identical
  - relocation offsets line up
  - relative call/jump transfers stay inside the cloned body (no external relative transfer)

Zero-target groups are reported separately because they have no actual body; they
are only candidates if the expected body has the same relocations as the original
and all relative transfers are internal/absolute.
"""
import json
from pathlib import Path

import capstone
import pefile
from capstone.x86 import X86_OP_IMM

H = Path(__file__).resolve().parent
S = H / 'auto' / 'sweep-ir2-20261128'
groups = json.loads((S / 'direct-groups.json').read_text())['groups']
rows = {r['orig']: r for r in json.loads((S / 'report.json').read_text())['rows']}
linked = {r['linked']: r for r in rows.values() if r.get('linked')}
analysis = {r['addr']: r for r in map(json.loads, (S / 'analysis.jsonl').open())}
pe = pefile.PE(str(S / 'rebuilt.exe'), fast_load=True)
img = pe.get_memory_mapped_image()
base = pe.OPTIONAL_HEADER.ImageBase
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True


def body(va, size):
    return img[va - base:va - base + size]


def transfers(va, size):
    out = []
    for ins in md.disasm(body(va, size), va):
        if ins.group(capstone.CS_GRP_CALL) or ins.group(capstone.CS_GRP_JUMP):
            for op in ins.operands:
                if op.type == X86_OP_IMM:
                    out.append(op.imm & 0xffffffff)
    return out


def internal_only(va, size, targets):
    bad = []
    for t in targets:
        if t == va or t == base:
            continue
        if not (va <= t < va + size):
            bad.append(t)
    return not bad, ['%08x' % x for x in bad]


def info(va):
    r = rows.get('%08x' % va) or linked.get('%08x' % va)
    return r


qualified = []
zero_candidates = []
reject = []
for g in groups:
    orig_s = g['original_target']
    actual_s = g['actual']
    expected_s = g['expected']
    o = rows.get(orig_s)
    a = linked.get(actual_s) if actual_s != '00000000' else None
    e = linked.get(expected_s)
    callers_ok = all(s['caller_masked_equal'] for s in g['sites'])
    if not (o and e and o.get('masked_equal') and e.get('masked_equal') and callers_ok):
        continue
    size = g['target_size']
    oa = analysis.get(orig_s, {}).get('relocs')
    ea = analysis.get(e.get('orig', ''), {}).get('relocs')
    reloc_ok = oa == ea
    e_va = int(expected_s, 16)
    e_t = transfers(e_va, size)
    e_ok, e_bad = internal_only(e_va, size, e_t)
    if actual_s == '00000000':
        if reloc_ok and e_ok:
            zero_candidates.append((g, oa, len(e_t)))
        else:
            reject.append((g, 'zero reloc_ok=%s transfers_ok=%s bad=%s' % (reloc_ok, e_ok, e_bad)))
        continue
    if not (a and a.get('masked_equal')):
        reject.append((g, 'actual not masked'))
        continue
    aa = analysis.get(a.get('orig', ''), {}).get('relocs')
    reloc_ok = reloc_ok and aa == oa
    a_va = int(actual_s, 16)
    a_ok, a_bad = internal_only(a_va, size, transfers(a_va, size))
    if reloc_ok and a_ok and e_ok:
        qualified.append((g, oa, len(e_t)))
    else:
        reject.append((g, 'reloc=%s actual=%s %s expected=%s %s' %
                       (reloc_ok, a_ok, a_bad, e_ok, e_bad)))

print('qualified nonzero groups', len(qualified), 'sites', sum(len(g['sites']) for g, _, _ in qualified))
for g, relocs, ntrans in sorted(qualified, key=lambda x: -len(x[0]['sites'])):
    print(' %s -> %s actual=%s sites=%d size=%d relocs=%s transfers=%d' %
          (g['original_target'], g['expected'], g['actual'], len(g['sites']),
           g['target_size'], relocs, ntrans))
print('\nzero candidates', len(zero_candidates), 'sites', sum(len(g['sites']) for g, _, _ in zero_candidates))
for g, relocs, ntrans in zero_candidates:
    print(' %s -> %s sites=%d size=%d relocs=%s transfers=%d' %
          (g['original_target'], g['expected'], len(g['sites']), g['target_size'], relocs, ntrans))
print('\nrejected', len(reject))
for g, why in reject[:30]:
    print(' %s -> %s actual=%s sites=%d: %s' %
          (g['original_target'], g['expected'], g['actual'], len(g['sites']), why))
