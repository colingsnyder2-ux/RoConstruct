"""Identify conservative import-reference repairs in a frozen client snapshot.

Default is dry-run. --apply writes a new experimental executable, never the input.
Function identities are inferred, and all proposed changes require runtime review.
"""
import argparse
import collections
import hashlib
import json
import struct
from pathlib import Path

import capstone
from capstone.x86 import X86_OP_MEM, X86_OP_IMM
import pefile

pefile.MAX_IMPORT_SYMBOLS = 100000
ROOT = Path(__file__).resolve().parent
AUDIT = ROOT.parent / 'linked-audit-20261128'

def select_patches(candidates):
    by_site = collections.defaultdict(list)
    skipped = collections.Counter()
    for row in candidates:
        reason = None
        if not row['whole_function_masked']: reason = 'function_mismatch'
        elif not row['instruction_match']: reason = 'instruction_mismatch'
        elif not row['target_known']: reason = 'linked_target_unknown'
        elif row['import_count'] != 1: reason = 'missing_or_ambiguous_import'
        elif row['current'] == row['target']: reason = 'already_matches'
        if reason:
            skipped[reason] += 1
        else:
            by_site[row['site']].append(row)
    selected = []
    for site, rows in by_site.items():
        if len({(r['before'], r['displacement'], r['target']) for r in rows}) != 1:
            skipped['conflict'] += len(rows)
        else:
            selected.append(rows[0])
    return selected, dict(skipped)

def select_zero_calls(candidates):
    selected = []
    skipped = collections.Counter()
    for row in candidates:
        if row['current'] != 0 or not row['target'] or not row['caller_masked'] or not row['callee_masked'] or not row['unique']:
            skipped['unverified_zero_call'] += 1
        else:
            selected.append(row)
    return selected, dict(skipped)

def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def import_slots(pe):
    by_slot = {}
    by_identity = collections.defaultdict(list)
    for dll in pe.DIRECTORY_ENTRY_IMPORT:
        for sym in dll.imports:
            ident = (dll.dll.decode('ascii').lower(), sym.name.decode('ascii') if sym.name else '#'+str(sym.ordinal))
            by_slot[sym.address] = ident
            by_identity[ident].append(sym.address)
    return by_slot, by_identity

def image_data(pe, addr, size):
    return pe.get_data(addr - pe.OPTIONAL_HEADER.ImageBase, size)

def scan():
    inputs = json.loads((AUDIT/'inputs.json').read_text())
    for name, file in [('original','original.exe'), ('rebuilt','rebuilt.exe'), ('map','map.map')]:
        if sha(AUDIT/file) != inputs[name]['sha256']:
            raise ValueError(f'{name} snapshot changed; audit and input do not match')
    original = pefile.PE(str(AUDIT/'original.exe'))
    rebuilt = pefile.PE(str(AUDIT/'rebuilt.exe'))
    for image in (original, rebuilt):
        if any('import' in w.lower() and ('damaged' in w.lower() or 'excessive' in w.lower()) for w in image.get_warnings()):
            raise ValueError('PE import parsing incomplete')
    oslots, _ = import_slots(original)
    bslots, bnames = import_slots(rebuilt)
    rows = json.loads((AUDIT/'report.json').read_text())['rows']
    analysis = {r['addr']:r for r in map(json.loads, (AUDIT/'analysis.jsonl').read_text().splitlines())}
    by_original = collections.defaultdict(list)
    for r in rows: by_original[r['orig']].append(r)
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    decoder.detail = True
    counts = collections.Counter()
    candidates = []
    zero_calls = []
    for row in rows:
        info = analysis.get(row['orig'], {})
        size = info.get('size') or 0
        if info.get('kind') != 'code' or not 0 < size <= 65536:
            continue
        counts['paired_code_functions'] += 1
        src = int(row['orig'],16); dst = int(row['linked'],16)
        old = list(decoder.disasm(image_data(original,src,size),src))
        new = {i.address-dst:i for i in decoder.disasm(image_data(rebuilt,dst,size),dst)}
        for ins in old:
            if ins.mnemonic == 'call' and len(ins.operands) == 1 and ins.operands[0].type == X86_OP_IMM:
                other = new.get(ins.address-src)
                if other and other.mnemonic == 'call' and other.size == 5 and other.bytes[0] == 0xe8 and len(other.operands) == 1 and other.operands[0].type == X86_OP_IMM and (other.operands[0].imm & 0xffffffff) == 0:
                    original_target = '%08x' % (ins.operands[0].imm & 0xffffffff)
                    choices = by_original.get(original_target, [])
                    target = choices[0] if len(choices) == 1 else {}
                    zero_calls.append(dict(site=other.address, current=0,
                        target=int(target['linked'],16) if target else 0, caller_masked=bool(row['masked_equal']),
                        callee_masked=bool(target.get('masked_equal')), unique=len(choices)==1,
                        original_function=row['orig'], original_target=original_target, linked_function=row['linked']))
            for op_idx, op in enumerate(ins.operands):
                if op.type != X86_OP_MEM or op.mem.base or op.mem.index:
                    continue
                desired = oslots.get(op.mem.disp & 0xffffffff)
                if not desired:
                    continue
                counts['original_import_references'] += 1
                other = new.get(ins.address-src)
                if not other or op_idx >= len(other.operands):
                    counts['unpaired_instruction'] += 1; continue
                op2 = other.operands[op_idx]
                if op2.type != X86_OP_MEM or op2.mem.base or op2.mem.index:
                    counts['unpaired_operand'] += 1; continue
                current = op2.mem.disp & 0xffffffff
                if bslots.get(current) == desired:
                    counts['already_matching_references'] += 1; continue
                choices = bnames.get(desired, [])
                doff = other.disp_offset
                shape = (ins.id == other.id and ins.size == other.size and ins.disp_size == other.disp_size == 4
                         and ins.disp_offset == doff and doff > 0
                         and ins.bytes[:doff] == other.bytes[:doff]
                         and ins.bytes[doff+4:] == other.bytes[doff+4:])
                candidates.append(dict(site=other.address, before=bytes(other.bytes), displacement=doff,
                    current=current, target=choices[0] if len(choices)==1 else 0,
                    import_count=len(choices), whole_function_masked=bool(row['masked_equal']),
                    instruction_match=shape, target_known=current in bslots,
                    original_function=row['orig'], linked_function=row['linked'],
                    desired=list(desired), current_import=list(bslots[current]) if current in bslots else None))
    selected, skipped = select_patches(candidates)
    counts['candidate_references'] = len(candidates)
    zero_selected, zero_skipped = select_zero_calls(zero_calls)
    counts['zero_call_candidates'] = len(zero_calls)
    return rebuilt, selected, skipped, zero_selected, zero_skipped, dict(counts), inputs

def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--apply', action='store_true')
    args = cli.parse_args()
    pe, selected, skipped, zero_selected, zero_skipped, counts, inputs = scan()
    data = bytearray((AUDIT/'rebuilt.exe').read_bytes())
    changes = []
    relocated = {x.rva for block in getattr(pe,'DIRECTORY_ENTRY_BASERELOC',[]) for x in block.entries if x.type == 3}
    for row in selected:
        address = row['site']; pos = pe.get_offset_from_rva(address - pe.OPTIONAL_HEADER.ImageBase)
        before = row['before']; off = row['displacement']
        if data[pos:pos+len(before)] != before or struct.unpack_from('<I',data,pos+off)[0] != row['current']:
            raise ValueError('instruction changed since scan')
        if pe.OPTIONAL_HEADER.DllCharacteristics & 0x40 and address-pe.OPTIONAL_HEADER.ImageBase+off not in relocated:
            raise ValueError('ASLR-enabled image has no relocation for patched operand')
        struct.pack_into('<I',data,pos+off,row['target'])
        changes.append({k:v for k,v in row.items() if k not in ('before','whole_function_masked','instruction_match','target_known','import_count')})
    zero_changes = []
    for row in zero_selected:
        address = row['site']; pos = pe.get_offset_from_rva(address - pe.OPTIONAL_HEADER.ImageBase)
        if data[pos] != 0xe8 or (address + 5 + struct.unpack_from('<i',data,pos+1)[0]) & 0xffffffff:
            raise ValueError('zero call changed since scan')
        struct.pack_into('<i', data, pos+1, row['target'] - address - 5)
        zero_changes.append(row)
    report = {'zero_call_patch_count':len(zero_changes), 'zero_call_skipped':zero_skipped, 'zero_call_patches':zero_changes,
              'source_sha256': inputs['rebuilt']['sha256'], 'counts':counts, 'skipped':skipped,
              'candidate_patch_count':len(changes), 'patches':changes,
              'warning':'Experimental candidates, not proven correct. Function identity and masked comparisons are inferred; run feature and targeted tests.'}
    if args.apply:
        out = ROOT/'clientwide-mixed-test.exe'
        if out.exists(): raise FileExistsError(f'Refusing to overwrite {out}')
        out.write_bytes(data)
        report['output_sha256'] = sha(out)
        report['output'] = str(out)
    (ROOT/'batch-report.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
    print(json.dumps({k:v for k,v in report.items() if k not in ('patches','zero_call_patches')},indent=2))

if __name__ == '__main__': main()
