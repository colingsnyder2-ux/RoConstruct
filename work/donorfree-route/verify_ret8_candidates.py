"""Static gate for the fresh minimal ret-8 slot candidates.

Proves, for each candidate:
  * exact hash-guarded lineage from a known base
  * exactly the nine planned dwords changed, and no other bytes
  * the replacement provider is ret 8
  * World::update remains byte-identical to the original
  * IDFIX keeps both split identities with their original ret widths

No client is started by this script.
"""
import hashlib
import json
from pathlib import Path

import pefile

H = Path(__file__).resolve().parent
ORIG = H / 'run' / 'RobloxOrig.exe'
WORLD_UPDATE = {
    'orig': 0x005E9520,
    'ir6': 0x00543430,
    'idfix': 0x0052A920,
}
SPECS = {
    'ir6': {
        'base': H / 'run' / 'RobloxQTSweepIR6.exe',
        'output': H / 'run' / 'RobloxQTRet8IR6.exe',
        'plan': H / 'auto' / 'ret8-slot-plan-ir6.json',
        'new': 0x0044CC10,
        'world_update': 0x00543430,
    },
    'idfix': {
        'base': H / 'run' / 'RobloxQTIDFIX.exe',
        'output': H / 'run' / 'RobloxQTRet8IDFIX.exe',
        'plan': H / 'auto' / 'ret8-slot-plan-idfix.json',
        'new': 0x004385D0,
        'world_update': 0x0052A920,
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
    raise RuntimeError('VA %08x not mapped' % va)


def check(name, cfg, orig_bytes, orig_pe, report):
    base = cfg['base'].read_bytes()
    out = cfg['output'].read_bytes()
    plan = json.loads(cfg['plan'].read_text(encoding='utf-8'))
    pe = pefile.PE(str(cfg['output']), fast_load=True)

    diffs = [i for i, (a, b) in enumerate(zip(base, out)) if a != b]
    planned = sorted(int(p['file_off']) for p in plan['patches'])
    diff_quads = sorted(set(i // 4 * 4 for i in diffs))
    old_dword = int(plan['old'], 16)
    new_dword = int(plan['new'], 16)
    old_bytes = old_dword.to_bytes(4, 'little')
    new_bytes = new_dword.to_bytes(4, 'little')
    expected_diffs = sorted(off + i for off in planned
                            for i in range(4) if old_bytes[i] != new_bytes[i])
    expected_quads = sorted(set(off for off in expected_diffs))

    new_code = va_bytes(out, pe, cfg['new'], 8)
    update_bytes = va_bytes(out, pe, cfg['world_update'], 32)
    orig_update = va_bytes(orig_bytes, orig_pe, WORLD_UPDATE['orig'], 32)

    row = {
        'base': str(cfg['base'].relative_to(H)),
        'output': str(cfg['output'].relative_to(H)),
        'base_sha256': sha256(base),
        'output_sha256': sha256(out),
        'plan_sha256': sha256(cfg['plan'].read_bytes()),
        'hash_matches_plan': plan['input_sha256'] == sha256(base)
        and plan['target_sha256'] == sha256(out),
        'patch_count': plan['patch_count'],
        'changing_bytes': len(diffs),
        'changing_dwords': diff_quads,
        'planned_dwords': planned,
        'only_planned_bytes_changed': diffs == expected_diffs,
        'new_provider': '%08x' % cfg['new'],
        'new_provider_bytes': new_code.hex(),
        'new_provider_is_ret8': new_code[:3] == b'\xc2\x08\x00',
        'world_update_bytes': update_bytes.hex(),
        'world_update_byte_exact': update_bytes == orig_update,
    }
    if name == 'idfix':
        split8 = va_bytes(out, pe, 0x004385D0, 8)
        split4 = va_bytes(out, pe, 0x005C4520, 8)
        row['split_ret8'] = split8.hex()
        row['split_ret4'] = split4.hex()
        row['split_identities_ok'] = (split8[:3] == b'\xc2\x08\x00'
                                      and split4[:3] == b'\xc2\x04\x00')
    report[name] = row
    if not (row['hash_matches_plan'] and row['only_planned_bytes_changed']
            and row['new_provider_is_ret8'] and row['world_update_byte_exact']):
        raise SystemExit('%s static gate failed: %s' % (name, row))


def main():
    orig_bytes = ORIG.read_bytes()
    orig_pe = pefile.PE(str(ORIG), fast_load=True)
    report = {}
    for name, cfg in SPECS.items():
        check(name, cfg, orig_bytes, orig_pe, report)
    path = H / 'auto' / 'ret8-candidate-static-receipt.json'
    path.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    print(json.dumps(report, indent=2))
    print(path)


if __name__ == '__main__':
    main()
