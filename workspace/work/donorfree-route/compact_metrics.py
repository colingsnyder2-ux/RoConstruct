"""Print compact static metrics for all audit folders."""
import json
from pathlib import Path

H = Path(__file__).resolve().parent
FOLDERS = [
    'linked-audit-20261128', 'sweep-20261128', 'sweep-max2-20261128',
    'sweep-vt-20261128', 'sweep-ir-20261128', 'sweep-ir2-20261128',
    'sweep-ir3-20261128', 'sweep-ir3z-20261128', 'sweep-ir4-20261128',
    'sweep-ir4z-20261128', 'sweep-ir5-20261128', 'sweep-ir5z-20261128',
]
for name in FOLDERS:
    S = H / 'auto' / name
    try:
        fa = json.loads((S / 'full-audit.json').read_text())
        ic = json.loads((S / 'import-call-audit.json').read_text())['counts']
        da = json.loads((S / 'import-data-reference-audit.json').read_text())['counts']
        vt = json.loads((S / 'vtable-audit.json').read_text())['slots']
        dc = fa['direct_calls']['counts']
        print('%-26s direct=%d/%d zero=%d import=%d/unpaired%d data=%d/unpaired%d vt=%d/%d' % (
            name, dc['direct_match_candidate'], dc['direct_different_candidate'],
            dc.get('direct_zero', 0), ic['same_import'], ic.get('unpaired', 0),
            da['same'], da.get('unpaired', 0), vt['matching_expected'], vt['different_expected']))
    except Exception as e:
        print(name, 'ERROR', repr(e))
