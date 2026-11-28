"""Find unused-looking zero regions that can hold an extra import descriptor."""
import json
from pathlib import Path

import pefile

H = Path(__file__).resolve().parent
pefile.MAX_IMPORT_SYMBOLS = 100000
pe = pefile.PE(str(H / 'run' / 'RobloxQTSweepVT.exe'))
raw = (H / 'run' / 'RobloxQTSweepVT.exe').read_bytes()
base = pe.OPTIONAL_HEADER.ImageBase
A = H / 'auto' / 'linked-audit-20261128'
refs = set()
for line in (A / 'analysis.jsonl').open(encoding='utf-8'):
    row = json.loads(line)
    for key in ('data_refs', 'global_reads', 'global_writes', 'virtual_slots'):
        for x in row.get(key, []) or []:
            try:
                refs.add(int(x, 16) & 0xffffffff)
            except (ValueError, TypeError):
                pass

runs = []
for sec in pe.sections:
    name = sec.Name.decode(errors='replace').rstrip('\0')
    lo, hi = sec.PointerToRawData, sec.PointerToRawData + sec.SizeOfRawData
    if hi > len(raw):
        hi = len(raw)
    start = None
    for off in range(lo, hi + 1):
        zero = off < hi and raw[off] == 0
        if zero and start is None:
            start = off
        elif not zero and start is not None:
            n = off - start
            if n >= 64:
                va = base + sec.VirtualAddress + (start - sec.PointerToRawData)
                inside = sum(base + sec.VirtualAddress + (x - sec.PointerToRawData) < y <
                             base + sec.VirtualAddress + (off - sec.PointerToRawData)
                             for x, y in [])
                runs.append((n, name, start, off, va))
            start = None
runs.sort(reverse=True)
print('longest zero runs:')
for n, name, lo, hi, va in runs[:30]:
    print('%6d %-8s file %08x-%08x rva %08x' % (n, name, lo, hi, va - base))
print('with analysis refs:')
for n, name, lo, hi, va in runs:
    count = sum(va <= r < va + n for r in refs)
    if count:
        print('%6d %-8s file %08x-%08x rva %08x refs=%d' % (n, name, lo, hi, va - base, count))
