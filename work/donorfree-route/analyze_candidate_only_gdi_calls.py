"""Map candidate-only gdi32 import call sites to paired original functions."""
import json
import struct
from pathlib import Path

import pefile

H = Path(__file__).resolve().parent
A = H / 'auto' / 'linked-audit-20261128'
pefile.MAX_IMPORT_SYMBOLS = 100000
pe = pefile.PE(str(H / 'run' / 'RobloxQTSweepVT.exe'))
base = pe.OPTIONAL_HEADER.ImageBase
report = json.loads((A / 'report.json').read_text())
rows = []
for x in report['rows']:
    try:
        rows.append((int(x['linked'], 16), int(x['linked'], 16) + (x.get('size') or 0), x))
    except (ValueError, TypeError):
        pass
analysis = {x['addr']: x for x in map(json.loads, (A / 'analysis.jsonl').open(encoding='utf-8'))}
orig = pefile.PE(str(A / 'original.exe'))
orig_names = {(d.dll.decode().lower(), i.name.decode() if i.name else '#' + str(i.ordinal))
              for d in orig.DIRECTORY_ENTRY_IMPORT for i in d.imports}

for d in pe.DIRECTORY_ENTRY_IMPORT:
    if d.dll.decode().lower() != 'gdi32.dll':
        continue
    for i in d.imports:
        name = i.name.decode() if i.name else '#' + str(i.ordinal)
        if ('gdi32.dll', name) in orig_names:
            continue
        pat = struct.pack('<I', i.address)
        img = pe.get_memory_mapped_image()
        hits = []
        at = img.find(pat)
        while at >= 0:
            if at >= 2 and img[at - 2:at] == b'\xff\x15':
                hits.append(at - 2 + base)
            at = img.find(pat, at + 1)
        print('\n', name, hex(i.address), 'calls', [hex(x) for x in hits])
        for h in hits:
            pair = [x for lo, hi, x in rows if lo <= h < hi and x.get('kind') == 'code']
            if not pair:
                print(' ', hex(h), 'UNPAIRED / no candidate function row')
                continue
            x = pair[0]
            oa = analysis.get(x['orig'], {})
            off = h - int(x['linked'], 16)
            oimps = oa.get('imports', [])
            print(' ', hex(h), 'offset', hex(off), 'orig', x['orig'], 'pair imports', oimps)
