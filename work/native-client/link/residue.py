"""residue.py: per canonical obj, the 'residue' = its defined symbols that no earlier obj provides AND that are referenced
(obj undef ref or alias TO). Objs with small residue + many duplicate losses are cheap drop targets once the residue
is recovered natively. Writes residue.tsv (obj, residue_n, dup_n, crt, residue symbols...)."""
import os, re, json, collections, objdefs
rsp = [l.rstrip('\n') for l in open('canonical.rsp')]
objs = [l for l in rsp if l.strip().strip('"').lower().endswith('.obj') and os.path.exists(l.strip().strip('"'))]
C = '_objrefs.cache.json'; cache = json.load(open(C)) if os.path.exists(C) else {}
D = {}; U = collections.Counter()
for l in objs:
    p = l.strip().strip('"'); k = '%s|%d' % (p, os.path.getmtime(p))
    if k not in cache: cache[k] = [objdefs.syms(p), objdefs.syms(p, True)]
    D[l] = cache[k][0]; U.update(set(cache[k][1]))
json.dump(cache, open(C, 'w'))
to = set(m.group(1) for l in rsp for m in [re.match(r'"?/alternatename:[^=]+=(.*?)"?$', l.strip())] if m)
first = {}
for l in objs:
    for s in set(D[l]): first.setdefault(s, l)
rows = []
for l in objs:
    p = l.strip().strip('"')
    if 'native-sources' in p: continue  # source-built: fix in source instead
    res = [s for s in set(D[l]) if first[s] == l and (U[s] or s in to)]
    dup = sum(1 for s in set(D[l]) if first[s] != l)
    crt = any(n.startswith(('.CRT$', '.tls')) for n, _ in objdefs.sections(p))
    if dup: rows.append((len(res), dup, crt, os.path.basename(p), res))
rows.sort(key=lambda r: (r[0], -r[1]))
with open('residue.tsv', 'w') as o:
    for r in rows: o.write('%s\t%d\t%d\t%s\t%s\n' % (r[3], r[0], r[1], r[2], ' '.join(r[4])))
print(len(rows), 'source-less objs with dups; residue<=3:', sum(1 for r in rows if r[0] <= 3), 'their dups:', sum(r[1] for r in rows if r[0] <= 3))
for r in rows[:12]: print(r[0], r[1], r[2], r[3], ' '.join(x[:40] for x in r[4][:3]))
