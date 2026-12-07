"""cand_compile.py TAG EXTRA_FLAG SRC.cpp... : compile native-classes sources with their own native-flags plus EXTRA_FLAG (e.g. /D_MBCS)
into out/one-build/native-sources/cand/TAG/<stem>.obj (never a canonical obj path). Prints one line per source. Swap lines are
written by the caller (canonical obj path=cand obj)."""
import sys
from pathlib import Path
H = Path(__file__).resolve().parent; R = H.parents[2]
for p in (R, H.parent / 'layout', H.parent, R / 'rebuild/2008-06/tests'): sys.path.insert(0, str(p))
import native_check_runner as runner
tag, extra, srcs = sys.argv[1], sys.argv[2], sys.argv[3:]
od = R / 'out/one-build/native-sources/cand' / tag; od.mkdir(parents=True, exist_ok=True)
tc = runner.selected_toolchain({})
for n in srcs:
    s = (R / 'rebuild/2008-06/native-classes' / n).resolve(); o = od / (s.stem + '.obj')
    r = runner.rebuild.run(tc, 'cl', runner.compiler_flags(s) + extra.split() + ['/Fo' + str(o), str(s)], od)
    print(n, 'ok' if o.exists() else 'FAIL', o)
