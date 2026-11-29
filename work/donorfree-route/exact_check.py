"""Byte-check every function a native source defines against the 2008 exe (address from function-files.json by name).
    python work/donorfree-route/exact_check.py native-classes/Foo.cpp [...]"""
import json, subprocess, sys, os
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]; BASE = ROOT / 'rebuild/2008-06'
sys.path.insert(0, str(ROOT))
from roc import match
ff = json.loads((ROOT / 'work/native-client/layout/function-files.json').read_text())
by_name = {}
for a, v in ff.items():
    if isinstance(v, dict) and v.get('name'):
        by_name.setdefault(v['name'], a)
srcs = sys.argv[1:]
FUNC_STARTS = {json.loads(l)['addr'] for l in open(ROOT / 'work/2008-06/functions.jsonl') if l.strip()}
def run(jobs, tag):
    m = ROOT / 'work/donorfree-route/auto/exact_runs' / ('exact-%s-%d.json' % (tag, os.getpid()))   # per process: parallel workers used to overwrite one shared manifest
    m.parent.mkdir(exist_ok=True)
    m.write_text(json.dumps({'compiler_build': 21022, 'jobs': jobs}))
    p = subprocess.run([sys.executable, str(BASE / 'tests/native_check_runner.py'), 'run', str(m), '--workers', '8'],
                       cwd=ROOT, capture_output=True, text=True)
    if not p.stdout.strip():
        raise SystemExit('runner gave no result: ' + p.stderr.strip()[-400:])
    last = None
    for line in reversed(p.stdout.strip().splitlines()):   # a runner warning after the result line used to break the parse
        try:
            last = json.loads(line)
            if 'results' in last:
                break
        except ValueError:
            continue
    if not last or 'results' not in last:
        raise SystemExit('runner printed no result line: ' + p.stdout[-300:] + p.stderr[-300:])
    d = json.loads(Path(last['results']).read_text())
    return d if isinstance(d, list) else d['results']
first = run([{'source': s} for s in srcs], 'pass1')
jobs = []
for r in first:
    if r['status'] != 'complete':
        print('COMPILE FAIL', r['source'], (r.get('error') or '')[:80]); continue
    names = [f[0] for f in match.coff_functions(Path(r['object']).read_bytes())]
    import re as _re
    checks = [{'addr': by_name[n], 'symbol': n} for n in dict.fromkeys(names) if n in by_name]
    checks += [{'addr': _re.search(r'fn_([0-9a-f]{8})', n).group(1), 'symbol': n} for n in dict.fromkeys(names)
               if n not in by_name and _re.match(r'^[_@]?fn_[0-9a-f]{8}(@\d+)?$', n)]   # address-named drafts score too
    checks = [c for c in checks if c['addr'] in FUNC_STARTS]   # an address the runner doesn't know as a function start aborted the whole batch
    jobs.append({'source': Path(os.path.relpath(r['source'], BASE)).as_posix(), 'checks': checks})
_all = {}
for r in run(jobs, 'pass2'):
    for c in r.get('checks', []):
        _all[c['addr']] = [c['status'], c.get('score'), Path(r['source']).name]
    st = [c['status'] for c in r.get('checks', [])]
    bad = [(c['addr'], c['symbol'][:60], c.get('score')) for c in r.get('checks', []) if c['status'] != 'exact']
    print('%-40s exact %d/%d %s' % (Path(r['source']).name, st.count('exact'), len(st), bad[:4]))

if os.environ.get('EXACT_JSON'):
    Path(os.environ['EXACT_JSON']).write_text(json.dumps(_all))
