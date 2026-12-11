"""rldll.py [list|build] : canonical roc-lib stage objs (stage/*/ADDR.obj whose src/2008-06/ADDR.cpp says
// roc-lib: RECIPE FILE, RECIPE-dll exists, 0 __imp_ refs) were compiled from a unit preprocessed WITHOUT _DLL, so the STL is not dllimport and
the obj defines std::string members locally (0 __imp_ refs; 004908a0.obj: 854 KB). Those COMDATs win over msvcp90 and
the original's imports go missing (12-06: _String_val copy ctor, extra _Xlen). openrbx-client-dll (libs.py) is the
same tree + _DLL. build: recompile each with that recipe (same source text, flags, compiler; only the recipe name in the
roc-lib line differs) -> out/one-build/native-sources/cand/rldll/ADDR.obj and rounds-rldll-swaps.txt."""
import sys, re, os
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
H = Path(__file__).resolve().parent; R = H.parents[2]
sys.path.insert(0, str(R))
from roc.libs import RECIPES
BS = chr(92)
objs = [l.strip().strip('"') for l in open(H / 'canonical.rsp') if BS + 'stage' + BS in l]
cands = []
for o in objs:
    a = os.path.basename(o)[:8]; s = R / 'src/2008-06' / (a + '.cpp')
    if os.path.basename(o) == a + '.obj' and re.fullmatch(r'[0-9a-f]{8}', a) and s.exists():
        t = s.read_text(errors='ignore'); m = re.search(r'//\s*roc-lib:\s*(\S+)\s', t)
        if m and not m[1].endswith('-dll') and m[1] + '-dll' in RECIPES:
            cands.append((a, o, t, m[1]))
print(len(objs), 'stage objs;', len(cands), 'static-STL roc-lib units with a -dll recipe', sorted(set(c[3] for c in cands)))
if sys.argv[1:] == ['build']:
    from roc import match
    od = R / 'out/one-build/native-sources/cand/rldll'; od.mkdir(parents=True, exist_ok=True)
    def one(c):
        a, o, t, rc = c
        try:
            b = match.compile_text('2008-06', re.sub(r'(//\s*roc-lib:\s*)' + re.escape(rc) + r'(\s)', lambda m: m[1] + rc + '-dll' + m[2], t, count=1))
            b = b if isinstance(b, (bytes, bytearray)) else b[0]
        except Exception as e:
            return a, None, repr(e)[:80]
        p = od / (a + '.obj'); p.write_bytes(b); return a, str(p), o
    res = list(ThreadPoolExecutor(6).map(one, cands))
    ok = [(a, p, o) for a, p, o in res if p]
    for a, p, e in res:
        if not p: print('FAIL', a, e)
    open(H / 'rounds-rldll-swaps.txt', 'w').write(''.join('%s=%s\n' % (o, p) for a, p, o in ok))
    print(len(ok), 'built -> rounds-rldll-swaps.txt')
