"""Print a compact, comparable summary of runtime sweep results."""
import json
import sys
from pathlib import Path

H = Path(__file__).resolve().parent


def load(path):
    p = H / path
    return json.loads(p.read_text()) if p.exists() else None


for label in sys.argv[1:] or ('sweep-vt-20261128', 'sweep-ir-20261128'):
    S = H / 'auto' / label
    print('\n===', label, '===')
    fl = load(S / 'featladder.json')
    if fl:
        rows = fl.get('rows', [])
        print('featladder: %d/%d ok' % (sum(r.get('ok') == 'ok' for r in rows), len(rows)))
        for r in rows:
            if r.get('ok') != 'ok':
                print('  FAIL', r)
    ins = load(S / 'insertsweep.json')
    if ins:
        bad = ins.get('bad', {})
        print('insertsweep: %d cases, bad=%d %s' % (len(ins.get('ours', {})), len(bad), bad))
    prop = load(S / 'propsweep.json')
    if prop:
        print('propsweep: %d cases, crashes=%d, orig_crashes=%d' %
              (prop.get('cases', 0), len(prop.get('crash', [])), len(prop.get('orig_crash', []))))
        for c in prop.get('crash', []):
            print('  CRASH', c)
    cases = load(S / 'sweep_report.json')
    if cases:
        ok = sum(1 for v in cases.values() if isinstance(v, dict) and v.get('result') == 'ok')
        print('scenario cases: %d/%d ok' % (ok, len(cases)))
        for k, v in cases.items():
            if not isinstance(v, dict) or v.get('result') != 'ok':
                print('  FAIL', k, v)
    sc = load(S / 'codex-feature-scorecard.json')
    if sc:
        print('scorecard file:', sc)
    ap = load(S / 'api_parity_scorecard.json')
    if ap:
        print('api parity:', json.dumps(ap)[:600])
