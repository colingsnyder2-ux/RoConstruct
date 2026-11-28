"""Slot-by-slot vtable audit of an arbitrary candidate executable.

Usage:
  python vtable_audit_candidate.py EXE MAP OUTPUT.json

Same logic as full_vtable_audit.py, but writes to an explicit isolated output so
each candidate keeps its own pinned evidence.
"""
import json
import pickle
import struct
import sys
from pathlib import Path

import pefile

H = Path(__file__).resolve().parent
sys.path.insert(0, str(H))
import make_stubs as ms  # noqa: E402

if len(sys.argv) != 4:
    raise SystemExit('usage: vtable_audit_candidate.py EXE MAP OUTPUT.json')
exe, mp, out_path = sys.argv[1], sys.argv[2], Path(sys.argv[3])
q = pefile.PE(exe, fast_load=True)
img = q.get_memory_mapped_image()
b = q.OPTIONAL_HEADER.ImageBase
addr, inv, owner = {}, {}, {}
for line in open(mp, encoding='utf-8', errors='replace'):
    p = line.split()
    if len(p) >= 4 and ':' in p[0]:
        try:
            a = int(p[2], 16)
        except ValueError:
            continue
        addr.setdefault(p[1], a)
        inv.setdefault(a, p[1])
        owner.setdefault(p[1], p[-1])

_, vo = pickle.load((H / 'auto' / 'linked-audit-20261128' / 'orig_vt.pkl').open('rb'))


def thunk_target(v):
    o = v - b
    if 0 <= o < len(img) - 6 and img[o:o + 2] == b'\xff\x25':
        return ('iat', struct.unpack_from('<I', img, o + 2)[0])
    return v


out, nbad, ncmp, nshift = {}, 0, 0, 0
slotstats = {'mapped_slots': 0, 'known_expected': 0, 'unknown_expected': 0,
             'matching_expected': 0, 'different_expected': 0}
original_tables = [(k, v) for k, v in vo.items() if k[0].startswith(('.?AV', '.?AU'))]
mapped_original_addresses = set()

for (cls, off), ov in vo.items():
    if off != 0 or not cls.startswith(('.?AV', '.?AU')):
        continue
    name = '??_7' + cls[4:] + '6B@'
    if name not in addr:
        continue
    va, slots = ov[0], ov[1]
    mapped_original_addresses.add(va)
    exp = dict(ms.data_relocs(va, 4 * len(slots)))
    a = addr[name]
    want = {thunk_target(addr[e]): k // 4 for k, e in exp.items() if e in addr}
    shifted = 0
    bad = []
    for i in range(len(slots)):
        e = exp.get(4 * i)
        slotstats['mapped_slots'] += 1
        if not e or e not in addr:
            slotstats['unknown_expected'] += 1
            continue
        slotstats['known_expected'] += 1
        ours = struct.unpack_from('<I', img, a - b + 4 * i)[0]
        if thunk_target(ours) == thunk_target(addr[e]):
            slotstats['matching_expected'] += 1
        else:
            slotstats['different_expected'] += 1
        if thunk_target(ours) != thunk_target(addr[e]):
            bad.append([i, inv.get(ours, '%08x' % ours)[:90], e[:90]])
            shifted += want.get(thunk_target(ours), i) != i
    ncmp += 1
    if shifted >= 2:
        nshift += 1
    if bad:
        nbad += 1
        out[name] = dict(owner=owner.get(name), orig='%08x' % va, orig_slots=len(slots),
                         bad=bad[:8], nbad=len(bad), shifted=shifted)

nsec = 0
for name, a in sorted(addr.items()):
    if not name.startswith(('??_7', '??_S')) or '@@6B' not in name or name in out or name.endswith('@@6B@'):
        if not (name.startswith('??_S') and name.endswith('@@6B@')):
            continue
    suffix = name[4:]
    col = '??_R4' + suffix
    if col not in addr:
        continue
    off = struct.unpack_from('<I', img, addr[col] - b + 4)[0]
    cls = suffix[:suffix.index('@@6B') + 2]
    ov = vo.get(('.?AV' + cls, off)) or vo.get(('.?AU' + cls, off))
    if not ov:
        continue
    va, slots = ov[0], ov[1]
    mapped_original_addresses.add(va)
    exp = dict(ms.data_relocs(va, 4 * len(slots)))
    want = {thunk_target(addr[e]): k // 4 for k, e in exp.items() if e in addr}
    bad, shifted = [], 0
    for i in range(len(slots)):
        e = exp.get(4 * i)
        slotstats['mapped_slots'] += 1
        if not e or e not in addr:
            slotstats['unknown_expected'] += 1
            continue
        slotstats['known_expected'] += 1
        ours = struct.unpack_from('<I', img, a - b + 4 * i)[0]
        if thunk_target(ours) == thunk_target(addr[e]):
            slotstats['matching_expected'] += 1
        else:
            slotstats['different_expected'] += 1
        if thunk_target(ours) != thunk_target(addr[e]):
            bad.append([i, inv.get(ours, '%08x' % ours)[:90], e[:90]])
            shifted += want.get(thunk_target(ours), i) != i
    ncmp += 1
    nsec += 1
    if shifted >= 2:
        nshift += 1
    if bad:
        nbad += 1
        out[name] = dict(owner=owner.get(name), orig='%08x' % va, orig_slots=len(slots),
                         bad=bad[:8], nbad=len(bad), shifted=shifted, subobject=off)

result = {
    'original_tables': len(original_tables),
    'original_unique_table_addresses': len({v[0] for _, v in original_tables}),
    'mapped_unique_original_addresses': len(mapped_original_addresses),
    'original_slots': sum(len(v[1]) for _, v in original_tables),
    'mapped_tables': ncmp,
    'secondary_mapped_tables': nsec,
    'tables_with_differences': nbad,
    'tables_with_two_or_more_shifted_slots': nshift,
    'slots': slotstats,
    'mismatches': out,
    'limits': 'Expected addresses use inferred data relocations and linked names; matching slots do not prove expected bindings, object layout or runtime state.',
}
out_path.write_text(json.dumps(result, indent=1), encoding='utf-8')
print('secondary/local vtables compared:', nsec)
print('vtables compared', ncmp, 'with wrong slots', nbad, 'layout-shifted', nshift)
print(json.dumps(slotstats, indent=2))
print(out_path)
