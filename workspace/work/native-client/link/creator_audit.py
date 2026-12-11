"""creator_audit.py [--fix]: compare registry ?create@Creator@?$FactoryProduct names with the RTTI Creator class of the vtable slot-0 holder (COL offset 0, single vtable)."""
import json, re, sys, collections, os
H = os.path.dirname(os.path.abspath(__file__)); REG = os.path.join(H, '../../2008-06/identity-registry.json')
SUF = '@@UBE?AV?$shared_ptr@VObject@RBX@@@boost@@XZ'
vt = collections.defaultdict(set)
for l in open(os.path.join(H, 'rtti-vtables.tsv')).read().splitlines()[1:]:
    p = l.split('\t')
    if p[1].startswith('Creator@?$FactoryProduct') and p[2] == '0': vt[p[3]].add((p[0], p[1], p[4]))
r = json.load(open(REG)); rows = []
def X(n):
    m = re.search(r'FactoryProduct@V(.+?)@(?:RBX@@V|VInstance|VItem|VSoundChannel|\$1)', n); return m.group(1) if m else n[:50]
for a, e in sorted(r.items()):
    n = e.get('name') or ''
    if not n.startswith('?create@Creator@?$FactoryProduct'): continue
    v = vt.get(a); good = '?create@' + next(iter(v))[1] + SUF if v else ''
    if not v: vd = 'NO-RTTI'
    elif len(v) > 1 or next(iter(v))[2] != '0': vd = 'AMBIGUOUS'
    else: vd = 'OK' if good == n else 'MISMATCH'
    rows.append((a, n, good, vd))
with open(os.path.join(H, 'creator-audit.tsv'), 'w') as f:
    f.write('addr\tregistry_X\trtti_X\tverdict\tvtable\tcorrect_name\n')
    for a, n, g, vd in rows: f.write('%s\t%s\t%s\t%s\t%s\t%s\n' % (a, X(n), X(g) if g else '', vd, next(iter(vt[a]))[0] if a in vt else '', g))
print(collections.Counter(x[3] for x in rows))
if '--fix' in sys.argv:
    k = 0
    for a, n, g, vd in rows:
        if vd != 'MISMATCH': continue
        e = r[a]; e['name'] = g; e['name_source'] = 'rtti-creator-fix'
        e['evidence'] = [x for x in e['evidence'] if x.get('kind') != 'decorated-signature'] + [
            {'kind': 'rtti-col-verified-creator', 'vtable': next(iter(vt[a]))[0], 'old_name': n},
            {'kind': 'decorated-signature', 'symbol': g}]
        e['owner_class'] = 'Creator@' + g.split('?create@Creator@')[1].split('@@UBE')[0] + ' (RTTI)'
        e.pop('signature', None); k += 1
    json.dump(r, open(REG, 'w'), indent=1, sort_keys=True); print('fixed', k)
