"""Produce a scoped client audit from a frozen executable/map snapshot."""
import collections
import hashlib
import json
import math
import re
from pathlib import Path

import capstone
import pefile
# The rebuilt image exceeds pefile's default cumulative import-symbol limit.
pefile.MAX_IMPORT_SYMBOLS = 100000
from capstone.x86 import X86_OP_IMM

HERE = Path(__file__).resolve().parent
inputs = json.loads((HERE / 'inputs.json').read_text())
scan = json.loads((HERE / 'report.json').read_text())
comparison = json.loads((HERE / 'reccmp_precise.json').read_text())
original = pefile.PE(str(HERE / 'original.exe'))
rebuilt = pefile.PE(str(HERE / 'rebuilt.exe'))
analysis = {}
for line in (HERE / 'analysis.jsonl').open(encoding='utf-8'):
    row = json.loads(line)
    analysis[row['addr']] = row
paired = {row['orig']: row for row in scan['rows']}

def body(pe, address, size):
    return pe.get_data(address - pe.OPTIONAL_HEADER.ImageBase, size)

def compare_calls():
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    stats = collections.Counter()
    zero = []
    mismatches = []
    for addr, row in analysis.items():
        if row.get('kind') != 'code':
            continue
        n = row.get('size') or 0
        if n <= 0 or n > 0x10000:
            stats['invalid_function_extent'] += 1
            continue
        src = int(addr, 16)
        code = body(original, src, n)
        old_ins = list(md.disasm(code, src))
        if sum(i.size for i in old_ins) != n:
            stats['incomplete_original_disassembly'] += 1
        candidate = paired.get(addr)
        target_ins = {}
        dst = None
        if candidate:
            dst = int(candidate['linked'], 16)
            target_ins = {i.address - dst: i for i in md.disasm(body(rebuilt, dst, n), dst)}
        for ins in old_ins:
            if not ins.group(capstone.CS_GRP_CALL):
                continue
            if not ins.operands or ins.operands[0].type != X86_OP_IMM:
                stats['indirect_unknown'] += 1
                continue
            stats['direct_total'] += 1
            other = target_ins.get(ins.address - src)
            if other is None or not other.group(capstone.CS_GRP_CALL) or not other.operands or other.operands[0].type != X86_OP_IMM:
                stats['direct_unknown'] += 1
                continue
            actual = other.operands[0].imm & 0xffffffff
            if actual == 0:
                stats['direct_zero'] += 1
                zero.append({'original_function': addr, 'offset': ins.address - src,
                             'linked_site': '%08x' % other.address})
            orig_target = '%08x' % (ins.operands[0].imm & 0xffffffff)
            expected = paired.get(orig_target)
            if expected is None:
                stats['direct_unknown'] += 1
            elif actual == int(expected['linked'], 16):
                stats['direct_match_candidate'] += 1
            else:
                stats['direct_different_candidate'] += 1
                if len(mismatches) < 50:
                    mismatches.append({'function': addr, 'offset': ins.address - src,
                                       'original_target': orig_target,
                                       'expected_candidate': expected['linked'],
                                       'actual_target': '%08x' % actual})
    return {'counts': dict(stats), 'zero_sites': zero, 'sample_differences': mismatches,
            'limits': 'Candidate targets and extents are inferred. Indirect targets, unresolved imports and unpaired functions remain unknown; this is not semantic proof.'}

def import_symbols(pe):
    result = set()
    for dll in getattr(pe, 'DIRECTORY_ENTRY_IMPORT', []):
        name = dll.dll.decode('ascii', 'replace').lower()
        for symbol in dll.imports:
            ident = symbol.name.decode('ascii', 'replace') if symbol.name else '#' + str(symbol.ordinal)
            result.add((name, ident))
    return result

def resources(pe):
    result = {}
    root = getattr(pe, 'DIRECTORY_ENTRY_RESOURCE', None)
    if root is None:
        return result
    def walk(node, chain):
        for entry in node.entries:
            label = str(entry.name) if entry.name is not None else str(entry.id)
            key = chain + [label]
            if hasattr(entry, 'directory'):
                walk(entry.directory, key)
            elif hasattr(entry, 'data'):
                data = entry.data.struct
                payload = pe.get_data(data.OffsetToData, data.Size)
                result['/'.join(key)] = hashlib.sha256(payload).hexdigest()
    walk(root, [])
    return result

def candidate_strings(pe):
    found = set()
    for section in pe.sections:
        name = section.Name.rstrip(b'\0')
        if name not in (b'.rdata', b'.data'):
            continue
        raw = section.get_data()
        for match in re.finditer(rb'(?<![\x20-\x7e])[\x20-\x7e]{6,}\x00', raw):
            found.add(match.group()[:-1])
    return found

def candidate_rtti(pe):
    data = pe.get_memory_mapped_image()
    return set(re.findall(rb'\.\?A[UV][!-~]{1,200}?@@\x00', data))

def file_hash(path):
    h = hashlib.sha256()
    with path.open('rb') as f:
        for block in iter(lambda: f.read(1024 * 1024), b''):
            h.update(block)
    return h.hexdigest()

def main():
    kinds = collections.defaultdict(collections.Counter)
    for r in comparison:
        row = analysis.get(r['orig'])
        if not row:
            continue
        c = kinds[row.get('kind', 'unknown')]
        c['compared'] += 1
        c['compared_bytes'] += row.get('size') or 0
        if r.get('ratio') == 1:
            c['normalized_match'] += 1
            c['normalized_match_bytes'] += row.get('size') or 0
    code = scan['counts']['code']
    oi, ri = import_symbols(original), import_symbols(rebuilt)
    ores, rres = resources(original), resources(rebuilt)
    ostrings = candidate_strings(original)
    rebuilt_image = rebuilt.get_memory_mapped_image()
    shared_strings = sum(s + b'\x00' in rebuilt_image for s in ostrings)
    ortti, rrtti = candidate_rtti(original), candidate_rtti(rebuilt)
    header_fields = [
        ('machine', original.FILE_HEADER.Machine, rebuilt.FILE_HEADER.Machine),
        ('optional_magic', original.OPTIONAL_HEADER.Magic, rebuilt.OPTIONAL_HEADER.Magic),
        ('subsystem', original.OPTIONAL_HEADER.Subsystem, rebuilt.OPTIONAL_HEADER.Subsystem),
        ('image_base', original.OPTIONAL_HEADER.ImageBase, rebuilt.OPTIONAL_HEADER.ImageBase),
        ('section_alignment', original.OPTIONAL_HEADER.SectionAlignment, rebuilt.OPTIONAL_HEADER.SectionAlignment),
        ('file_alignment', original.OPTIONAL_HEADER.FileAlignment, rebuilt.OPTIONAL_HEADER.FileAlignment),
        ('dll_characteristics', original.OPTIONAL_HEADER.DllCharacteristics, rebuilt.OPTIONAL_HEADER.DllCharacteristics),
        ('entrypoint_rva', original.OPTIONAL_HEADER.AddressOfEntryPoint, rebuilt.OPTIONAL_HEADER.AddressOfEntryPoint),
        ('image_size', original.OPTIONAL_HEADER.SizeOfImage, rebuilt.OPTIONAL_HEADER.SizeOfImage),
        ('timestamp', original.FILE_HEADER.TimeDateStamp, rebuilt.FILE_HEADER.TimeDateStamp),
    ]
    current_hashes = {}
    for name, info in inputs.items():
        src = Path(info['source'])
        current_hashes[name] = {'snapshot_sha256': info['sha256'],
                                'source_unchanged': file_hash(src) == info['sha256'] if src.is_file() else None}
    call_report = compare_calls()
    cc = call_report['counts']
    assert cc.get('direct_total', 0) == sum(cc.get(k, 0) for k in
        ('direct_match_candidate', 'direct_different_candidate', 'direct_unknown'))
    assert code['functions'] == sum(code.get(k, 0) for k in
        ('paired', 'unmapped', 'stub_or_import', 'ambiguous'))
    result = {
        'schema': 1,
        'inputs': inputs,
        'function_groups': {k: {'catalog': v, 'target_aware': dict(kinds[k])} for k, v in scan['counts'].items()},
        'direct_calls': call_report,
        'imports': {'original': len(oi), 'present_in_rebuilt': len(oi & ri),
                    'original_missing_from_rebuilt': len(oi - ri), 'additional_in_rebuilt': len(ri - oi),
                    'sample_original_missing': sorted(oi - ri)[:30],
                    'limits': 'Import-list presence does not verify which call sites use an import; alternate library linkage can be valid.'},
        'vtables': {'status': 'unknown', 'reason': 'Slot-level audit is separate; identity, aliases and secondary-table completeness need independent proof.'},
        'object_layout': {'status': 'unknown', 'reason': 'No exhaustive trusted size, member-offset, inheritance and runtime-layout inventory.'},
        'rtti_type_names': {'original_candidates': len(ortti), 'present_in_rebuilt': len(ortti & rrtti),
                            'limits': 'Mangled string presence alone does not prove hierarchy, object offsets or vtables.'},
        'strings': {'original_ascii_candidates': len(ostrings), 'present_in_rebuilt': shared_strings,
                    'not_found': len(ostrings) - shared_strings,
                    'limits': 'Unique null-terminated printable ASCII strings of six or more bytes in original .rdata/.data; does not cover Unicode, dynamic strings or references.'},
        'resources': {'original_entries': len(ores), 'same_key_and_bytes': sum(rres.get(k) == v for k, v in ores.items()),
                      'missing_or_different': sum(rres.get(k) != v for k, v in ores.items()), 'rebuilt_entries': len(rres),
                      'limits': 'Leaf-resource payload SHA-256 and IDs/languages; directory ordering and runtime asset files are not verified.'},
        'pe_structure': {'literal_file_equal': inputs['original']['sha256'] == inputs['rebuilt']['sha256'],
                         'original_bytes': inputs['original']['bytes'], 'rebuilt_bytes': inputs['rebuilt']['bytes'],
                         'header_fields': [{'field': name, 'original': a, 'rebuilt': b, 'equal': a == b} for name, a, b in header_fields],
                         'original_sections': [s.Name.rstrip(b'\0').decode('ascii', 'replace') for s in original.sections],
                         'rebuilt_sections': [s.Name.rstrip(b'\0').decode('ascii', 'replace') for s in rebuilt.sections],
                         'limits': 'Header checks are only selected fields; a full PE match requires equality of the entire file.'},
        'build_inputs': {'snapshot_integrity': current_hashes, 'clean_rebuild': 'unknown',
                         'toolchain_and_libraries': 'unknown', 'source_to_executable': 'unknown',
                         'limits': 'Matching snapshot hashes only proves inputs did not change since this audit, not source provenance or reproducibility.'},
    }
    (HERE / 'full-audit.json').write_text(json.dumps(result, indent=2), encoding='utf-8')
    print(json.dumps({k: result[k] for k in ('direct_calls', 'imports', 'rtti_type_names', 'strings', 'resources')}, indent=2), flush=True)

if __name__ == '__main__':
    main()
