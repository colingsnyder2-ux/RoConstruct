"""localimp.py [GATE] : names the original IMPORTS (msvcp90/rgmain/fmodex...) that our link resolves to a local obj definition
instead (map definer is an obj, not a .dll). Such an obj wins over the import lib, so the import goes missing and the local
body's own imports (e.g. _Xlen from a local basic_string::assign) show up as extra. One line per obj: count, dll, first name.
12-06: 004908a0.obj (roc-lib RunStateOwner unit, no PCH) defines _String_val/basic_string copy ctors + assign locally ->
missing ??0?$_String_val..@ABV01@@Z, extra _Xlen. Per-unit inline-vs-import property (PCH units import)."""
import sys, re, collections
from pathlib import Path
import pefile
H = Path(__file__).resolve().parent; R = H.parents[2]
gate = sys.argv[1] if len(sys.argv) > 1 else open(H / 'canonical.gate').read().split()[1]
pe = pefile.PE(str(R / 'clients/2008-06/Roblox.exe'), fast_load=True); pe.parse_data_directories([1])
imp = {i.name.decode(): d.dll.decode() for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports if i.name}
loc = collections.defaultdict(list)
for l in open(R / 'out/one-build/run' / (gate + '.map'), errors='ignore'):
    m = re.match(r'\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+f?\s*i?\s*(\S+)', l)
    if m and m[1] in imp and 'dll' not in m[3].lower(): loc[m[3]].append(m[1])
print(sum(map(len, loc.values())), 'original-imported names defined locally in', gate)
for o, v in sorted(loc.items(), key=lambda x: -len(x[1])):
    print('%3d %-55s %-12s %s' % (len(v), o[:55], imp[v[0]], ' '.join(n[:60] for n in v[:3])))
