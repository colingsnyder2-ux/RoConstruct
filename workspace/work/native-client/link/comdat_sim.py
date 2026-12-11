"""comdat_sim.py RSP [RSP2]: simulate link symbol resolution (objs in rsp order, then lib-member pull-in on demand,
first definer wins = COMDAT/FORCE:MULTIPLE selection). One rsp: prints unresolved + pulled-member count.
Two rsps (before after): prints NEW unresolved, members newly pulled, and symbols whose winner changed.
Models /alternatename. Ignores weak externals and /INCLUDE. Caches per-file defs/undefs by mtime."""
import os, sys, json, re, struct
import objdefs
H = os.path.dirname(os.path.abspath(__file__)); CP = os.path.join(H, '_comdatsim.cache.json')
cache = json.load(open(CP)) if os.path.exists(CP) else {}; dirty = [0]

def info(key, data):
    if key not in cache and data[:4] == b'\0\0\xff\xff' and data[4:6] == b'\0\0':  # short import member
        n = data[20:data.index(b'\0', 20)].decode('latin1'); code = (struct.unpack_from('<H', data, 18)[0] & 3) == 0
        cache[key] = [['__imp_' + n] + ([n] if code else []), []]; dirty[0] = 1
    if key not in cache:
        cache[key] = [objdefs.syms(data), objdefs.syms(data, True)]; dirty[0] = 1
    return cache[key]

def members(path):
    b = open(path, 'rb').read(); i = 8; out = []
    while i + 60 <= len(b):
        h = b[i:i + 60]; sz = int(h[48:58]); d = b[i + 60:i + 60 + sz]; i += 60 + sz + (sz & 1)
        if d[:2] == b'\x4c\x01' or d[:4] == b'\0\0\xff\xff':
            out.append((len(out), d))
    return out

def load(rsp):
    objs, libs, alt = [], [], {}
    for l in open(rsp, encoding='latin1'):
        p = l.strip().strip('"')
        m = re.match(r'/alternatename:(.+?)=(.+)$', p)
        if m: alt[m.group(1)] = m.group(2); continue
        if not os.path.exists(p): continue
        if p.lower().endswith('.obj'): objs.append(p)
        elif p.lower().endswith('.lib'): libs.append(p)
    return objs, libs, alt

def libinfo(p):
    k = '%s|%d' % (p, os.path.getmtime(p))
    if k + '|L' not in cache:
        ms = []
        for i, d in members(p):
            try: ms.append([i] + info('%s|%d|%d' % (p, os.path.getmtime(p), i), d))
            except Exception: pass
        cache[k + '|L'] = ms; dirty[0] = 1
    return cache[k + '|L']

def sim(rsp):
    # 12-10: pull lib members one undefined symbol at a time, in the order the symbols become
    # undefined (obj order, then member order) - the n43 drop showed sorted() order picks a
    # different member than link.exe does.
    objs, libs, alt = load(rsp); win = {}; order = []; seen = set(); pulled = []
    def enq(und):
        for s in und:
            if s not in seen: seen.add(s); order.append(s)
    def add(tag, defs, und):
        for s in defs: win.setdefault(s, tag)
        enq(und)
    for p in objs:
        d, u = info('%s|%d' % (p, os.path.getmtime(p)), p); add(os.path.basename(p).lower(), d, u)
    L = [(os.path.basename(p).lower(), libinfo(p)) for p in libs]
    idx = []; MDS = []
    for n, ms in L:
        m = {}
        for i, d, u in ms:
            for s in d: m.setdefault(s, i)
        idx.append(m); MDS.append({i: (d, u) for i, d, u in ms})
    done = set(); qi = 0
    while qi < len(order):
        s = order[qi]; qi += 1
        if s in win: continue
        look = [s] + ([alt[s]] if s in alt else [])
        for (n, ms), m, md in zip(L, idx, MDS):
            got = False
            for t in look:
                i = m.get(t)
                if i is None or (n, i) in done: continue
                done.add((n, i)); d, u = md[i]; add('%s#%d' % (n, i), d, u); pulled.append((n, i)); got = True
                break
            if got: break
    for a, t in alt.items():
        if a in order and a not in win and t in win: win[a] = win[t]
    return win, {s for s in order if s not in win}, set(pulled)

if __name__ == '__main__':
    A = sim(sys.argv[1])
    if len(sys.argv) < 3: print('unresolved', len(A[1]), 'pulled', len(A[2]), 'symbols', len(A[0]))
    else:
        B = sim(sys.argv[2])
        print('NEW unresolved:', sorted(B[1] - A[1])[:20]); print('fixed:', len(A[1] - B[1]))
        print('newly pulled members:', sorted(B[2] - A[2])[:20], 'no longer pulled:', len(A[2] - B[2]))
        ch = [(s, A[0][s], B[0][s]) for s in A[0] if s in B[0] and A[0][s] != B[0][s]]
        print('winner changed:', len(ch))
        for c in ch[:40]: print('  ', *c)
    if dirty[0]: json.dump(cache, open(CP, 'w'))
