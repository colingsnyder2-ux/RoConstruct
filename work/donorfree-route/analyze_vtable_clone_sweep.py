"""Find safe vtable-slot retargets to byte-identical clone functions.

Read-only analysis over the hash-pinned linked audit. A slot is only considered
when the expected and current target spans are literally identical and every
relative call/jump stays inside its own cloned span. Layout-shifted slots and
IAT thunks are skipped. Writes auto/vtable-clone-sweep.json.
"""
import collections
import json
import pickle
import struct
import sys
from pathlib import Path

import capstone
import pefile
from capstone.x86 import X86_OP_IMM

H = Path(__file__).resolve().parent
sys.path.insert(0, str(H))
import make_stubs as ms  # noqa: E402

pefile.MAX_IMPORT_SYMBOLS = 100000
A = H / 'auto' / 'linked-audit-20261128'
S = H / 'auto' / 'sweep-max2-20261128'
candidate = H / 'run' / 'RobloxQTSweepMax2.exe'
expected_sha = '5cd29fe1632d3e32084876eaafcc4148f3366a8c4e6bd181742ead4a16dbe9cd'
import hashlib  # noqa: E402
assert hashlib.sha256(candidate.read_bytes()).hexdigest() == expected_sha

pe = pefile.PE(str(candidate), fast_load=True)
img = pe.get_memory_mapped_image()
base = pe.OPTIONAL_HEADER.ImageBase

addr, inv = {}, {}
for line in (H / 'linkexp' / 'qt.map').open(encoding='utf-8', errors='replace'):
    parts = line.split()
    if len(parts) >= 4 and ':' in parts[0]:
        try:
            a = int(parts[2], 16)
        except ValueError:
            continue
        addr.setdefault(parts[1], a)
        inv.setdefault(a, parts[1])

_, orig_tables = pickle.load((A / 'orig_vt.pkl').open('rb'))
slots_by_va = {row[0]: row[1] for row in orig_tables.values()}
analysis = {}
with (A / 'analysis.jsonl').open(encoding='utf-8') as fh:
    for line in fh:
        row = json.loads(line)
        analysis[row['addr']] = row
audit = json.loads((A / 'vtable-audit.json').read_text())
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True


def thunk_target(v):
    o = v - base
    if 0 <= o < len(img) - 6 and img[o:o + 2] == b'\xff\x25':
        return ('iat', struct.unpack_from('<I', img, o + 2)[0])
    return v


def transfer_targets(code, start):
    out = []
    for ins in md.disasm(code, start):
        if ins.group(capstone.CS_GRP_CALL) or ins.group(capstone.CS_GRP_JUMP):
            for op in ins.operands:
                if op.type == X86_OP_IMM:
                    out.append(op.imm & 0xffffffff)
    return out


patches = []
reasons = collections.Counter()
examples = collections.defaultdict(list)
seen = {}

for name, table in audit['mismatches'].items():
    vtable_va = addr.get(name)
    orig_va = int(table['orig'], 16)
    slots = slots_by_va.get(orig_va)
    if not vtable_va or not slots:
        reasons['missing_table'] += len(table['bad'])
        continue
    exp = dict(ms.data_relocs(orig_va, 4 * len(slots)))
    want = {thunk_target(addr[e]): k // 4 for k, e in exp.items() if e in addr}
    for index, actual_name, expected_name in table['bad']:
        index = int(index)
        slot_va = vtable_va + 4 * index
        if not (0 <= slot_va - base < len(img) - 4):
            reasons['slot_out_of_image'] += 1
            continue
        current = struct.unpack_from('<I', img, slot_va - base)[0]
        cur_t = thunk_target(current)
        if expected_name not in addr:
            reasons['expected_unmapped'] += 1
            continue
        exp_t = thunk_target(addr[expected_name])
        if isinstance(cur_t, tuple) or isinstance(exp_t, tuple):
            reasons['thunk_slot'] += 1
            continue
        if cur_t == exp_t:
            reasons['alias_same_target'] += 1
            continue
        if want.get(cur_t, index) != index:
            reasons['layout_shifted'] += 1
            continue
        if index >= len(slots):
            reasons['bad_slot_index'] += 1
            continue
        row = analysis.get('%08x' % slots[index])
        if not row or row.get('kind') != 'code' or not 0 < (row.get('size') or 0) <= 65536:
            reasons['expected_not_code'] += 1
            continue
        size = row['size']
        e_off, c_off = exp_t - base, cur_t - base
        if not (0 <= e_off <= len(img) - size and 0 <= c_off <= len(img) - size):
            reasons['body_unreadable'] += 1
            continue
        exp_bytes = bytes(img[e_off:e_off + size])
        cur_bytes = bytes(img[c_off:c_off + size])
        if exp_bytes != cur_bytes:
            reasons['body_differs'] += 1
            continue
        e_targets = transfer_targets(exp_bytes, exp_t)
        c_targets = transfer_targets(cur_bytes, cur_t)
        if len(e_targets) != len(c_targets):
            reasons['transfer_count_differs'] += 1
            continue
        unsafe = False
        for e_t, c_t in zip(e_targets, c_targets):
            if e_t == c_t:
                continue
            if not (exp_t <= e_t < exp_t + size and cur_t <= c_t < cur_t + size):
                unsafe = True
                break
        if unsafe:
            reasons['external_relative_transfer'] += 1
            continue
        file_off = pe.get_offset_from_rva(slot_va - base)
        if file_off is None:
            reasons['no_file_offset'] += 1
            continue
        if file_off in seen and seen[file_off] != exp_t:
            reasons['conflicting_patch'] += 1
            continue
        seen[file_off] = exp_t
        patches.append({
            'vtable': name,
            'index': index,
            'slot_va': '%08x' % slot_va,
            'file_offset': file_off,
            'from': '%08x' % cur_t,
            'to': '%08x' % exp_t,
            'expected_symbol': expected_name,
            'current_symbol': actual_name,
            'original_target': '%08x' % slots[index],
            'size': size,
            'safe_reason': 'identical bytes; direct transfers internal or absolute',
        })

out = {
    'candidate_sha256': hashlib.sha256(candidate.read_bytes()).hexdigest(),
    'candidate': str(candidate),
    'safe_patch_count': len(patches),
    'reason_counts': dict(sorted(reasons.items(), key=lambda kv: -kv[1])),
    'patches': patches,
}
path = S / 'vtable-clone-sweep.json'
path.write_text(json.dumps(out, indent=2), encoding='utf-8')
print(json.dumps({k: v for k, v in out.items() if k != 'patches'}, indent=2))
print('patches', len(patches), 'unique slots', len(seen), 'path', path)
