"""Audit candidate linked function pairs; relocation masking does not prove bindings."""
import collections
import json
import re
import sys
from pathlib import Path

import capstone
import pefile

HERE = Path(__file__).resolve().parent
inputs = json.loads((HERE / 'inputs.json').read_text())
path = lambda key: Path(inputs[key]['snapshot'])
original = pefile.PE(str(path('original')), fast_load=True)
rebuilt = pefile.PE(str(path('rebuilt')), fast_load=True)
registry = json.loads(path('registry').read_text())
renamed = json.loads(path('rename').read_text())
functions = {}
for line in path('analysis').read_text().splitlines():
    row = json.loads(line)
    functions[row['addr']] = row

names = collections.defaultdict(set)
for addr, value in registry.items():
    name = (value or {}).get('name')
    if name:
        names[name].add(addr.lower())

symbols = {}
for line in path('map').read_text(errors='replace').splitlines():
    fields = line.split()
    if len(fields) >= 4 and fields[0].startswith('0001:'):
        try:
            symbols.setdefault(fields[1], (int(fields[2], 16), fields[-1]))
        except ValueError:
            pass

candidates = collections.defaultdict(set)
def add(addr, name):
    addr = addr.lower()
    if addr in functions and name in symbols:
        va, owner = symbols[name]
        candidates[addr].add((va, owner, name))

for name in symbols:
    match = re.fullmatch(r'func_([0-9a-fA-F]{8})', name)
    if match:
        add(match.group(1), name)
    elif len(names.get(name, ())) == 1:
        add(next(iter(names[name])), name)
for addr, row in renamed.items():
    if row.get('status') == 'renamed':
        add(addr, row.get('symbol'))

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True

def body(pe, va, length):
    return pe.get_data(va - pe.OPTIONAL_HEADER.ImageBase, length)

def compare(addr, row, va):
    n = row.get('size') or 0
    if n <= 0 or n > 0x10000:
        return None
    before, after = body(original, int(addr, 16), n), body(rebuilt, va, n)
    if len(before) != n or len(after) != n:
        return None
    mask = set()
    for off in row.get('relocs', []):
        if isinstance(off, int) and 0 <= off < n:
            mask.update(range(off, min(off + 4, n)))
    insns = list(md.disasm(before, int(addr, 16)))
    covered = sum(i.size for i in insns)
    for i in insns:
        if i.group(capstone.CS_GRP_CALL) or i.group(capstone.CS_GRP_JUMP):
            if i.imm_size and i.imm_offset:
                off = i.address - int(addr, 16) + i.imm_offset
                mask.update(range(off, min(off + i.imm_size, n)))
    raw_equal = before == after
    masked_equal = all(a == b or i in mask for i, (a, b) in enumerate(zip(before, after)))
    return {'raw_equal': raw_equal, 'masked_equal': masked_equal,
            'masked_bytes': len(mask), 'disassembled_bytes': covered}

limit = int(sys.argv[1]) if len(sys.argv) > 1 else 0
rows = []
counts = collections.defaultdict(collections.Counter)
for addr, row in functions.items():
    kind = row.get('kind', 'unknown')
    n = row.get('size') or 0
    counts[kind]['functions'] += 1
    counts[kind]['bytes'] += n
    options = candidates.get(addr, set())
    real = {(va, owner, name) for va, owner, name in options
            if 'stub' not in owner.lower() and ':' not in owner}
    addresses = {x[0] for x in real}
    if len(addresses) != 1:
        state = 'ambiguous' if len(addresses) > 1 else ('stub_or_import' if options else 'unmapped')
        counts[kind][state] += 1
        counts[kind][state + '_bytes'] += n
        continue
    va = next(iter(addresses))
    owner = sorted(x[1] for x in real if x[0] == va)[0]
    counts[kind]['paired'] += 1
    counts[kind]['paired_bytes'] += n
    result = compare(addr, row, va)
    if result is None:
        counts[kind]['read_error'] += 1
        continue
    for status in ('raw_equal', 'masked_equal'):
        if result[status]:
            counts[kind][status] += 1
            counts[kind][status + '_bytes'] += n
    if result['disassembled_bytes'] != n:
        counts[kind]['partial_disassembly'] += 1
    rows.append({'orig': addr, 'linked': '%08x' % va, 'owner': owner, 'kind': kind,
                 'size': n, **result})
    if limit and len(rows) >= limit:
        break

report = {'inputs': inputs, 'counts': dict(counts), 'rows': rows,
          'limitations': ['Candidate identity from symbol names and registry; not independently proven.',
                          'Raw equality compares original-size byte spans; relocated operands often differ.',
                          'Masked equality ignores PE relocation fields and relative branch operands without verifying targets.',
                          'Data, vtables, omitted symbols, runtime behavior and unresolved calls are not verified.']}
outfile = HERE / ('sample.json' if limit else 'report.json')
outfile.write_text(json.dumps(report, indent=1))
print(json.dumps({'report': str(outfile), 'counts': report['counts']}, indent=2), flush=True)
