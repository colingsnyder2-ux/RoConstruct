"""Remap the best 0054b520 draft to its same-hash siblings.

The four targets share the same 2004-byte body; only callee addresses differ.
Mappings were derived by aligning the ordered call sequences in the packets.
"""
from pathlib import Path

base = Path('auto/manual/gemini/b520_gs_noedx.cpp').read_text()
maps = {
    '00543670': {
        '0054c600': '00541d90', '0054db80': '005428f0', '0054ce80': '00545510',
        '0054ce40': '005454d0', '0054c5f0': '00543630', '0054cd10': '00550900',
        '0054cee0': '00544070', '0054d100': '005442d0',
    },
    '00544780': {
        '0054c600': '00542e00', '0054db80': '00542660', '0054ce80': '005450f0',
        '0054ce40': '00545ae0', '0054c5f0': '00544720', '0054cd10': '00544fc0',
        '0054cee0': '00545130', '0054d100': '00545b70',
    },
    '005500a0': {
        '0054c600': '00541d90', '0054db80': '005428f0', '0054ce80': '00545510',
        '0054ce40': '005454d0', '0054c5f0': '00543630', '0054cd10': '00550900',
        '0054cee0': '00544070', '0054d100': '0054f900',
    },
}
for target, mapping in maps.items():
    src = base
    for old, new in mapping.items():
        src = src.replace(old, new)
    src = src.replace('0054b520', target)
    Path('auto/manual/gemini/%s_from_b520.cpp' % target).write_text(src)
    print('written', target, len(src))
