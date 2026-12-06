"""xtp_pin_sweep.py: per XTP*.cpp with a nearmiss row <100, try WINVER pin variants on line 1 `// native-flags:`;
keep the variant with most exact rows (never fewer than current, no previously-exact row lost), else restore.
Resumable: xtp_pin_sweep.state.json. Writes xtp2-objs.txt / xtp2-swaps.txt. Scores via native_check_runner (same as nc_build)."""
import sys, json, subprocess, re, pathlib, shutil, threading
from concurrent.futures import ThreadPoolExecutor
R = pathlib.Path(r'C:\Users\colin\RoConstruct'); H = R / 'work/native-client/link'; NC = R / 'rebuild/2008-06/native-classes'
ST = H / 'xtp_pin_sweep.state.json'; state = json.loads(ST.read_text()) if ST.exists() else {}
reg = json.load(open(R / 'work/2008-06/identity-registry.json')); lock = threading.Lock()
rows = {}
for l in open(H / 'nearmiss.tsv'):
    p = l.rstrip('\n').split('\t')
    if len(p) > 5 and re.match(r'XTP', p[1]) and p[0] in reg: rows.setdefault(p[1], []).append((p[0], float(p[2]), reg[p[0]]['name']))
files = sorted(f for f, r in rows.items() if any(s < 100 for _, s, _ in r))
VARS = {'0400': ('0x0400',) * 3, '0500': ('0x0500',) * 3}
PIN = re.compile(r'\s*/D(_WIN32_WINNT|_WIN32_IE|WINVER)=\S+')
def setpin(txt, v):
    l1, rest = txt.split('\n', 1); l1 = PIN.sub('', l1.rstrip('\r')).rstrip()
    return l1 + ' /D_WIN32_WINNT=%s /D_WIN32_IE=%s /DWINVER=%s' % VARS[v] + '\n' + rest if v else txt
def score(f):
    m = H / ('_xps-%s.json' % f); stem = f[:-4]
    m.write_text(json.dumps({'jobs': [{'source': 'native-classes/%s' % f, 'checks': [{'addr': a, 'symbol': s} for a, _, s in rows[f]]}]}))
    o = subprocess.run([sys.executable, str(R / 'rebuild/2008-06/tests/native_check_runner.py'), '--workers', '1', 'run', str(m)], capture_output=True, text=True).stdout
    run = pathlib.Path(json.loads(o.strip().splitlines()[-1])['run']); res = {}
    for u in run.glob('unit-*'):
        for p in u.glob('*.json'):
            d = json.loads(p.read_text(errors='replace'))
            if isinstance(d, dict):
                for r in d.get('checks', []):
                    if isinstance(r, dict) and 'score' in r: res[r['addr']] = r['score'] >= 99.995 or r.get('status') == 'exact'
    m.unlink(); return res
def wb(p, b):
    import time
    for i in range(20):
        try: return p.write_bytes(b)
        except OSError: time.sleep(1.5)
    p.write_bytes(b)
def work(f):
    if f in state: return
    path = NC / f; orig = path.read_bytes(); txt = orig.decode('utf-8', 'surrogateescape')
    if not txt.startswith('// native-flags:'):
        state[f] = {'skip': 'no line1 flags'}; return
    cur = score(f); n0 = sum(cur.values()); ex0 = {a for a, e in cur.items() if e}; log = {'current': n0}; best = ('current', n0)
    try:
        for v in VARS:
            wb(path, setpin(txt, v).encode('utf-8', 'surrogateescape')); r = score(f); n = sum(r.values()); log[v] = n
            if ex0 - {a for a, e in r.items() if e}: log[v + '_regress'] = sorted(ex0 - {a for a, e in r.items() if e}); continue
            if n > best[1]: best = (v, n)
    finally: wb(path, orig)
    if best[0] != 'current': wb(path, setpin(txt, best[0]).encode('utf-8', 'surrogateescape'))
    log['kept'] = best[0]; log['gain'] = best[1] - n0; state[f] = log
    with lock: ST.write_text(json.dumps(state, indent=1))
if __name__ == '__main__':
    with ThreadPoolExecutor(2) as ex: list(ex.map(work, files))
    ST.write_text(json.dumps(state, indent=1))
    kept = [f for f, d in state.items() if d.get('gain', 0) > 0]
    if kept:
        out = subprocess.run([sys.executable, str(H / 'nc_build.py')] + [f for f in kept], capture_output=True, text=True, cwd=R).stdout
        canon = H / 'canonical.rsp'; ctext = canon.read_text().lower().replace(chr(92), '/')
        objs, swaps = [], []
        for l in out.splitlines():
            p = l.split()
            if len(p) > 2 and p[1] == 'ok':
                new = p[2]; base = pathlib.Path(new).name.lower()
                old = [x.strip('"') for x in canon.read_text().splitlines() if x.strip().strip('"').lower().replace(chr(92), '/').rsplit('/', 1)[-1] in (base, 'fresh_' + base)]
                (swaps.append('%s=%s' % (old[0], new)) if old else objs.append(new))
        (H / 'xtp2-objs.txt').write_text(''.join(o + chr(10) for o in objs)); (H / 'xtp2-swaps.txt').write_text(''.join(o + chr(10) for o in swaps))
    print('files', len(files), 'kept', len(kept), 'gain', sum(d.get('gain', 0) for d in state.values()))
