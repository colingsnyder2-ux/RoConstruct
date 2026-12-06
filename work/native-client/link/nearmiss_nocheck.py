"""Classify nearmiss.tsv no-check rows -> nearmiss-nocheck.tsv (static)."""
import os, re, json, collections
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
reg = json.load(open(R + '/work/2008-06/identity-registry.json'))
fn = {}
for l in open(R + '/work/2008-06/functions.jsonl'):
    f = json.loads(l); fn[f['addr']] = f
rt = {}
for l in list(open('rtti-func-names.tsv'))[1:]:
    p = l.rstrip('\n').split('\t'); rt[p[0]] = p[1]
A8 = re.compile(r'(?<![0-9a-fA-F])(00[4-6][0-9a-fA-F]{5})(?![0-9a-fA-F])')
A6 = re.compile(r'(?:fn|func|sub|loc)_([4-6][0-9a-fA-F]{5})(?![0-9a-fA-F])')
D = R + '/rebuild/2008-06/native-classes'
src = collections.defaultdict(set)
for n in os.listdir(D):
    try: t = open(os.path.join(D, n), errors='ignore').read()
    except OSError: continue
    for a in A8.findall(n + t): src[a.lower()].add(n)
    for a in A6.findall(t): src['00' + a.lower()].add(n)
CRT = re.compile(r'__ehhandler|\$catch|\$unwind|\?\?_[EG]|\?\?__E|`vector deleting|`scalar deleting|__catch|__unwind|`dynamic (initializer|atexit)|`vftable|thunk|__cxx|^_?__')
cnt = collections.Counter(); out = []
for l in list(open('nearmiss.tsv'))[1:]:
    p = l.rstrip('\n').split('\t')
    if p[5] != 'no-check': continue
    a = p[0]; f = fn[a]; name = reg.get(a, {}).get('name', '')
    ph = not name or bool(re.match(r'(fn|func|sub)_', name))
    if f['size'] <= 8: c = 'tiny'
    elif CRT.search(name): c = 'crt-generated'
    elif a in src: c = 'in-native-source-not-in-census'
    else: c = 'no-native-source'
    tag = rt.get(a, '')
    cnt[(c, ph, bool(tag))] += 1
    out.append((a, c, 'placeholder' if ph else 'named', f['size'], tag, ';'.join(sorted(src.get(a, []))[:3])))
with open('nearmiss-nocheck.tsv', 'w') as o:
    o.write('addr\tclass\tregname\tsize\trtti_class\tnative_sources\n')
    for r in out: o.write('\t'.join(map(str, r)) + '\n')
print(len(out), 'no-check; placeholder', sum(1 for r in out if r[2] == 'placeholder'), '; rtti-tagged', sum(1 for r in out if r[4]))
for c in sorted(set(k[0] for k in cnt)):
    print(c, sum(v for k, v in cnt.items() if k[0] == c), 'placeholder', sum(v for k, v in cnt.items() if k[0] == c and k[1]), 'rtti', sum(v for k, v in cnt.items() if k[0] == c and k[2]))
