"""Bisect fresh objs that break startup: python bisect_fresh.py (uses exc_probe-style msgbox/uncaught check via walk_test alive at 15s)"""
import subprocess, sys, os, pathlib, json
R = pathlib.Path(r'C:\Users\colin\RoConstruct'); H = R / 'work/native-client/link'
L = R / 'out/one-build/link'
extra = ['GUI_TopMenuBar_exact.obj', 'GUI_UnifiedWidgetLayout_exact.obj', 'TypedPropertyDescriptorValueOrderMember2008.obj']
def good(stems, tag):
    f = H / ('bisect-%s.txt' % tag); f.write_text('\n'.join(stems))
    name = 'bisect-' + tag
    env = dict(os.environ, FRESH_ONLY=str(f))
    subprocess.run([sys.executable, str(H / 'build_rsp.py'), str(L / (name + '.in.rsp'))] + extra, env=env, check=True, capture_output=True)
    subprocess.run([sys.executable, str(R / 'work/donorfree-route/auto_link_triage.py'), 'gate', name, str(L / (name + '.in.rsp')), '--probe-secs', '1'], capture_output=True)
    r = subprocess.run([sys.executable, str(R / 'work/donorfree-route/walk_test.py'), str(R / 'out/one-build/run' / (name + '.exe')),
                        str(R / 'out/one-build/extracted-zip-maps/map-2006e-bulding-room__map.rbxl')], capture_output=True, text=True, timeout=120)
    ok = 'died_at=None' in r.stdout
    print(tag, len(stems), 'alive' if ok else 'DIES', flush=True)
    return ok
allf = sorted(p.stem.lower() for p in (R / 'out/one-build/fresh').glob('*.obj'))
bad = allf
i = 0
while len(bad) > 1:
    i += 1
    a, b = bad[:len(bad)//2], bad[len(bad)//2:]
    bad = a if not good(a, 'r%da' % i) else b
print('CULPRIT', bad)
