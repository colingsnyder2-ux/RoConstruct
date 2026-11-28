"""Repair the two compile errors in the 0054f3f0 draft (gemini scratch only)."""
from pathlib import Path

src = Path('auto/manual/gemini/bk_0054f3f0.cpp').read_text()
src = src.replace('// INFERRED: this is std::_Tree<set<int>>::_Insert',
                  'struct Unknown543650; // INFERRED: opaque self type shared with AutoRecover_00543650.cpp\n\n// INFERRED: this is std::_Tree<set<int>>::_Insert')
src = src.replace('fn_00543650(self, 0, 0, 0, 0, 0, 0, 0)', 'fn_00543650((Unknown543650*)self, 0)')
Path('auto/manual/gemini/0054f3f0_fix.cpp').write_text(src)
print('written', len(src))
