"""Apply rtti-rename-candidates.tsv to work/2008-06/identity-registry.json.
Dry-run default; --apply backs up to identity-registry.<date>-pre-rtti.json then writes.
Applies only: confidence=high, n_vtables==1, registry entry placeholder (func_/fn_/sub_ name), not in collisions.
Never overwrites a non-placeholder name (listed as conflicts). Also counts canonical.rsp refs to applied placeholders."""
import csv, json, os, re, sys, shutil, datetime, collections
H = os.path.dirname(os.path.abspath(__file__)); W = os.path.join(H, '..', '..')
REG = os.path.join(W, '2008-06', 'identity-registry.json')
rows = list(csv.DictReader(open(os.path.join(H, 'rtti-rename-candidates.tsv')), delimiter='\t'))
meth = {r['addr']: r['method'] for r in csv.DictReader(open(os.path.join(H, 'rtti-method-names.tsv')), delimiter='\t')}
coll = {r['address'] for r in csv.DictReader(open(os.path.join(H, 'rtti-collisions.tsv')), delimiter='\t')}
reg = json.load(open(REG))
PH = re.compile(r'^(func|fn|sub)_[0-9a-f]{8}$')
skip = collections.Counter(); conf = []; todo = []
for r in rows:
    a = r['address']; e = reg.get(a)
    if e is None: skip['no registry entry'] += 1; continue
    if not (e.get('placeholder') and PH.match(e['name'])):
        conf.append((a, e['name'][:60], r['inferred'][:50])); continue
    if r['confidence'] != 'high' or r['n_vtables'] != '1':
        skip['not high/single-vtable (%s,n=%s)' % (r['confidence'], 'multi' if r['n_vtables'] != '1' else '1')] += 1; continue
    if a in coll: skip['collision'] += 1; continue
    cls, _, slot = r['inferred'].rpartition('::')
    todo.append((a, e['name'], '%s::%s' % (cls, meth.get(a) or slot)))
print('apply', len(todo), 'conflicts', len(conf), dict(skip))
for c in conf[:15]: print(' conflict', *c)
rsp = open(os.path.join(H, 'canonical.rsp'), errors='replace').read()
n = sum(len(re.findall(r'(?<![0-9a-z_])' + re.escape(old) + r'(?![0-9a-z])', rsp)) for _, old, _ in todo)
print('rsp refs to applied placeholders:', n)
if '--apply' in sys.argv:
    bk = REG.replace('.json', '.%s-pre-rtti.json' % datetime.date.today().isoformat())
    if not os.path.exists(bk): shutil.copy2(REG, bk)
    for a, old, new in todo:
        e = reg[a]; e['name'] = new; e['name_source'] = 'rtti-slot'; e['placeholder'] = False
        e['evidence'].append({'kind': 'rtti-col-vtable-slot', 'previous_name': old})
    json.dump(reg, open(REG, 'w'), indent=1, sort_keys=True)
    print('applied; backup', bk)
