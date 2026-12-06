"""libwin_triage.py [LOG]: LNK4006 pairs (recipe-lib member loses to loose obj) -> libwin1-droplines.txt + reasons table."""
import os, re, sys, json, struct, collections, objdefs
R = os.path.abspath('../../..'); LIBS = os.path.join(R, 'out/one-build/libs')
LOG = sys.argv[1] if len(sys.argv) > 1 else os.path.join(R, 'out/one-build/link/playsolo76.link.log')
TMP = os.path.join(os.environ.get('TEMP', '.'), '_libwin'); os.makedirs(TMP, exist_ok=True)
def members(lib):  # name -> [bytes]
    b = open(lib, 'rb').read(); i = 8; ln = b''; out = collections.defaultdict(list)
    while i + 60 <= len(b):
        h = b[i:i+60]; n = h[:16].decode('latin1').strip(); sz = int(h[48:58]); d = b[i+60:i+60+sz]; i += 60 + sz + (sz & 1)
        if n == '//': ln = d; continue
        if n in ('/', '/') and not d[:2] in (b'\x4c\x01', b'\x64\x86'): 
            if n == '/': continue
        if n.startswith('/') and n[1:].isdigit():
            k = int(n[1:]); e = min(x for x in (ln.find(bytes(1), k), ln.find(bytes([10]), k), len(ln)) if x >= 0); n = ln[k:e].decode('latin1').rstrip('/')
        else: n = n.rstrip('/')
        n = re.split(r'[\\/]', n)[-1]
        if d[:4] ==b'\0\0\xff\xff' or d[:2] in (b'\x4c\x01',): out[n].append(d)
    return out
pat = re.compile(r'^(\S+?)\((.+?)\) : warning LNK4006: .* already defined in (.+?); second definition ignored')
pairs = collections.OrderedDict()
for l in open(LOG, errors='replace'):
    m = pat.match(l)
    if m and m.group(1).endswith('.lib') and os.path.exists(os.path.join(LIBS, m.group(1))) and '(' not in m.group(3):
        pairs.setdefault((m.group(1), m.group(2), m.group(3)), 0); pairs[(m.group(1), m.group(2), m.group(3))] += 1
rsp = [l.rstrip('\n') for l in open('canonical.rsp')]
objs = [l for l in rsp if l.strip().strip('"').lower().endswith('.obj') and os.path.exists(l.strip().strip('"'))]
byb = collections.defaultdict(list)
for l in objs: byb[os.path.basename(l.strip().strip('"')).lower()].append(l)
pos = {l: i for i, l in enumerate(objs)}
D = {l: set(objdefs.syms(l.strip().strip('"'))) for l in objs}
DI = {}
def dirs(p):
    crt, ds = False, set()
    for n, raw in objdefs.sections(p):
        if n.startswith(('.CRT$', '.tls')): crt = True
        if n == '.drectve': ds |= {t.decode('latin1') for t in re.findall(rb'/[A-Za-z]+(?::"[^"]*"|:\S+)?', raw)}
    return crt, ds
for l in objs: DI[l] = dirs(l.strip().strip('"'))
cache = {}
def msyms(lib, mem):
    if (lib, mem) not in cache:
        if lib not in cache: cache[lib] = members(os.path.join(LIBS, lib))
        ds = cache[lib].get(mem); 
        if not ds: cache[(lib, mem)] = None
        else:
            p = os.path.join(TMP, 'm.obj'); open(p, 'wb').write(ds[0]); cache[(lib, mem)] = set(objdefs.syms(p))
    return cache[(lib, mem)]
cand = {}; rows = []
for (lib, mem, win), n in pairs.items():
    ls = byb.get(win.lower())
    if not ls: rows.append((lib, mem, win, n, 'winner not in rsp')); continue
    if len(ls) > 1: rows.append((lib, mem, win, n, 'ambiguous basename')); continue
    l = ls[0]; ms = msyms(lib, mem)
    if ms is None: rows.append((lib, mem, win, n, 'member not found')); continue
    if DI[l][0]: rows.append((lib, mem, win, n, 'CRT/tls section')); continue
    cand.setdefault(l, []).append((lib, mem, n, ms))
first = {}
for l in objs:
    for s in D[l]: first.setdefault(s, l)
ok = {}
for l, lst in cand.items():
    allm = set().union(*(c[3] for c in lst)); bad = [s for s in D[l] if s not in allm and not (first[s] != l and pos[first[s]] < pos[l])]
    if bad: rows.append((lst[0][0], lst[0][1], os.path.basename(l), lst[0][2], 'unprovided syms %d e.g. %s' % (len(bad), bad[0][:60]))); continue
    ok[l] = lst
for _ in range(5):  # earlier definers must not be dropped themselves
    cs = set(ok); 
    for l in list(ok):
        allm = set().union(*(c[3] for c in ok[l]))
        if any(s not in allm and first[s] in cs for s in D[l]): rows.append((ok[l][0][0], ok[l][0][1], os.path.basename(l), 0, 'earlier definer also dropped')); del ok[l]
cs = set(ok); kept = set().union(*(DI[l][1] for l in objs if l not in cs))
for l in list(ok):
    if not DI[l][1] <= kept: rows.append((ok[l][0][0], ok[l][0][1], os.path.basename(l), 0, 'directive lost: %s' % sorted(DI[l][1] - kept)[:2])); del ok[l]
open('libwin1-droplines.txt', 'w').write('\n'.join(ok) + ('\n' if ok else ''))
print(len(pairs), 'pairs;', len(ok), 'droppable ->libwin1-droplines.txt')
for r in rows: print('%s(%s) <= %s x%s: %s' % r)
for l in ok: print('DROP', os.path.basename(l.strip().strip('"')), '<=', [(c[0], c[1]) for c in ok[l]])
