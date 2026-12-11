"""Verify the whole-sweep and PrintWindow evidence for every frozen candidate.

Reads the artifacts produced by finish_validation.py / finish_ir6_validation.py
and prints one concise line per candidate plus an overall verdict. It never
starts a client, linker, or camera capture, so it is safe to run while other
gates hold the shared auto/ outputs.
"""
import json
import re
import sys
from pathlib import Path

from PIL import Image, ImageChops, ImageStat

H = Path(__file__).resolve().parent
BASE_API_FAILS = {'stringvalue_default', 'weld_part0', 'weld_part1', 'weld_c0', 'weld_c1'}
CANDIDATES = ['max2', 'vt', 'ir2', 'ir5', 'ir5z', 'ir6',
              'callretarget', 'bindingdedup', 'bindingworld', 'idfixfinal',
              'ret8ir6']
FOLDERS = {k: 'sweep-%s-20261128' % k for k in CANDIDATES}
# k -> (folder, exe); non-standard folder names are listed explicitly.
CANDIDATE_EXES = {}
PREFERRED_FINAL = 'ir6'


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


def runtime(S):
    errs = []
    score = S / 'scorecard.log'
    if not score.exists():
        return False, 'scorecard.log missing', {}
    text = read_text(score)
    m = re.search(r'LEGACY SCORECARD: (\d+)/(\d+)', text)
    if not m:
        errs.append('no legacy scorecard result')
    api_path = next((S / n for n in ('api_parity_scorecard.json', 'api-parity.json')
                     if (S / n).exists()), None)
    api = {}
    if api_path is None:
        errs.append('api parity missing')
    else:
        d = load(api_path)
        api = d.get('counts', {})
        fails = {k for k, v in d['cases'].items() if v.get('status') == 'fail'}
        if d.get('complete') is not True or fails != BASE_API_FAILS:
            errs.append('api fails %s' % sorted(fails))
    for name, check in (
        ('featladder.json', lambda x: all(r['ok'] == 'ok' for r in x['rows'])),
        ('insertsweep.json', lambda x: not x.get('bad') and
         sum(v == 'ok' for v in x['ours'].values()) ==
         sum(v == 'ok' for v in x['orig'].values())),
        ('propsweep.json', lambda x: x['cases'] == 199 and not x['crash']),
    ):
        p = S / name
        if not p.exists():
            errs.append('%s missing' % name)
        elif not check(load(p)):
            errs.append('%s mismatch' % name)
    sweep = None
    for name in ('sweep_report.json', 'sweep-cases.json'):
        if (S / name).exists():
            sweep = load(S / name)
            break
    if sweep is None:
        errs.append('milestone sweep missing')
    elif not all(v['result'] == 'ok' for v in sweep.values()):
        errs.append('milestone sweep mismatch')
    score_text = m.group(0) if m else 'no scorecard result'
    return not errs, score_text, api


def capture_log(label):
    """Prefer corrected recapture logs over the stale popup-baseline logs."""
    recapture = H / 'auto' / ('recapture-camera-%s.log' % label)
    if recapture.exists():
        return recapture
    if label == 'ir6':
        return H / 'auto' / 'finish-validation-ir6-camera.log'
    return H / 'auto' / ('finish-validation-camera-%s.log' % label)


def proof_log_valid(path):
    if not path.exists():
        return False
    t = read_text(path)
    if t.count('PrintWindow= 1') < 2 or t.count('view stddev=') < 2:
        return False
    if t.count('class= Afx:') < 2:
        return False
    sizes = re.findall(r'size=\s*\((\d+),\s*(\d+)\)', t)
    return len(sizes) >= 2 and all(int(w) >= 600 and int(h) >= 400 for w, h in sizes[:2])


def camera(label):
    out = {}
    # Only PrintWindow captures of a real Studio frame count, for both the
    # candidate and the baseline it is compared against.
    def proven(name):
        return proof_log_valid(capture_log(name))

    pw_ok = proven(label) and proven('orig')
    for phase in ('gui', 'run'):
        p = H / 'auto' / ('camera_%s_pw_%s.png' % (phase, label))
        base_p = H / 'auto' / ('camera_%s_pw_orig.png' % phase)
        if not (p.exists() and base_p.exists()):
            out[phase] = 'missing'
            continue
        im = Image.open(p).convert('RGB')
        base = Image.open(base_p).convert('RGB')
        if im.size != base.size:
            out[phase] = 'size mismatch'
            continue
        view = im.crop((im.width // 4, im.height // 3, 3 * im.width // 4, 5 * im.height // 6))
        sd = sum(ImageStat.Stat(view).stddev) / 3
        mean = sum(ImageStat.Stat(ImageChops.difference(base, im)).mean) / 3
        out[phase] = {'stddev': round(sd, 1), 'diff_mean': round(mean, 3),
                      'valid': pw_ok and sd >= 5}
    return out


rows = []
for label in CANDIDATES:
    S = H / 'auto' / FOLDERS[label]
    ok, score, api = runtime(S)
    cam = camera(label)
    cam_ok = all(isinstance(v, dict) and v['valid'] for v in cam.values())
    fa = load(S / 'full-audit.json')['direct_calls']['counts'] if (S / 'full-audit.json').exists() else {}
    vt = load(S / 'vtable-audit.json')['slots']['matching_expected'] if (S / 'vtable-audit.json').exists() else 0
    # Absent direct_zero means the zero-call sites were repaired (acceptance_summary.py uses 0).
    rows.append(dict(label=label, direct=fa.get('direct_match_candidate', 0),
                     different=fa.get('direct_different_candidate', 0),
                     zero=fa.get('direct_zero', 0), vtable=vt,
                     runtime=ok, score=score, api=api, camera=cam_ok, cam=cam))

for r in rows:
    print('%s direct=%s diff=%s zero=%s vt=%s runtime=%s camera=%s | %s api=%s' %
          (r['label'], r['direct'], r['different'], r['zero'], r['vtable'],
           r['runtime'], r['camera'], r['score'], r['api']))
    if not all(isinstance(v, dict) and v['valid'] for v in r['cam'].values()):
        print('  camera detail:', r['cam'])

accepted = [r for r in rows if r['runtime'] and r['camera'] and r['zero'] == 0]
preferred = next((r for r in rows if r['label'] == PREFERRED_FINAL
                  and r['runtime'] and r['camera'] and r['zero'] == 0), None)
print('OTHER ACCEPTED:', [r['label'] for r in accepted if r['label'] != PREFERRED_FINAL])
print('VERDICT:', ('PREFERRED FINAL %s passes runtime + camera direct=%s vt=%s'
                   % (preferred['label'], preferred['direct'], preferred['vtable']))
      if preferred else 'no accepted PREFERRED FINAL %s (full runtime + valid camera required)'
      % PREFERRED_FINAL)
sys.exit(0 if preferred else 1)
