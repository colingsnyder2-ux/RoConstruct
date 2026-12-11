"""Flag/pragma variants of the 00540240 analog."""
from pathlib import Path

src = Path('auto/manual/gemini/00540240_analog_ehs.cpp').read_text()
variants = {
    'no_strict': src.replace('#pragma strict_gs_check(on)\n', ''),
    'no_optg': src.replace('#pragma optimize("g", off)\n', ''),
    'no_pragmas': src.replace('#pragma optimize("g", off)\n', '').replace('#pragma strict_gs_check(on)\n', ''),
    'o2': src.replace('/Od /Ob0 /GS /EHs', '/O2 /Ob2 /Oy /GF /GS /EHs'),
}
for name, text in variants.items():
    Path('auto/manual/gemini/00540240_%s.cpp' % name).write_text(text)
print('written', list(variants))
