"""Build a named hash-guarded subset of the nine IR6 ret-8 slot repairs.

Usage: python make_ret8_subset.py NAME 1,2,3
Slot numbers are the nine offsets in auto/ret8-slot-plan-ir6.json, in order.
"""
import hashlib
import json
import struct
import sys
from pathlib import Path

H = Path(__file__).resolve().parent
BASE = H / 'run' / 'RobloxQTSweepIR6.exe'
FULL = json.loads((H / 'auto' / 'ret8-slot-plan-ir6.json').read_text(encoding='utf-8'))


def sha(b):
    return hashlib.sha256(b).hexdigest()


def main():
    if len(sys.argv) != 3:
        raise SystemExit('usage: make_ret8_subset.py NAME 1,2,3')
    name, spec = sys.argv[1], sys.argv[2]
    picks = [int(x) for x in spec.split(',') if x]
    if not picks or any(i < 1 or i > 9 for i in picks):
        raise SystemExit('slot numbers must be 1..9')
    raw = BASE.read_bytes()
    if sha(raw) != FULL['input_sha256']:
        raise SystemExit('IR6 base hash drifted')
    patches = [FULL['patches'][i - 1] for i in sorted(set(picks))]
    out = bytearray(raw)
    for p in patches:
        off = int(p['file_off'])
        want = struct.pack('<I', int(p['old'], 16))
        if raw[off:off + 4] != want:
            raise SystemExit('context mismatch at %d' % off)
        out[off:off + 4] = struct.pack('<I', int(p['new'], 16))
    plan = {
        'name': 'IR6 ret-8 subset %s slots %s' % (name, spec),
        'input_sha256': sha(raw),
        'target_sha256': sha(bytes(out)),
        'old': FULL['old'], 'new': FULL['new'],
        'patch_count': len(patches), 'patches': patches,
    }
    plan_path = H / 'auto' / ('ret8-subset-%s-plan.json' % name)
    exe_path = H / 'run' / ('RobloxQTRet8Subset%s.exe' % name)
    plan_path.write_text(json.dumps(plan, indent=2) + '\n', encoding='utf-8')
    exe_path.write_bytes(out)
    print(json.dumps({'plan': str(plan_path), 'exe': str(exe_path),
                      'slots': picks, 'target_sha256': plan['target_sha256']}, indent=2))


if __name__ == '__main__':
    main()
