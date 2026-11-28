"""Repair the 00543670 draft's three-argument accessor macro calls."""
from pathlib import Path

src = Path('auto/manual/gemini/bk_00543670.cpp').read_text()
src = src.replace('#define LEFT(n)    (*(int*)fn_0054c630(0, 0, n))',
                  '#define LEFT(n)    (*(int*)fn_0054c630((int)(n)))')
src = src.replace('#define PARENT(n)  (*(int*)fn_0054c640(0, 0, n))',
                  '#define PARENT(n)  (*(int*)fn_0054c640((char*)(n)))')
src = src.replace('#define RIGHT(n)   (*(int*)fn_00541da0(0, 0, n))',
                  '#define RIGHT(n)   (*(int*)fn_00541da0((char*)(n)))')
src = src.replace('#define COLOR(n)   (*(char*)fn_00543630(0, 0, n))',
                  '#define COLOR(n)   (*(char*)fn_00543630((char*)(n)))')
Path('auto/manual/gemini/00543670_fix.cpp').write_text(src)
print('written', len(src))
