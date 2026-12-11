"""Build fresh, minimal hash-guarded plans for the nine ret-8 vtable slots.

This replaces neither the rejected dragfix plan nor the failed 334-patch
IDFIX World plan.  It patches only the nine slots whose original target is
func_00458e90 (ret 8) but whose rebuilt dword is the folded ret-4 stub.

Two independent bases are supported:

  IR6   : 005dd850 -> 0044cc10
  IDFIX : 005c4520 -> 004385d0

Every input hash, dword context, and target opcode is verified before a plan
is written.  The target hash is precomputed so apply_binding_repair.py can
enforce the result byte-for-byte.
"""
import hashlib
import json
import struct
from pathlib import Path

import pefile

H = Path(__file__).resolve().parent

BASES = {
    'ir6': {
        'exe': H / 'run' / 'RobloxQTSweepIR6.exe',
        'plan': H / 'auto' / 'ret8-slot-plan-ir6.json',
        'output': H / 'run' / 'RobloxQTRet8IR6.exe',
        'old': 0x005DD850,
        'new': 0x0044CC10,
        'offsets': [5138660, 5138684, 5138988, 5139568, 5139584,
                    5139808, 5139880, 5687864, 5726472],
    },
    'idfix': {
        'exe': H / 'run' / 'RobloxQTIDFIX.exe',
        'plan': H / 'auto' / 'ret8-slot-plan-idfix.json',
        'output': H / 'run' / 'RobloxQTRet8IDFIX.exe',
        'old': 0x005C4520,
        'new': 0x004385D0,
        'offsets': [4832484, 4832508, 4832812, 4833360, 4833376,
                    4833600, 4833672, 5367824, 5406384],
    },
}


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def va_bytes(raw, pe, va, size):
    base = pe.OPTIONAL_HEADER.ImageBase
    for section in pe.sections:
        start = base + section.VirtualAddress
        span = max(section.Misc_VirtualSize, section.SizeOfRawData)
        if start <= va < start + span:
            off = section.PointerToRawData + (va - start)
            return raw[off:off + size]
    raise RuntimeError('VA %08x is not in a section' % va)


def build(cfg):
    raw = cfg['exe'].read_bytes()
    pe = pefile.PE(str(cfg['exe']), fast_load=True)

    old_bytes = struct.pack('<I', cfg['old'])
    new_bytes = struct.pack('<I', cfg['new'])
    offsets = cfg['offsets']
    if len(offsets) != len(set(offsets)):
        raise RuntimeError('duplicate file offsets in %s' % cfg['exe'])
    for off in offsets:
        if raw[off:off + 4] != old_bytes:
            raise RuntimeError('context mismatch at %d in %s: %s != %s' %
                               (off, cfg['exe'], raw[off:off + 4].hex(), old_bytes.hex()))

    target_code = va_bytes(raw, pe, cfg['new'], 8)
    if target_code[:3] != b'\xc2\x08\x00':
        raise RuntimeError('new target %08x is not ret 8: %s' %
                           (cfg['new'], target_code.hex()))

    patched = bytearray(raw)
    patches = []
    for off in offsets:
        patches.append({'file_off': off,
                        'old': '%08x' % cfg['old'],
                        'new': '%08x' % cfg['new']})
        patched[off:off + 4] = new_bytes

    plan = {
        'name': 'minimal nine-slot ret-8 vtable repair',
        'input': str(cfg['exe'].relative_to(H)),
        'input_sha256': sha256(raw),
        'target_sha256': sha256(bytes(patched)),
        'old': '%08x' % cfg['old'],
        'new': '%08x' % cfg['new'],
        'new_opcode': target_code[:3].hex(),
        'patch_count': len(patches),
        'patches': patches,
    }
    cfg['plan'].write_text(json.dumps(plan, indent=2) + '\n', encoding='utf-8')
    return plan


def main():
    for name, cfg in BASES.items():
        plan = build(cfg)
        print('%s: patches=%d input=%s target=%s plan=%s' %
              (name, plan['patch_count'], plan['input_sha256'],
               plan['target_sha256'], cfg['plan'].relative_to(H)))


if __name__ == '__main__':
    main()
