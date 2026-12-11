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
to |= objdefs.lib_undefs('canonical.rsp')  # library members referencing a symbol count as referencers (playsolo78: IDTOString)
def dirs(p):  # (has CRT/TLS section, set of effective linker directives)
    crt, ds = False, set()
    for n, raw in objdefs.sections(p):
        if n.startswith(('.CRT$', '.tls')): crt = True
        if n == '.drectve': ds |= {t.decode('latin1') for t in re.findall(rb'/[A-Za-z]+(?::"[^"]*"|:\S+)?', raw)}
    return crt, ds
DI = {l: dirs(l.strip().strip('"')) for l in objs}
to |= {d.split('=', 1)[1].strip('"') for l in objs for d in DI[l][1] if d.lower().startswith('/alternatename:') and '=' in d}  # obj .drectve alias targets (playsolo78b: IDTOString toy target)
def active(p):  # CRT init/TLS always; directives only if no other obj carries the same directive (checked again below vs kept set)
    return DI['"%s"' % p if '"%s"' % p in DI else p][0]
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
cs = set(red); kept = set().union(*(DI[l][1] for l in objs if l not in cs))
red = [l for l in red if DI[l][1] <= kept]  # every directive of a dropped obj survives in a kept obj
out = (sys.argv[1] if len(sys.argv) > 1 else 'redun1') + '-droplines.txt'
open(out, 'w').write('\n'.join(red) + '\n'); print(len(red), 'redundant of', len(objs), '->', out)
