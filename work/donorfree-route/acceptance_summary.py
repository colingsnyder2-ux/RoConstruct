"""Summarize which frozen candidate is safe to accept after full validation."""
import json
import re
from pathlib import Path

from PIL import Image, ImageChops, ImageStat

H = Path(__file__).resolve().parent
BASE_API_FAILS = {'stringvalue_default', 'weld_part0', 'weld_part1', 'weld_c0', 'weld_c1'}
CANDIDATES = [
    ('max2', 'sweep-max2-20261128', 'run/RobloxQTSweepMax2.exe'),
    ('vt', 'sweep-vt-20261128', 'run/RobloxQTSweepVT.exe'),
    ('ir2', 'sweep-ir2-20261128', 'run/RobloxQTSweepIR2.exe'),
    ('ir5', 'sweep-ir5-20261128', 'run/RobloxQTSweepIR5.exe'),
    ('ir5z', 'sweep-ir5z-20261128', 'run/RobloxQTSweepIR5Z.exe'),
    ('ir6', 'sweep-ir6-20261128', 'run/RobloxQTSweepIR6.exe'),
]


def load(path):
    data = path.read_bytes()
    for enc in ('utf-8-sig', 'utf-16', 'utf-8'):
        try:
            return json.loads(data.decode(enc))
        except (UnicodeDecodeError, json.JSONDecodeError):
            continue
    raise RuntimeError(str(path))


def read_text(path):
    data = path.read_bytes()
    for enc in ('utf-8-sig', 'utf-16', 'utf-8'):
        try:
            return data.decode(enc)
        except UnicodeDecodeError:
            continue
    return data.decode('utf-8', errors='replace')


def api_result(S):
    for name in ('api_parity_scorecard.json', 'api-parity.json'):
        p = S / name
        if p.exists():
            d = load(p)
            fails = {k for k, v in d['cases'].items() if v.get('status') == 'fail'}
            return (d.get('complete') is True and fails == BASE_API_FAILS,
                    d.get('counts', {}), fails)
    return False, {}, set()


def runtime_check(S):
    errors = []
    details = {}
    scorecard = S / 'scorecard.log'
    if not scorecard.exists():
        return False, {'errors': ['scorecard.log missing']}
    text = read_text(scorecard)
    m = re.search(r'LEGACY SCORECARD: (\d+)/(\d+)', text)
    if not m:
        errors.append('no legacy scorecard result')
    details['scorecard'] = m.group(1) if m else 'missing'

    for name, check in (
        ('featladder.json', lambda d: sum(r['ok'] == 'ok' for r in d['rows']) == len(d['rows'])),
        ('insertsweep.json', lambda d: not d.get('bad') and
         sum(v == 'ok' for v in d['ours'].values()) == sum(v == 'ok' for v in d['orig'].values())),
        ('propsweep.json', lambda d: d['cases'] == 199 and not d['crash']),
    ):
        p = S / name
        if not p.exists():
            errors.append('%s missing' % name)
            continue
        d = load(p)
        if not check(d):
            errors.append('%s mismatch' % name)

    sweep = None
    for name in ('sweep_report.json', 'sweep-cases.json'):
        if (S / name).exists():
            sweep = load(S / name)
            break
    if sweep is None:
        errors.append('milestone sweep result missing')
    elif sum(v['result'] == 'ok' for v in sweep.values()) != len(sweep):
        errors.append('milestone sweep mismatch')

    api_ok, counts, fails = api_result(S)
    details['api'] = counts
    details['api_fails'] = sorted(fails)
    if not api_ok:
        errors.append('API parity incomplete or new failures: %s' % sorted(fails - BASE_API_FAILS))
    details['errors'] = errors
    return not errors, details


def camera_check(label):
    result = {}
    for phase in ('gui', 'run'):
        p = H / 'auto' / ('camera_%s_pw_%s.png' % (phase, label))
        base_p = H / 'auto' / ('camera_%s_pw_orig.png' % phase)
        if not (p.exists() and base_p.exists()):
            result[phase] = 'missing'
            continue
        im = Image.open(p).convert('RGB')
        base = Image.open(base_p).convert('RGB')
        if im.size != base.size:
            result[phase] = 'size mismatch'
            continue
        view = im.crop((im.width // 4, im.height // 3, 3 * im.width // 4, 5 * im.height // 6))
        stddev = sum(ImageStat.Stat(view).stddev) / 3
        diff = ImageChops.difference(base, im)
        mean = sum(ImageStat.Stat(diff).mean) / 3
        result[phase] = {'stddev': round(stddev, 1), 'diff_mean': round(mean, 3),
                         'valid': stddev >= 5}
    return result


rows = []
for label, folder, exe in CANDIDATES:
    S = H / 'auto' / folder
    fa = load(S / 'full-audit.json')['direct_calls']['counts']
    vt = load(S / 'vtable-audit.json')['slots']['matching_expected']
    runtime_ok, runtime = runtime_check(S)
    camera = camera_check(label)
    camera_ok = all(isinstance(v, dict) and v['valid'] for v in camera.values())
    rows.append({'label': label, 'exe': exe,
                 'direct_matches': fa['direct_match_candidate'],
                 'direct_different': fa['direct_different_candidate'],
                 'direct_zero': fa.get('direct_zero', 0),
                 'vtable_matches': vt,
                 'runtime_ok': runtime_ok, 'runtime': runtime,
                 'camera_ok': camera_ok, 'camera': camera,
                 'accepted': runtime_ok and camera_ok})

for r in rows:
    print('%s direct=%d/%d zero=%d vtable=%d runtime=%s camera=%s accepted=%s' % (
        r['label'], r['direct_matches'], r['direct_different'], r['direct_zero'],
        r['vtable_matches'], r['runtime_ok'], r['camera_ok'], r['accepted']))
    if r['runtime']['errors']:
        print('  runtime errors:', r['runtime']['errors'])
    print('  camera:', r['camera'])

accepted = [r for r in rows if r['accepted']]
best = max(accepted, key=lambda r: (r['direct_matches'], -r['direct_zero'], r['vtable_matches'])) if accepted else None
print('\nBEST ACCEPTED:', best['label'] if best else 'none')
if best:
    print('  exe:', best['exe'])
    print('  direct matches:', best['direct_matches'])
    print('  direct differences:', best['direct_different'])
    print('  zero calls:', best['direct_zero'])
    print('  vtable matches:', best['vtable_matches'])
    print('  scorecard:', best['runtime']['scorecard'])
    print('  api counts:', best['runtime']['api'])
    print('  api failures (pre-existing):', best['runtime']['api_fails'])

(H / 'ACCEPTANCE_SUMMARY.json').write_text(json.dumps(rows, indent=2), encoding='utf-8')
print(H / 'ACCEPTANCE_SUMMARY.json')
