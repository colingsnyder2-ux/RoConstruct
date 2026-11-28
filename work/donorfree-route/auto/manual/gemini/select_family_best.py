"""Copy the best-scoring family variant for each sibling into a _best file."""
from pathlib import Path
import shutil

# Regenerate the /GS-only (with dummy EDX) family variants into temp names.
base = Path('auto/manual/gemini/b520_gs_ehs.cpp').read_text()
maps = {
    '00543670': {'0054c600': '00541d90', '0054db80': '005428f0', '0054ce80': '00545510',
                 '0054ce40': '005454d0', '0054c5f0': '00543630', '0054cd10': '00550900',
                 '0054cee0': '00544070', '0054d100': '005442d0'},
    '00544780': {'0054c600': '00542e00', '0054db80': '00542660', '0054ce80': '005450f0',
                 '0054ce40': '00545ae0', '0054c5f0': '00544720', '0054cd10': '00544fc0',
                 '0054cee0': '00545130', '0054d100': '00545b70'},
    '005500a0': {'0054c600': '00541d90', '0054db80': '005428f0', '0054ce80': '00545510',
                 '0054ce40': '005454d0', '0054c5f0': '00543630', '0054cd10': '00550900',
                 '0054cee0': '00544070', '0054d100': '0054f900'},
}
for target, mapping in maps.items():
    src = base
    for old, new in mapping.items():
        src = src.replace(old, new)
    src = src.replace('0054b520', target)
    Path('auto/manual/gemini/%s_gsfam.cpp' % target).write_text(src)

for target in ('00543670', '00544780'):
    shutil.copyfile('auto/manual/gemini/%s_gsfam.cpp' % target,
                    'auto/manual/gemini/%s_best.cpp' % target)
shutil.copyfile('auto/manual/gemini/005500a0_from_b520.cpp',
                'auto/manual/gemini/005500a0_best.cpp')
shutil.copyfile('auto/manual/gemini/b520_gs_noedx.cpp',
                'auto/manual/gemini/0054b520_best.cpp')
print('best files ready')
