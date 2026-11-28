"""Best 0054b520 variant plus 1-param declarations for 0-stack-arg callees."""
from pathlib import Path

src = Path('auto/manual/gemini/b520_gs_ehs.cpp').read_text()
for addr in ('005423f0', '005508e0', '0054cec0', '0054bf70', '0054db80'):
    src = src.replace('__fastcall fn_%s(void* self, int unusedEdx)' % addr,
                      '__fastcall fn_%s(void* self)' % addr)
    src = src.replace('__fastcall fn_%s(TreeIter* self, int unusedEdx)' % addr,
                      '__fastcall fn_%s(TreeIter* self)' % addr)
for addr in ('005423f0', '005508e0', '0054cec0'):
    src = src.replace('fn_%s(self, 0)' % addr, 'fn_%s(self)' % addr)
src = src.replace('fn_0054bf70(WHERE, 0)', 'fn_0054bf70(WHERE)')
src = src.replace('fn_0054db80(WHERE, 0)', 'fn_0054db80(WHERE)')
Path('auto/manual/gemini/b520_gs_noedx.cpp').write_text(src)
print('written', len(src))
