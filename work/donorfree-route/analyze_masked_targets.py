"""Check whether group targets are all masked-identical to the original body."""
import json
from pathlib import Path

H = Path(__file__).resolve().parent
for label in ('linked-audit-20261128', 'sweep-ir2-20261128'):
    S = H / 'auto' / label
    groups = json.loads((S / 'direct-groups.json').read_text())['groups']
    rows = {r['orig']: r for r in json.loads((S / 'report.json').read_text())['rows']}
    # report rows keyed by original VA; linked candidates are values of 'linked'
    linked = {r['linked']: r for r in rows.values() if r.get('linked')}
    print('\n===', label, '===')
    counts = {}
    for g in groups:
        orig = g['original_target']
        actual = g['actual']
        expected = g['expected']
        o = rows.get(orig, {})
        a = linked.get(actual, {})
        e = linked.get(expected, {})
        key = (bool(o.get('masked_equal')),
               bool(a.get('masked_equal')),
               bool(e.get('masked_equal')),
               actual == '00000000',
               all(s['caller_masked_equal'] for s in g['sites']))
        counts[key] = counts.get(key, 0) + 1
    for key, n in sorted(counts.items(), key=lambda kv: -kv[1]):
        print(' orig_masked=%s actual_masked=%s expected_masked=%s zero=%s callers=%s -> %d groups' % (*key, n))

    print('\nAccepted handler group detail:')
    g = next(x for x in groups if x['original_target'] == '00401680')
    for name, va in (('orig', g['original_target']), ('actual', g['actual']), ('expected', g['expected'])):
        r = rows.get(va) or linked.get(va)
        print(' ', name, va, {k: r.get(k) for k in ('orig', 'linked', 'masked_equal', 'masked_bytes', 'size', 'owner')} if r else None)

    print('\nZero groups detail:')
    for g in groups:
        if g['actual'] != '00000000':
            continue
        print(' ', json.dumps({k: g[k] for k in ('original_target', 'expected', 'actual', 'target_size')}))
        for name, va in (('orig', g['original_target']), ('actual', g['actual']), ('expected', g['expected'])):
            r = rows.get(va) or linked.get(va)
            print('    ', name, va, {k: r.get(k) for k in ('orig', 'linked', 'masked_equal', 'masked_bytes', 'size', 'owner')} if r else None)
