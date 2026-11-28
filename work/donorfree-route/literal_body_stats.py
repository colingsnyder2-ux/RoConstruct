"""Count literal byte-identical mapped function bodies in each audit snapshot.

This is deliberately stricter than the normalized/masked audits: the original
function bytes must equal the candidate bytes at the linked address exactly.
It is one more conservative metric, not an overall byte-exactness percentage.
"""
import json
from pathlib import Path

import pefile

pefile.MAX_IMPORT_SYMBOLS = 100000
H = Path(__file__).resolve().parent
A = H / 'auto' / 'linked-audit-20261128'
FOLDERS = [
    ('baseline', 'linked-audit-20261128'),
    ('sweep', 'sweep-20261128'),
    ('max_safe', 'sweep-max2-20261128'),
    ('vt', 'sweep-vt-20261128'),
    ('ir', 'sweep-ir-20261128'),
    ('ir2', 'sweep-ir2-20261128'),
    ('ir3', 'sweep-ir3-20261128'),
    ('ir3z', 'sweep-ir3z-20261128'),
    ('ir4', 'sweep-ir4-20261128'),
    ('ir4z', 'sweep-ir4z-20261128'),
    ('ir5', 'sweep-ir5-20261128'),
    ('ir5z', 'sweep-ir5z-20261128'),
    ('ir6', 'sweep-ir6-20261128'),
]

orig = pefile.PE(str(A / 'original.exe'), fast_load=True)
orig_base = orig.OPTIONAL_HEADER.ImageBase
rows = json.loads((A / 'report.json').read_text(encoding='utf-8'))['rows']
functions = [(r['orig'], r['linked'], r['size']) for r in rows
             if r.get('kind') == 'code' and isinstance(r.get('size'), int) and r['size'] > 0]

out = {'schema': 1, 'note': 'literal bytes only; inferred linked addresses; not an overall byte-exact percentage',
       'mapped_functions': len(functions), 'folders': {}}
for label, folder in FOLDERS:
    S = H / 'auto' / folder
    if not (S / 'rebuilt.exe').exists():
        continue
    cand = pefile.PE(str(S / 'rebuilt.exe'), fast_load=True)
    cand_base = cand.OPTIONAL_HEADER.ImageBase
    literal = literal_bytes = mapped = mapped_bytes = 0
    for orig_s, linked_s, n in functions:
        try:
            a = orig.get_data(int(orig_s, 16) - orig_base, n)
            b = cand.get_data(int(linked_s, 16) - cand_base, n)
        except Exception:
            continue
        if len(a) != n or len(b) != n:
            continue
        mapped += 1
        mapped_bytes += n
        if a == b:
            literal += 1
            literal_bytes += n
    out['folders'][label] = {
        'sha256': json.loads((S / 'full-audit.json').read_text(encoding='utf-8'))['inputs']['rebuilt']['sha256'],
        'mapped_functions': mapped,
        'literal_functions': literal,
        'mapped_bytes': mapped_bytes,
        'literal_bytes': literal_bytes,
    }

path = H / 'literal-body-stats.json'
path.write_text(json.dumps(out, indent=2), encoding='utf-8')
print(json.dumps(out, indent=2))
print(path)
