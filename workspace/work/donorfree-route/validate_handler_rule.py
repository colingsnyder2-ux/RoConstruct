"""Apply the strict masked rule to the already-accepted nine-handler patch."""
import json
from pathlib import Path

import capstone
import pefile
from capstone.x86 import X86_OP_IMM

H = Path(__file__).resolve().parent
S = H / 'auto' / 'linked-audit-20261128'
groups = json.loads((S / 'direct-groups.json').read_text())['groups']
rows = {r['orig']: r for r in json.loads((S / 'report.json').read_text())['rows']}
linked = {r['linked']: r for r in rows.values() if r.get('linked')}
analysis = {r['addr']: r for r in map(json.loads, (S / 'analysis.jsonl').open())}
pe = pefile.PE(str(S / 'original.exe'), fast_load=True)
img = pe.get_memory_mapped_image()
base = pe.OPTIONAL_HEADER.ImageBase
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True


def transfers(va, size):
    out = []
    for ins in md.disasm(img[va - base:va - base + size], va):
        if ins.group(capstone.CS_GRP_CALL) or ins.group(capstone.CS_GRP_JUMP):
            for op in ins.operands:
                if op.type == X86_OP_IMM:
                    out.append(op.imm & 0xffffffff)
    return out


g = next(x for x in groups if x['original_target'] == '00401680')
print('group', {k: g[k] for k in ('original_target', 'expected', 'actual', 'target_size')})
print('sites', len(g['sites']), 'all callers masked', all(s['caller_masked_equal'] for s in g['sites']))
for name, va in (('orig', int(g['original_target'], 16)),
                 ('actual', int(g['actual'], 16)),
                 ('expected', int(g['expected'], 16))):
    row = rows.get('%08x' % va) or linked.get('%08x' % va)
    rel = analysis.get(row['orig'], {}).get('relocs') if row else None
    t = transfers(va, g['target_size'])
    print(name, '%08x' % va, 'masked', row.get('masked_equal') if row else None,
          'relocs', rel, 'transfers', ['%08x' % x for x in t])
