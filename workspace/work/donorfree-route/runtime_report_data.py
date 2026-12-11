"""Extract comparable runtime numbers from an isolated sweep folder."""
import json
import re
from pathlib import Path

H = Path(__file__).resolve().parent


def text(path):
    if not path.exists():
        return ''
    return path.read_bytes().replace(b'\x00', b'').decode('utf-8', errors='replace')


def count_scorecard(log):
    m = re.search(r'LEGACY SCORECARD:\s*(\d+)\s*/\s*(\d+)', log)
    return {'pass': int(m.group(1)), 'total': int(m.group(2))} if m else None


def collect(folder):
    S = H / 'auto' / folder
    out = {'folder': folder}
    p = S / 'featladder.json'
    if p.exists():
        rows = json.loads(p.read_text()).get('rows', [])
        out['featladder'] = {'ok': sum(r.get('ok') == 'ok' for r in rows), 'total': len(rows)}
    p = S / 'insertsweep.json'
    if p.exists():
        d = json.loads(p.read_text())
        bad = d.get('bad', {})
        out['insertsweep'] = {'cases': len(d.get('ours', {})), 'bad': len(bad), 'bad_detail': bad}
    p = S / 'propsweep.json'
    if p.exists():
        d = json.loads(p.read_text())
        out['propsweep'] = {'cases': d.get('cases', 0), 'crashes': len(d.get('crash', [])),
                            'orig_crashes': len(d.get('orig_crash', []))}
    p = S / 'sweep_report.json'
    if not p.exists():
        p = S / 'sweep-cases.json'
    if p.exists():
        d = json.loads(p.read_text())
        out['scenario'] = {'ok': sum(1 for v in d.values() if isinstance(v, dict) and v.get('result') == 'ok'),
                           'total': len(d)}
    log = text(S / 'scorecard.log')
    if log:
        out['scorecard'] = count_scorecard(log)
        out['scorecard_detail'] = [ln.strip() for ln in log.splitlines()
                                   if re.match(r'^\[T\d', ln.strip())]
    p = S / 'api_parity_scorecard.json'
    if not p.exists():
        p = S / 'api-parity.json'
    if p.exists():
        d = json.loads(p.read_text())
        c = d.get('counts', {})
        out['api_parity'] = {
            'pass': c.get('pass', 0),
            'fail': c.get('fail', 0),
            'original_failed': c.get('original_failed', 0),
            'unknown': c.get('original_unknown', 0) + c.get('client_unknown', 0),
            'complete': d.get('complete'),
            'client_hash': d.get('sha256', {}).get('client'),
        }
    return out


if __name__ == '__main__':
    import sys
    for folder in sys.argv[1:] or ('sweep-max2-20261128', 'sweep-vt-20261128', 'sweep-ir2-20261128'):
        print(folder, json.dumps(collect(folder), indent=2))
