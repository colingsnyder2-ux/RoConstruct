"""Fail if a registered fix is missing or shadowed: python fix_gate.py MAP [LINKLOG]"""
import json, sys, pathlib
here = pathlib.Path(__file__).parent
fixes = json.load(open(here / 'fixes.json'))
prov = {}
for l in open(sys.argv[1], errors='replace'):
    p = l.split()
    if len(p) >= 4 and p[0][:3] == '000' and ':' in p[0]:
        prov.setdefault(p[1], p[-1])
bad = [(f['symbol'], prov.get(f['symbol'], 'MISSING'), f['obj']) for f in fixes if not prov.get(f['symbol'], '').endswith(f['obj'])]
for b in bad:
    print('FAIL %s provider=%s want=%s' % b)
print('fix_gate', 'PASS' if not bad else 'FAIL', '%d/%d' % (len(fixes) - len(bad), len(fixes)))
sys.exit(1 if bad else 0)
