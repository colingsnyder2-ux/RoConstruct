"""Build the verified-flags (/Od /Ob0 /GS /EHsc) variant of a paired draft.

The server-verified analog for this hash pair uses /Od /Ob0 /GS /EHsc /MD,
an explicit std::string temporary in the length_error throw (needed for the
target's unwind funclet), and no dummy EDX argument on 0-stack-arg callees.
"""
import sys
from pathlib import Path

addr = sys.argv[1]
src = Path('auto/manual/gemini/bk_%s.cpp' % addr).read_text()
src = src.replace('/O2 /Ob2 /Oy /GF /GS- /EHs', '/Od /Ob0 /GS /EHsc')
src = '\n'.join(ln for ln in src.splitlines() if '#pragma optimize(' not in ln) + '\n'
src = src.replace('throw std::length_error("map/set<T> too long")',
                  'throw std::length_error(std::string("map/set<T> too long"))')
# 0-stack-arg thiscall callees: one ECX parameter only, no EDX dummy/xor.
for decl in (
    'extern "C" unsigned int __fastcall fn_0054f980(Local_0054e6b0* self, int unusedEdx);',
    'extern "C" void** __fastcall fn_005423f0(Local_0054e6b0* self, int unusedEdx);',
    'extern "C" void** __fastcall fn_005508e0(Local_0054e6b0* self, int unusedEdx);',
    'extern "C" void** __fastcall fn_0054cec0(Local_0054e6b0* self, int unusedEdx);',
):
    src = src.replace(decl, decl.replace(', int unusedEdx', ''))
for name in ('0054f980', '005423f0', '005508e0', '0054cec0'):
    src = src.replace('fn_%s(self, 0)' % name, 'fn_%s(self)' % name)
Path('auto/manual/gemini/%s_odgs2.cpp' % addr).write_text(src)
print('written', addr, len(src))
