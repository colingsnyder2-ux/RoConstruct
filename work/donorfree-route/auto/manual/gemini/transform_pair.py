"""Build flag-only variants of the 0054e6b0 / 0054f3f0 pair.

Flags and source edits are separate axes: try GS with the original /O2 recipe
and the original pragma block first, then optionally strip the pragma.
"""
import sys
from pathlib import Path

addr = sys.argv[1]
mode = sys.argv[2] if len(sys.argv) > 2 else 'gs'
src = Path('auto/manual/gemini/bk_%s.cpp' % addr).read_text()
if mode == 'gs':
    src = src.replace('/GS- /EHs', '/GS /EHs')
elif mode == 'odgs':
    src = src.replace('/O2 /Ob2 /Oy /GF /GS- /EHs', '/Od /Ob0 /GS /EHs')
    src = '\n'.join(ln for ln in src.splitlines() if '#pragma optimize(' not in ln) + '\n'
else:
    raise SystemExit('unknown mode: ' + mode)
Path('auto/manual/gemini/%s_%s.cpp' % (addr, mode)).write_text(src)
print('written', addr, mode)
