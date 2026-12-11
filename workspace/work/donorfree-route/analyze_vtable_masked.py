"""Find vtable-slot retargets supported by masked body and transfer equality.

Mirror the accepted direct-call masked-handler rule for vtable slots:
  * the original slot target body is masked-identical at the expected and actual
    candidate addresses;
  * all callers are vtable data slots, so no caller body is required;
  * strong: normalized transfers of expected and actual both match original;
  * redirect-only: expected and actual normalized transfers match each other.

Layout-shifted and IAT-thunk slots are skipped conservatively. Static leads only;
each patched candidate still needs a whole runtime sweep.
"""
import collections
import json
import pickle
import struct
import sys
from pathlib import Path

import capstone
import pefile
from capstone.x86 import X86_OP_IMM, X86_OP_MEM

H = Path(__file__).resolve().parent
sys.path.insert(0, str(H))
import make_stubs as ms  # noqa: E402

A = H / 'auto' / 'linked-audit-20261128'
folder = sys.argv[1] if len(sys.argv) > 1 else 'sweep-ir5z-20261128'
exe = sys.argv[2] if len(sys.argv) > 2 else 'run/RobloxQTSweepIR5Z.exe'
S = H / 'auto' / folder

pefile.MAX_IMPORT_SYMBOLS = 100000
orig = pefile.PE(str(A / 'original.exe'), fast_load=True)
cand = pefile.PE(str(H / exe), fast_load=True)
img = cand.get_memory_mapped_image()
base = cand.OPTIONAL_HEADER.ImageBase

addr = {}
for line in (H / 'linkexp' / 'qt.map').open(encoding='utf-8', errors='replace'):
    parts = line.split()
    if len(parts) >= 4 and ':' in parts[0]:
        try:
            a = int(parts[2], 16)
        except ValueError:
            continue
        addr.setdefault(parts[1], a)

_, orig_tables = pickle.load((A / 'orig_vt.pkl').open('rb'))
slots_by_va = {row[0]: row[1] for row in orig_tables.values()}
analysis = {}
for line in (A / 'analysis.jsonl').open(encoding='utf-8'):
    row = json.loads(line)
    analysis[row['addr']] = row
audit = json.loads((A / 'vtable-audit.json').read_text())
report_rows = json.loads((S / 'report.json').read_text())['rows']
candidate_to_original = {r['linked']: r['orig'] for r in report_rows if r.get('linked')}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True


def body(pe, va, n):
    return pe.get_data(va - pe.OPTIONAL_HEADER.ImageBase, n)


def thunk_target(v):
    o = v - base
    if 0 <= o < len(img) - 6 and img[o:o + 2] == b'\xff\x25':
        return None
    return v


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
reasons = collections.Counter()
for name, table in audit['mismatches'].items():
    vtable_va = addr.get(name)
    orig_va = int(table['orig'], 16)
    slots = slots_by_va.get(orig_va)
    if not vtable_va or not slots:
        reasons['missing_table'] += len(table['bad'])
        continue
    exp_relocs = dict(ms.data_relocs(orig_va, 4 * len(slots)))
    want = {thunk_target(addr[e]): k // 4 for k, e in exp_relocs.items() if e in addr}
    for index, actual_name, expected_name in table['bad']:
        index = int(index)
        slot_va = vtable_va + 4 * index
        if not (0 <= slot_va - base < len(img) - 4):
            reasons['slot_out_of_image'] += 1
            continue
        current = struct.unpack_from('<I', img, slot_va - base)[0]
        cur_t, exp_t = thunk_target(current), thunk_target(addr.get(expected_name, 0))
        if expected_name not in addr or not cur_t or not exp_t:
            reasons['thunk_or_unmapped'] += 1
            continue
        if cur_t == exp_t:
            reasons['alias_same_target'] += 1
            continue
        if want.get(cur_t, index) != index or want.get(exp_t, index) != index:
            reasons['layout_shifted'] += 1
            continue
        if index >= len(slots):
            reasons['bad_slot_index'] += 1
            continue
        original_target = '%08x' % slots[index]
        row = analysis.get(original_target)
        if not row or row.get('kind') != 'code' or not 0 < (row.get('size') or 0) <= 65536:
            reasons['original_not_code'] += 1
            continue
        orig_va_target = int(original_target, 16)
        n = row['size']
        if not (0 <= cur_t - base <= len(img) - n and 0 <= exp_t - base <= len(img) - n):
            reasons['body_unreadable'] += 1
            continue
        if not (masked_equal(orig_va_target, exp_t, row) and
                masked_equal(orig_va_target, cur_t, row)):
            reasons['body_not_masked_equal'] += 1
            continue
        o = transfers(orig, orig_va_target, original_target, n, True)
        e = transfers(cand, exp_t, original_target, n, False)
        a = transfers(cand, cur_t, original_target, n, False)
        record = {
            'vtable': name, 'index': index,
            'slot_va': '%08x' % slot_va,
            'file_offset': cand.get_offset_from_rva(slot_va - base),
            'from': '%08x' % cur_t, 'to': '%08x' % exp_t,
            'expected_symbol': expected_name, 'current_symbol': actual_name,
            'original_target': original_target, 'size': n,
            'original_transfers': o,
            'expected_transfers': e, 'actual_transfers': a,
        }
        if e == o and a == o:
            strong.append(record)
        elif e == a:
            redirect_only.append(record)
        else:
            rejected.append(record)

print('reasons:', dict(reasons))
for label, records in (('strong', strong), ('redirect_only', redirect_only)):
    print('%s: %d slots' % (label, len(records)))
    for r in records:
        print('  %s[%d] %s -> %s orig=%s size=%d' %
              (r['vtable'], r['index'], r['from'], r['to'], r['original_target'], r['size']))
        print('    expected transfers:', r['expected_transfers'])
print('rejected:', len(rejected), 'slots')
out = S / 'vtable-masked-candidates.json'
out.write_text(json.dumps({'strong': strong, 'redirect_only': redirect_only,
                           'rejected': rejected, 'reasons': dict(reasons)}, indent=2), encoding='utf-8')
print(out)
