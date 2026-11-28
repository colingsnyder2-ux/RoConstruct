"""Pair variant: /Od /Ob0 /GS /EHs, named std::string local, no dummy EDX on 0-arg callees.

The target's unwind funclet destroys a named string local at [ebp-0x58];
`throw length_error(string("..."))` does not produce that shape under /Od.
"""
import sys
from pathlib import Path

addr = sys.argv[1]
src = Path('auto/manual/gemini/bk_%s.cpp' % addr).read_text()
src = src.replace('/O2 /Ob2 /Oy /GF /GS- /EHs', '/Od /Ob0 /GS /EHs')
src = '\n'.join(ln for ln in src.splitlines() if '#pragma optimize(' not in ln) + '\n'
src = src.replace(
    'throw std::length_error("map/set<T> too long");',
    '{ std::string msg("map/set<T> too long");\n        throw std::length_error(msg); }')
for decl in (
    'extern "C" unsigned int __fastcall fn_0054f980(Local_0054e6b0* self, int unusedEdx);',
    'extern "C" void** __fastcall fn_005423f0(Local_0054e6b0* self, int unusedEdx);',
    'extern "C" void** __fastcall fn_005508e0(Local_0054e6b0* self, int unusedEdx);',
    'extern "C" void** __fastcall fn_0054cec0(Local_0054e6b0* self, int unusedEdx);',
):
    src = src.replace(decl, decl.replace(', int unusedEdx', ''))
for name in ('0054f980', '005423f0', '005508e0', '0054cec0'):
    src = src.replace('fn_%s(self, 0)' % name, 'fn_%s(self)' % name)
Path('auto/manual/gemini/%s_odgs3.cpp' % addr).write_text(src)
print('written', addr, len(src))
