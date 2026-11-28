"""Remap the 66.7%% 0054e6b0 draft to its same-hash sibling 0054f3f0.

The two 1142-byte targets have identical call sequences; only callee addresses
differ. Mappings come from aligned call order in the two packets.
"""
from pathlib import Path

src = Path('auto/manual/gemini/bk_0054e6b0.cpp').read_text()
mapping = {
    '0054f980': '00543650',
    '0054fb80': '00550a30',
    '0054c5f0': '00543630',
    '0054cd10': '00550900',
    '0054cee0': '00544070',
}
for old, new in mapping.items():
    src = src.replace(old, new)
src = src.replace('0054e6b0', '0054f3f0')
Path('auto/manual/gemini/0054f3f0_from_e6b0.cpp').write_text(src)
print('written', len(src))
