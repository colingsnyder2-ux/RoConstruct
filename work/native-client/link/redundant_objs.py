"""redundant_objs.py [OUTPREFIX]: canonical objs whose symbols are all either defined by another canonical obj or
never referenced (no obj undef ref, no /alternatename TO). Dropping one cannot add an unresolved symbol.
Writes OUTPREFIX-droplines.txt (default redun1)."""
import os, re, sys, json, collections, objdefs
C = os.path.join(os.path.dirname(os.path.abspath(__file__)), '_objrefs.cache.json')
rsp = [l.rstrip('\n') for l in open('canonical.rsp')]
objs = [l for l in rsp if l.strip().strip('"').lower().endswith('.obj') and os.path.exists(l.strip().strip('"'))]
cache = json.load(open(C)) if os.path.exists(C) else {}
D = {}; U = collections.Counter(); ch = 0
for l in objs:
    p = l.strip().strip('"'); k = '%s|%d' % (p, os.path.getmtime(p))
    if k not in cache: cache[k] = [objdefs.syms(p), objdefs.syms(p, True)]; ch = 1
    D[l] = cache[k][0]; U.update(set(cache[k][1]))
if ch: json.dump(cache, open(C, 'w'))
defc = collections.Counter(s for v in D.values() for s in set(v))
to = set(m.group(1) for l in rsp for m in [re.match(r'"?/alternatename:[^=]+=(.*?)"?$', l.strip())] if m)
def active(p):  # obj has effects beyond its external symbols: linker directives or CRT init/term/TLS sections
    for n, raw in objdefs.sections(p):
        if n.startswith(('.CRT$', '.tls')) or (n == '.drectve' and re.search(rb'/(alternatename|include|export|merge|section|entry)', raw, re.I)): return True
    return False
red = [l for l in objs if D[l] and not active(l.strip().strip('"')) and all(defc[s] > 1 or (not U[s] and s not in to) for s in D[l])]
# an obj counted as "other definer" for another candidate may itself be dropped: keep only candidates whose duplicate symbols have a definer outside the candidate set
# 1:1 rule: drop only LOSERS - for every duplicated symbol an EARLIER obj (link order) that is not itself dropped already
# provides it, so the winning definition never changes; unique symbols must be unreferenced.
first = {}
for l in objs:
    for s in set(D[l]): first.setdefault(s, l)
pos = {l: i for i, l in enumerate(objs)}
red = [l for l in red if all((defc[s] > 1 and first[s] != l and pos[first[s]] < pos[l]) or (defc[s] == 1 and not U[s] and s not in to) for s in D[l])]
cs = set(red); red = [l for l in red if all(first[s] not in cs or defc[s] == 1 for s in D[l])]
out = (sys.argv[1] if len(sys.argv) > 1 else 'redun1') + '-droplines.txt'
open(out, 'w').write('\n'.join(red) + '\n'); print(len(red), 'redundant of', len(objs), '->', out)
