"""Build a /GS variant (no other source change) of a paired draft."""
import sys
from pathlib import Path

addr = sys.argv[1]
src = Path('auto/manual/gemini/bk_%s.cpp' % addr).read_text()
src = src.replace('/GS- /EHs', '/GS /EHs')
Path('auto/manual/gemini/%s_gs.cpp' % addr).write_text(src)
print('written', addr)
