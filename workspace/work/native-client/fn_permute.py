"""fn_permute.py [--jobs 4] [--only A,B] : roc/mutate.py permuter on PARKED per-function Fn_ADDR.cpp near misses.
Same compile/score as native_permute.py (native toolchain 21022, roc.match.check_text). A 100 variant is written to
Fn_ADDR.cpp (old file kept as .prepermute) and must pass stg_pipeline (exact + thr5 + call check), else it's restored.
Closer non-exact variants go to permute/ADDR/fn-best.cpp for the next round/agent."""
import argparse, hashlib, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[1]
sys.path.insert(0, str(ROOT))
from roc import match, mutate, native_bulk, rebuild  # noqa: E402
ap = argparse.ArgumentParser(); ap.add_argument('--jobs', type=int, default=4); ap.add_argument('--only', default='')
args = ap.parse_args()
NC = ROOT / 'rebuild/2008-06/native-classes'; WORK = HERE / 'permute'
RUNNER = native_bulk.checker(); TC = rebuild.toolchain(21022)
def make_check(addr, flags_line):
    def check(client, address, text, flags=None, include_diagnosis=False):
        base = WORK / addr / hashlib.sha1(text.encode('utf-8', 'replace')).hexdigest()[:16]; base.mkdir(parents=True, exist_ok=True)
        src, folder = base / 'probe.cpp', base / 'job'; obj = folder / 'candidate.obj'
        if not obj.is_file():
            if folder.is_dir(): raise match.CompileError('native compile failed earlier')
            src.write_text(flags_line + '\n' + text)
            obj = Path(RUNNER.compile_job({'source': str(src), 'checks': [], 'ranges': [], 'layouts': []}, folder, TC).get('object') or obj)
        if not obj.is_file(): raise match.CompileError('native compile failed')
        return match.check_text(client, address, text, flags, include_diagnosis=include_diagnosis, obj=obj.read_bytes())
    return check
def one(addr):
    f = NC / ('Fn_%s.cpp' % addr); text = f.read_text(errors='replace'); first, rest = text.split('\n', 1)
    if not first.startswith('// native-flags:'): return addr, 'skip', 0, 0
    check = make_check(addr, first)
    try: base = check('2008-06', addr, rest)[0]
    except Exception: return addr, 'no-compile', 0, 0
    try: score, best, tried = mutate.improve('2008-06', addr, rest, check=check, guided=True, permute=True)[:3]
    except Exception as e: return addr, 'error ' + repr(e)[:50], base, base
    if score < 100:
        if score > base: (WORK / addr / 'fn-best.cpp').write_text(first + '\n' + best)
        return addr, 'improved' if score > base else 'no-gain', base, score
    return addr, ('hit', first + '\n' + best), base, score
todo = [a for a in args.only.split(',') if a] or sorted(p.stem[3:] for p in NC.glob('Fn_*.cpp') if 'parked' in p.read_text(errors='replace')[:4000].lower())
hits = []
with ThreadPoolExecutor(args.jobs) as pool:
    for addr, st, base, score in pool.map(one, todo):
        if isinstance(st, tuple): hits.append((addr, st[1])); st = 'bytes-100'
        print(addr, st, '%.2f -> %.2f' % (base, score), flush=True)
for addr, new in hits:  # prove through the real pipeline; restore on failure
    f = NC / ('Fn_%s.cpp' % addr); old = f.read_text(errors='replace'); (NC / ('Fn_%s.cpp.prepermute' % addr)).write_text(old)
    lines = new.split('\n'); keep = [l for l in old.split('\n')[1:4] if l.startswith('//') and ('hand-written' in l or 'roc-sym' in l)]
    f.write_text('\n'.join(lines[:1] + keep + lines[1:]))
    out = subprocess.run([sys.executable, 'stg_pipeline.py', '--only', '--redo', '--out', 'rounds-perm', '--src', '../../../rebuild/2008-06/native-classes/Fn_ADDR.cpp', '--addrs', addr], cwd=HERE / 'link', capture_output=True, text=True).stdout
    ok = any(l.startswith(addr) and 'EXACT' in l for l in out.splitlines())
    if not ok: f.write_text(old)
    print(addr, 'PIPELINE EXACT' if ok else 'pipeline-rejected (restored)', flush=True)
print('fn_permute: %d targets, %d bytes-100' % (len(todo), len(hits)))
