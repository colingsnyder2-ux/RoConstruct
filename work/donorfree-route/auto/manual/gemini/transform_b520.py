"""Build a no-dummy-edx variant of the 0054b520 draft (gemini scratch only)."""
import re
from pathlib import Path

src = Path('auto/manual/gemini/bk_0054b520.cpp').read_text()
src = src.replace('/GS- /EHs', '/GS /EHs')

# Declarations: thiscall members with zero stack args take only the object pointer.
for addr in ('005423f0', '005508e0', '0054cec0', '0054bf70', '0054db80'):
    src = src.replace('__fastcall fn_%s(void* self, int unusedEdx)' % addr,
                      '__fastcall fn_%s(void* self)' % addr)
    src = src.replace('__fastcall fn_%s(TreeIter* self, int unusedEdx)' % addr,
                      '__fastcall fn_%s(TreeIter* self)' % addr)
# Declarations: thiscall members with one stack arg take object + arg only.
for addr in ('0054cd10', '0054cee0', '0054d100'):
    src = src.replace('__fastcall fn_%s(void* self, int unusedEdx, NodePtr n)' % addr,
                      '__fastcall fn_%s(void* self, NodePtr n)' % addr)
src = src.replace('__fastcall fn_00543610(void* self, int unusedEdx, NodePtr n, int count)',
                  '__fastcall fn_00543610(void* self, NodePtr n, int count)')
src = src.replace('__fastcall fn_00544730(void* self, int unusedEdx, TreeIter* ret, int cont, void* ptr)',
                  '__fastcall fn_00544730(void* self, TreeIter* ret, int cont, void* ptr)')

# Call sites: drop the dummy edx argument.
for addr in ('005423f0', '005508e0', '0054cec0'):
    src = src.replace('fn_%s(self, 0)' % addr, 'fn_%s(self)' % addr)
src = src.replace('fn_0054bf70(WHERE, 0)', 'fn_0054bf70(WHERE)')
src = src.replace('fn_0054db80(WHERE, 0)', 'fn_0054db80(WHERE)')
for addr in ('0054cd10', '0054cee0'):
    src = src.replace('fn_%s(self, 0, ' % addr, 'fn_%s(self, ' % addr)
src = src.replace('fn_0054d100((char*)self + 0xc, 0, ', 'fn_0054d100((char*)self + 0xc, ')
src = src.replace('fn_00543610((char*)self + 0xc, 0, ', 'fn_00543610((char*)self + 0xc, ')
src = src.replace('fn_00544730(self, 0, ret, whereCont, wherePtr)', 'fn_00544730(self, ret, whereCont, wherePtr)')

# INFERRED: keep the 5-param __fastcall ABI (@20) but leave the dummy edx parameter
# unnamed so no home slot / spill is emitted for it.
src = src.replace(
    'extern "C" TreeIter* __fastcall fn_0054b520(TreeObj* self, int unusedEdx, TreeIter* ret, int whereCont, void* wherePtr)',
    'extern "C" TreeIter* __fastcall fn_0054b520(TreeObj* self, int, TreeIter* ret, int whereCont, void* wherePtr)')
Path('auto/manual/gemini/b520_noedx.cpp').write_text(src)
print('written', len(src))
