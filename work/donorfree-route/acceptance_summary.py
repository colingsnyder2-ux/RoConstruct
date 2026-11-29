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
    ('callretarget', 'sweep-callretarget-20261128', 'run/RobloxQTCallRetarget.exe'),
    ('bindingdedup', 'sweep-bindingdedup-20261128', 'run/RobloxQTBindingDedup.exe'),
    ('bindingworld', 'sweep-bindingworld-20261128', 'run/RobloxQTBindingWorld.exe'),
    ('idfixfinal', 'sweep-idfixfinal-20261128', 'run/RobloxQTIDFIXFinal.exe'),
    ('ret8ir6', 'sweep-ret8ir6-20261128', 'run/RobloxQTRet8IR6.exe'),
]

# The minimal nine-slot ret-8 repair was tested as a candidate and rejected:
# its full cumulative insert sweep crashes ObjectValue and its Drag smoke is
# unstable in the full gate.  IR6 remains the only accepted safe fallback until
# a new candidate passes a clean whole runtime sweep and real PrintWindow proof.
PREFERRED_FINAL = 'ir6'

# Post-link candidates that are deliberately NOT accepted.  Each has a
# concrete, reproducible reason; see FINAL_EVIDENCE_REPORT.md.
REJECTED = {
    'bindingrootfix': ('static regression',
                       'linkexp/qt.map still encodes func_0070bdf0 -> 0x005dd850; '
                       'ret-8 slots patched to 0x0044cc10 audit as different_expected=10828'),
    'bindingfull': ('internal plan conflict',
                    'folded vtables share file offsets; 6437 patches collide and '
                    'the applier context check fails'),
    'idfix': ('residual World slots',
              'the source-identity relink splits func_0070bdf0 and func_00458e90 '
              'but leaves residual World/Notifier and ret-8 slots uncorrected'),
    'idfixfinal': ('runtime failure',
                   'IDFIX plus the 334-patch World/Notifier plan has valid static '
                   'counters but no startup window, 25/25 insert crashes, no '
                   'scorecard, and no valid PrintWindow proof'),
    'ret8idfix': ('startup crash',
                  'the same nine-slot ret-8 repair applied to the IDFIX relink '
                  'exits with 0xC0000005 in four seconds; only the IR6 base is safe'),
    'ret8ir6': ('runtime instability',
                'the nine-slot ret-8 repair passes isolated Drag and ObjectValue '
                'probes but fails the cumulative insert sweep (ObjectValue '
                '0xC0000096), loses a milestone result in one full gate, and '
                'crashes Drag 0xC0000005 in another; eight-slot variants also '
                'crash Drag on repeat. No PrintWindow proof was captured.'),
    'dragfix': ('rejected earlier plan',
                'the 567-patch dragfix plan and its executables were rejected '
                'before this candidate; do not reuse them'),
    'max': ('unsafe max build', 'rejected by the established gate'),
}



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


def capture_log(label):
    """Prefer corrected recapture logs over the stale popup-baseline logs."""
    recapture = H / 'auto' / ('recapture-camera-%s.log' % label)
    if recapture.exists():
        return recapture
    if label == 'ir6':
        return H / 'auto' / 'finish-validation-ir6-camera.log'
    return H / 'auto' / ('finish-validation-camera-%s.log' % label)


def printwindow_proven(label):
    """Only PrintWindow captures of a real Studio frame count as camera proof."""
    p = capture_log(label)
    if not p.exists():
        return False
    text = read_text(p)
    if text.count('PrintWindow= 1') < 2 or text.count('view stddev=') < 2:
        return False
    if text.count('class= Afx:') < 2:
        return False
    sizes = re.findall(r'size=\s*\((\d+),\s*(\d+)\)', text)
    return len(sizes) >= 2 and all(int(w) >= 600 and int(h) >= 400 for w, h in sizes[:2])


def camera_check(label):
    result = {}
    # The baseline comparison must also be a genuine PrintWindow capture.
    if not printwindow_proven(label) or not printwindow_proven('orig'):
        return {phase: 'PrintWindow proof missing' for phase in ('gui', 'run')}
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
    if not (S / 'full-audit.json').exists():
        rows.append({'label': label, 'exe': exe, 'status': 'static-only',
                     'accepted': False,
                     'note': 'full audit not generated; see FINAL_EVIDENCE_REPORT.md'})
        continue
    fa = load(S / 'full-audit.json')['direct_calls']['counts']
    # Use the frozen folded-identity convention for candidates that have one;
    # a fresh audit against the drifted split-identity map is not comparable.
    folded = H / 'auto' / ('%s-folded-recheck.json' % label)
    vt = load(folded if folded.exists() else S / 'vtable-audit.json')['slots']['matching_expected']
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
    if r.get('status') == 'static-only':
        print('%s %s: %s' % (r['label'], r['status'], r['note']))
        continue
    print('%s direct=%d/%d zero=%d vtable=%d runtime=%s camera=%s accepted=%s' % (
        r['label'], r['direct_matches'], r['direct_different'], r['direct_zero'],
        r['vtable_matches'], r['runtime_ok'], r['camera_ok'], r['accepted']))
    if r['runtime']['errors']:
        print('  runtime errors:', r['runtime']['errors'])
    print('  camera:', r['camera'])

accepted = [r for r in rows if r['accepted']]
preferred = next((r for r in rows if r['label'] == PREFERRED_FINAL and r['accepted']), None)
best = preferred
print('\nBEST ACCEPTED:', best['label'] if best else 'none')
print('PREFERRED FINAL:', PREFERRED_FINAL,
      'accepted=%s' % bool(preferred),
      'other_accepted=%s' % [r['label'] for r in accepted if r['label'] != PREFERRED_FINAL])
if best:
    print('  exe:', best['exe'])
    print('  direct matches:', best['direct_matches'])
    print('  direct differences:', best['direct_different'])
    print('  zero calls:', best['direct_zero'])
    print('  vtable matches:', best['vtable_matches'])
    print('  scorecard:', best['runtime']['scorecard'])
    print('  api counts:', best['runtime']['api'])
    print('  api failures (pre-existing):', best['runtime']['api_fails'])

summary = {'candidates': rows,
           'preferred_final': PREFERRED_FINAL,
           'preferred_accepted': bool(preferred),
           'accepted_labels': [r['label'] for r in accepted],
           'final_exe': best['exe'] if best else None,
           'rejected': [{'label': label, 'reason': reason[0], 'detail': reason[1]}
                        for label, reason in REJECTED.items()]}
(H / 'ACCEPTANCE_SUMMARY.json').write_text(json.dumps(summary, indent=2), encoding='utf-8')
print(H / 'ACCEPTANCE_SUMMARY.json')
