"""Find every fresh obj that breaks the quick walk test (iterative bisect).
python bisect_fresh.py [extra.obj ...]   -> appends culprits to fresh-exclude.txt
Assumes the baseline (canonical.rsp + extras, no fresh) passes."""
import subprocess, sys, os, pathlib
R = pathlib.Path(r'C:\Users\colin\RoConstruct'); H = R / 'work/native-client/link'
L = R / 'out/one-build/link'
PLACE = str(R / 'out/one-build/extracted-zip-maps/map-2006e-bulding-room__map.rbxl')
extra = sys.argv[1:]
EXC = H / 'fresh-exclude.txt'


def good(stems, tag):
    f = H / ('bisect-%s.txt' % tag); f.write_text('\n'.join(stems) or 'zzz')
    name = 'bisect-' + tag
    env = dict(os.environ, FRESH_ONLY=str(f))
    subprocess.run([sys.executable, str(H / 'build_rsp.py'), str(L / (name + '.in.rsp'))] + extra, env=env, check=True, capture_output=True)
    subprocess.run([sys.executable, str(R / 'work/donorfree-route/auto_link_triage.py'), 'gate', name, str(L / (name + '.in.rsp')), '--probe-secs', '1'], capture_output=True)
    r = subprocess.run([sys.executable, str(R / 'work/donorfree-route/walk_test.py'), '--quick', str(R / 'out/one-build/run' / (name + '.exe')), PLACE],
                       capture_output=True, text=True, timeout=120)
    ok = 'WALK_TEST PASS' in r.stdout
    print(tag, len(stems), 'pass' if ok else 'FAIL', flush=True)
    return ok


excl = set(EXC.read_text().lower().split()) if EXC.exists() else set()
pool = sorted(p.stem.lower() for p in (R / 'out/one-build/fresh').glob('*.obj') if p.stem.lower() not in excl)
n = 0
while not good(pool, 'all%d' % n):
    bad, i = pool, 0
    while len(bad) > 1:
        i += 1
        a, b = bad[:len(bad) // 2], bad[len(bad) // 2:]
        bad = a if not good(a, 'c%dr%d' % (n, i)) else b
    print('CULPRIT', bad[0], flush=True)
    with open(EXC, 'a') as fh:
        fh.write(bad[0] + '\n')
    pool.remove(bad[0]); n += 1
(H / 'fresh-good.txt').write_text('\n'.join(pool))
print('DONE good', len(pool), 'excluded', n, flush=True)
