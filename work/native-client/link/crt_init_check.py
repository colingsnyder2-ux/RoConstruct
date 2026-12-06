"""crt_init_check.py [OUTPREFIX=crtdrop1]: classify canonical objs whose only keep-reason is .CRT$X* initializers.
SAFE = every defined-elsewhere DATA symbol their initializers touch is also touched by a kept obj's initializer or
is unreferenced by other kept code. Writes OUTPREFIX-droplines.txt and crt-init.tsv (obj, verdict, unique-init syms).
Initializer analysis: .CRT$X* relocs -> init fns; follow relocs of the fn's byte range + static (class 3) code helpers
in the same obj (transitively); touched = non-static data symbols (defined as non-code in some canonical obj)."""
import os, re, sys, json, collections, objdefs
rsp = [l.rstrip('\n') for l in open('canonical.rsp')]
objs = [l for l in rsp if l.strip().strip('"').lower().endswith('.obj') and os.path.exists(l.strip().strip('"'))]
P = {l: l.strip().strip('"') for l in objs}
C = '_objrefs.cache.json'; cache = json.load(open(C)) if os.path.exists(C) else {}
D = {}; Uo = {}
for l in objs:
    p = P[l]; k = '%s|%d' % (p, os.path.getmtime(p))
    if k not in cache: cache[k] = [objdefs.syms(p), objdefs.syms(p, True)]
    D[l] = cache[k][0]; Uo[l] = set(cache[k][1])
json.dump(cache, open(C, 'w'))
defc = collections.Counter(s for v in D.values() for s in set(v))
to = set(m.group(1) for l in rsp for m in [re.match(r'"?/alternatename:[^=]+=(.*?)"?$', l.strip())] if m)
to |= objdefs.lib_undefs('canonical.rsp')  # library members referencing a symbol count as referencers (playsolo78: IDTOString)
first = {}
for l in objs:
    for s in set(D[l]): first.setdefault(s, l)
pos = {l: i for i, l in enumerate(objs)}
def dirs(p):
    crt, tls, ds = False, False, set()
    for n, raw in objdefs.sections(p):
        if n.startswith('.CRT$'): crt = True
        if n.startswith('.tls'): tls = True
        if n == '.drectve': ds |= {t.decode('latin1') for t in re.findall(rb'/[A-Za-z]+(?::"[^"]*"|:\S+)?', raw)}
    return crt, tls, ds
DI = {l: dirs(P[l]) for l in objs}
to |= {d.split('=', 1)[1].strip('"') for l in objs for d in DI[l][2] if d.lower().startswith('/alternatename:') and '=' in d}  # obj .drectve alias targets (playsolo78b: IDTOString toy target)
# ---- candidates by the redundant_objs rules, CRT allowed
def passes(l): return D[l] and not DI[l][1] and all((defc[s] > 1 and first[s] != l and pos[first[s]] < pos[l]) or (defc[s] == 1 and not any(s in Uo[o] for o in objs if o != l) and s not in to) for s in D[l])
R0 = [l for l in objs if passes(l) and 'native-sources' not in P[l] or (passes(l) and DI[l][0])]
R0 = list(dict.fromkeys(R0))
# ---- global data symbol set (defined external in a non-code section somewhere)
CODE = 0x20; DATA = set(); INIT = {}
def analyse(l):
    """-> touched data-symbol set of the obj's initializers (None if no init)."""
    secs, syms, _ = objdefs.symtab(P[l]); rl = objdefs.relocs(P[l])
    # per-section sorted function starts for range limiting
    starts = collections.defaultdict(list)
    for s in syms:
        if s and s[1] > 0: starts[s[1]].append(s[4])
    for v in starts.values(): v.sort()
    bynm = {s[0]: s for s in syms if s and s[1] > 0 and s[2] in (2, 3) and secs[s[1] - 1][1] & CODE}
    roots = [t for si, L in rl.items() if secs[si - 1][0].startswith('.CRT$') for _, t, _ in L]
    if not roots: return None
    touched, seen, stack = set(), set(), list(roots)
    while stack:
        f = stack.pop()
        if f in seen: continue
        seen.add(f); s = bynm.get(f)
        if not s: continue
        si, v = s[1], s[4]; vs = starts[si]; nxt = next((x for x in vs if x > v), 1 << 31)
        whole = secs[si - 1][0] != '.text' and not secs[si - 1][0].startswith('.text$') or True
        for off, t, ty in rl.get(si, []):
            if v <= off < nxt:
                ts = bynm.get(t)
                if ts and ts[2] == 3: stack.append(t)   # static helper in same obj
                elif not t.startswith(('??_C@', '??_7', '??_R', '__imp_', '??_8')): touched.add(t)  # skip read-only literals/vtables/RTTI
    return touched
for l in objs:
    pass
crtobjs = [l for l in objs if DI[l][0]]
for l in crtobjs: INIT[l] = analyse(l) or set()
for l in objs:
    if DI[l][0] or l in R0 or True: pass
# data syms: defined external, not in code section -> use per-obj symtab (only for syms we need: touched ones)
need = set().union(*INIT.values()) if INIT else set()
for l in objs:
    if not (set(D[l]) & need): continue
    secs, syms, _ = objdefs.symtab(P[l])
    for s in syms:
        if s and s[2] == 2 and s[1] > 0 and s[0] in need and not secs[s[1] - 1][1] & CODE: DATA.add(s[0])
def verdict(l, kept):
    """kept: set of objs; -> (verdict, unique syms)"""
    ot = collections.Counter(); 
    for o in kept:
        if o != l and o in INIT:
            for s in INIT[o]: ot[s] += 1
    uniq = []
    for s in sorted(INIT[l]):
        if s not in DATA:
            if s not in ('_atexit', '__onexit'): uniq.append(s)  # call = possible registration side effect (playsolo80: ClassNameDescriptor)
            continue
        if ot[s]: continue
        if s in to or any(s in Uo[o] for o in kept if o != l): uniq.append(s)
    return ('UNSAFE' if uniq else 'SAFE'), uniq
def finish(allowed):
    """redundant rules (first-winner, no dropped winners, directives) on the allowed set; returns drop list."""
    red = list(allowed)
    cs = set(red); red = [l for l in red if all(first[s] not in cs or defc[s] == 1 for s in D[l])]
    cs = set(red); kept = set().union(*(DI[l][2] for l in objs if l not in cs))
    return [l for l in red if DI[l][2] <= kept]
# fixpoint: start with all R0 (CRT ones tentatively), demote UNSAFE CRT objs until stable
allowed = set(R0); V = {}
while True:
    red = finish(allowed); kept = set(objs) - set(red)
    bad = set()
    for l in red:
        if DI[l][0]:
            V[l] = verdict(l, kept)
            if V[l][0] == 'UNSAFE': bad.add(l)
    if not bad: break
    allowed -= bad
crtc = [l for l in R0 if DI[l][0]]
for l in crtc:
    if l not in V: V[l] = verdict(l, set(objs) - set(red) | {l})
out = (sys.argv[1] if len(sys.argv) > 1 else 'crtdrop1')
open(out + '-droplines.txt', 'w').write('\n'.join(red) + '\n')
with open('crt-init.tsv', 'w') as o:
    for l in crtc: o.write('%s\t%s\t%s\n' % (os.path.basename(P[l]), V[l][0], ' '.join(V[l][1])))
c = collections.Counter(V[l][0] for l in crtc)
print('CRT candidates', len(crtc), dict(c), 'drop', len(red), 'of', len(objs), '(crt dropped %d)' % sum(1 for l in red if DI[l][0]))
