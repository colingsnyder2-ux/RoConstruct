"""fold.py: evidence-ranked merges of small layout units into the file that owns their class, proved by a compile + byte compare
(seconds per pair) before the srcgate gate.
  fold.py plan OUT.json              list (from, home, evidence) for every unit
  fold.py try  PLAN.json OUT_DIR     compile each merge, keep the ones whose functions are byte-identical; writes OUT_DIR/ops.json for
                                     layout_auto.py ("fold" ops) and OUT_DIR/fail.json with the reason for every rejected pair
Evidence for a home, best first: the 2007 PDB module that holds the same Class::method; the PDB module that holds most of the class;
the layout file named after the class; the layout file that defines most of the class."""
import collections, hashlib, inspect, json, os, re, struct, sys, threading, time
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[2]
L = ROOT / 'rebuild/2008-06/layout'; LK = ROOT / 'work/native-client/link'; SG = ROOT / 'out/one-build/srcgate'
OBJ = SG / 'compile-layout/obj'; EV = 'rebuild/2008-06/layout/'
on = lambda rel: re.sub(r'[^\w.]', '_', rel) + '.obj'
PDBMODS = ROOT / 'work/native-client/layout/pdb2007-modules.json'

NAMESPACES = {'RBX', 'RBX::Network', 'RBX::Reflection', 'RBX::ViewNew', 'RBX::Render', 'RBX::HUMAN', 'RBX::Soundscape', 'G3D', 'Ogre', 'std', 'boost'}


class Coff:
    def __init__(s, path):
        b = s.b = Path(path).read_bytes()
        nsec, _, symptr, nsyms = struct.unpack_from('<HIII', b, 2); st = symptr + 18 * nsyms
        s.syms, s.secs = {}, []
        for i in range(nsec):
            o = 20 + 40 * i
            rsz, rptr, relp = struct.unpack_from('<III', b, o + 16); nrel, = struct.unpack_from('<H', b, o + 32); ch, = struct.unpack_from('<I', b, o + 36)
            s.secs.append([b[o:o + 8].rstrip(b'\0').decode(), rsz, rptr, relp, nrel, ch, 0])
        i = 0
        while i < nsyms:
            o = symptr + 18 * i; v, sec, ty, sc, aux = struct.unpack_from('<IhHBB', b, o + 8)
            if b[o:o + 4] == b'\0\0\0\0':
                n, = struct.unpack_from('<I', b, o + 4); nm = b[st + n:b.index(b'\0', st + n)]
            else:
                nm = b[o:o + 8].rstrip(b'\0')
            nm = nm.decode('latin-1')
            s.syms[i] = (nm, v, sec, sc)
            if sc == 3 and aux and v == 0 and sec > 0 and nm.startswith('.'):
                s.secs[sec - 1][6] = b[o + 18 + 14]
            i += 1 + aux
        s.defs = {}      # external name -> (section index, value)
        for nm, v, sec, sc in s.syms.values():
            if sc == 2 and sec > 0:
                s.defs[nm] = (sec - 1, v)
        s.bysec = collections.defaultdict(list)
        for nm, (sec, v) in s.defs.items():
            s.bysec[sec].append((v, nm))

    @staticmethod
    def norm(n):
        n = re.sub(r'\?A0x[0-9a-f]{8}', '?A0x', n)
        return re.sub(r'(?<=[$_])(\$?[A-Z]{1,3})\d+$', r'\1#', re.sub(r'^(\$[A-Za-z]+)\d+', r'\1#', n))

    def rel(s, k):
        out = []
        _, _, _, relp, nrel, _, _ = s.secs[k]
        for r in range(nrel):
            va, si, ty = struct.unpack_from('<IIH', s.b, relp + 10 * r); out.append((va, si, ty))
        return out

    def sechash(s, k, depth=3):
        m = s.__dict__.setdefault('_h', {})
        if (k, depth) not in m: m[k, depth] = s._sechash(k, depth)
        return m[k, depth]

    def _sechash(s, k, depth):
        """content of a section with its relocations; local targets are compared by content, not by generated name."""
        nm, rsz, rptr, _, _, ch, _ = s.secs[k]
        d = bytearray(s.b[rptr:rptr + rsz]) if rptr else bytearray(); h = hashlib.sha1(('%s %d' % (nm, rsz)).encode()); t = []
        for va, si, ty in s.rel(k):
            n, v, sec, sc = s.syms[si]
            if sc == 2 or sec <= 0:
                t.append((va, ty, s.norm(n)))
            else:
                add = struct.unpack_from('<i', d, va)[0] if va + 4 <= len(d) else 0
                sn = s.secs[sec - 1]
                if sec - 1 == k:
                    t.append((va, ty, 'self', v + add))
                elif depth and sn[5] & 0x1000:
                    t.append((va, ty, 'comdat', s.sechash(sec - 1, depth - 1), v + add))
                else:      # a file-local datum: its place in the section depends on what else is in the file
                    off = v + add; raw = bytes(s.b[sn[2] + off:sn[2] + off + 8]) if sn[2] and 0 <= off < sn[1] else b''
                    t.append((va, ty, 'local', sn[0], hashlib.sha1(raw).hexdigest()[:6] if sn[0] == '.rdata' else ''))
                if va + 4 <= len(d):
                    d[va:va + 4] = b'\0\0\0\0'
        h.update(bytes(d)); h.update(repr(t).encode())
        return h.hexdigest()

    def funcs(s):
        """external name -> (content hash, comdat selection) for code and data the unit defines"""
        out = {}
        for n, (k, v) in s.defs.items():
            if s.secs[k][5] & 0x1000 or s.secs[k][5] & 0x20: out[n] = (s.sechash(k), s.secs[k][6], s.secs[k][0])
            else: out[n] = ('data', 0, s.secs[k][0])      # file-level variable: its section also holds the file's other variables
        return out

    def strong(s):
        return [n for n, (k, v) in s.defs.items() if s.secs[k][0].startswith('.text') and s.secs[k][6] in (0, 1)]


def simple(n):
    """?m@C@NS@@... -> NS::C::m (no templates)"""
    if '?$' in n.split('@@')[0]:
        return None
    m = re.match(r'\?\?([01_][A-Z]?)([\w@]+?)@@', n)
    if m and m[1] in ('0', '1'):
        p = m[2].split('@')[::-1]
        return '::'.join(p + [('~' if m[1] == '1' else '') + p[-1]])
    m = re.match(r'\?(\w+)@([\w@]+?)@@', n)
    return '::'.join(m[2].split('@')[::-1] + [m[1]]) if m else None


def units():
    rj = json.loads((SG / 'compile-layout/report.json').read_text())['files']
    return {k: v for k, v in rj.items() if k.startswith('client/') and v.get('ok') and (L / k).exists()}


def plan(out):
    us = units(); info = {}
    for u in us:
        c = Coff(OBJ / on(u)); info[u] = [simple(x) or x for x in c.strong()]
    mods = json.loads(PDBMODS.read_text()); byproc, bycls = collections.defaultdict(set), collections.defaultdict(collections.Counter)
    for obj, lib, procs in mods:
        b = Path(obj.replace('\\', '/')).stem
        for p in procs:
            if '<' in p or '::' not in p: continue
            byproc[p].add(b); bycls[p.rsplit('::', 1)[0]][b] += 1
    known = {Path(o.replace('\\', '/')).stem.casefold() for o, _, _ in mods}
    known |= {Path(str(x).replace('\\', '/')).stem.casefold() for x in json.loads((HERE / 'pdb2007-sources.json').read_text())}
    files = collections.defaultdict(list)
    for u in us: files[Path(u).stem.casefold()].append(u)
    owner = collections.defaultdict(collections.Counter)
    for u, fs in info.items():
        for f in fs:
            if '::' in f and not f.startswith('?'): owner[f.rsplit('::', 1)[0]][u] += 1

    def near(stem, u):
        c = files.get(stem.casefold(), [])
        return sorted(c, key=lambda x: (Path(x).parent != Path(u).parent, len(os.path.commonprefix([x, u])) * -1))[:1]
    rows = []
    for u, fs in sorted(info.items()):
        named = [f for f in fs if '::' in f and not f.startswith('?')]
        if not named: continue
        cls = collections.Counter(f.rsplit('::', 1)[0] for f in named); top, n = cls.most_common(1)[0]
        if n * 2 < len(named): continue
        cand = []; ns = top in NAMESPACES; stem = top.rsplit('::', 1)[-1]
        if ns and len(named) < len(fs): continue
        pm = collections.Counter(m for f in named for m in byproc.get(f, ()) if len(byproc[f]) == 1)
        if pm:                        # an inline method is emitted in whatever module used it: trust the module only if it is a main one for the
            mod = pm.most_common(1)[0][0]      # class, or no layout file is named after the class
            c = bycls.get(top) or {}
            if ns or c.get(mod, 0) * 2 >= max(c.values(), default=0) and (mod.casefold() == stem.casefold() or stem.casefold() not in known):
                cand += [(x, 'pdb-method') for x in near(mod, u)]
        if ns: pass
        elif bycls.get(top) and stem.casefold() not in known: cand += [(x, 'pdb-class') for x in near(bycls[top].most_common(1)[0][0], u)]
        if not ns: cand += [(x, 'class-name') for x in near(top.rsplit('::', 1)[-1], u)]
        big = owner[top].most_common(1)[0]
        if not ns and big[1] > owner[top][u]: cand.append((big[0], 'class-owner'))
        seen = []; here = Path(u).parent
        for h, why in cand:
            if not why.startswith('pdb') and Path(h).parent != here and h != u: continue
            if h == u: seen = []; break          # this unit is the home
            if h not in [s[0] for s in seen]: seen.append((h, why))
        if seen: rows.append({'from': u, 'class': top, 'n': len(named), 'homes': seen[:3]})
    Path(out).write_text(json.dumps(rows, indent=1))
    print(len(us), 'units', len(rows), 'candidates', collections.Counter(r['homes'][0][1] for r in rows))


# ---------------------------------------------------------------- merge text
def blocks(ls):
    """top-level (brace depth relative) declarations in a list of lines: [(start, end, normalised text)]"""
    out, i, n = [], 0, len(ls)
    while i < n:
        s = ls[i]
        if re.match(r'\s*(typedef|struct|class|enum|union|inline|static|extern|template|using|const)\b', s) and not re.match(r'\s*extern\s+"C"\s*\{?\s*$', s):
            d = 0; j = i; seen = False
            while j < n:
                t = re.sub(r'//.*', '', ls[j]); t = re.sub(r'"(\\.|[^"\\])*"', '""', t)
                d += t.count('{') - t.count('}') + t.count('(') - t.count(')'); seen = seen or '{' in t
                if d <= 0 and (t.rstrip().endswith(';') or (seen and t.rstrip().endswith('}'))): break
                j += 1
            if j < n:
                out.append((i, j, re.sub(r'\s+', ' ', ' '.join(re.sub(r'//.*', '', x) for x in ls[i:j + 1])).strip())); i = j + 1; continue
        i += 1
    return out


INC = re.compile(r'\s*#\s*include\b')
key = lambda l: re.sub(r'\s+', '', l.split('//')[0]).casefold()


def merge_text(ti, fi, order=0, skip=()):
    """INTO + FROM: union of includes, FROM's declarations that INTO already has verbatim are dropped, FROM's banner is dropped."""
    crlf = '\r\n' in ti; tl = ti.replace('\r\n', '\n').split('\n'); fl = fi.replace('\r\n', '\n').split('\n')
    tinc = [i for i, l in enumerate(tl) if INC.match(l)]; finc = [i for i, l in enumerate(fl) if INC.match(l)]
    have = {key(tl[i]) for i in tinc}; new = []
    for i in finc:
        if key(fl[i]) not in have and key(fl[i]) not in skip: have.add(key(fl[i])); new.append(fl[i].rstrip())
    k = 0                                           # banner = leading comment block that names the file or project
    while k < len(fl) and (fl[k].startswith('//') or not fl[k].strip()): k += 1
    head = [l for l in fl[:k] if False]
    guard, body = [], []
    for i, l in enumerate(fl[k:], k):
        if i in finc: continue
        body.append(l)
    seen = {b[2] for b in blocks(tl)}; drop = set()
    for a, z, t in blocks(body):
        if t in seen and len(t) > 12: drop.update(range(a, z + 1))
    body = [l for i, l in enumerate(body) if i not in drop]
    at = (tinc[-1] + 1 if tinc else next((i for i, l in enumerate(tl) if not l.startswith('//') and l.strip()), 0))
    if order == 1 and tinc: at = tinc[0]
    tl[at:at] = new
    if order == 2: # FROM's code ahead of INTO's
        z = max([i for i, l in enumerate(tl) if INC.match(l)] or [0]) + 1
        out = tl[:z] + [''] + body + [''] + tl[z:]
    else:
        out = tl + [''] + body
    t = re.sub(r'\n{3,}', '\n\n', '\n'.join(out)).rstrip('\n') + '\n'
    t = re.sub(r'(?m)^(namespace \w+)\s*\n?\s*\{\s*\n\s*\}\s*\n', '', t)
    return t.replace('\n', '\r\n') if crlf else t


REDEF = {'C2011', 'C2084', 'C2371', 'C2374', 'C2086', 'C2953', 'C2995', 'C2370', 'C2766', 'C2572', 'C2370', 'C2373', 'C2004'}


def enclosing(ls, i):
    """declaration (start, end) around line i: back to the previous finished declaration, forward to its balanced end"""
    code = lambda l: re.sub(r'"(\\.|[^"\\])*"', '""', re.sub(r'//.*', '', l)).rstrip()
    a = i
    while a > 0 and code(ls[a - 1]).strip() and not re.search(r'[;{}]$', code(ls[a - 1])) and not code(ls[a - 1]).lstrip().startswith('#'): a -= 1
    d, z, seen = 0, a, False
    while z < len(ls):
        c = code(ls[z]); d += c.count('{') - c.count('}'); seen = seen or '{' in c
        if d < 0: return None
        if z >= i and d == 0 and (c.endswith(';') or (seen and c.endswith('}'))): return a, z
        z += 1
    return None


_HC = {}


def declares(inc, cls, depth=4):
    """does header INC (or a project header it includes) define class CLS?"""
    k = (inc.casefold(), cls)
    if k in _HC: return _HC[k]
    _HC[k] = False
    for d in ('rebuild/2008-06/native-headers', 'rebuild/2008-06/layout/client/app/include', 'rebuild/2008-06/layout/client'):
        p = ROOT / d / inc
        if p.exists():
            t = p.read_text(encoding='latin-1')
            _HC[k] = bool(re.search(r'\b(?:class|struct)\s+%s\b[^;{()]*\{' % re.escape(cls), t)) or \
                (depth > 0 and any(declares(i, cls, depth - 1) for i in re.findall(r'#\s*include\s+"([^"]+)"', t)))
            break
    return _HC[k]


def prefer_from(C, home, ti, fi, fl):
    """the two files declare a class in different headers and FROM's is the fuller one: drop INTO's header for it"""
    nl = ti.replace('\r\n', '\n').split('\n'); inc = lambda l: re.sub(r'.*[<"]([^>"]+)[>"].*', r'\1', l)
    mine = [inc(l) for l in fi.replace('\r\n', '\n').split('\n') if INC.match(l)]; err = ''
    for _ in range(6):
        nt = merge_text('\n'.join(nl), fi, 1); m, err = C(home, nt, fl)
        if m is not None: return (nt.replace('\n', '\r\n') if '\r\n' in ti else nt), m, ''
        cls = [x.split('::')[-1] for x in re.findall(r"error C2011: '([\w:]+)'", err)] + [x.split('::')[-1] for x in re.findall(r"error C2039: '[^']+' : is not a member of '([\w:]+)'", err)]
        hit = [i for i, l in enumerate(nl) if INC.match(l) and '"' in l and inc(l) not in mine and any(declares(inc(l), c) for c in cls)]
        if not hit: return None, None, err
        nl = [l for i, l in enumerate(nl) if i not in hit]
    return None, None, err


def repair(C, home, ti, fi, fl, order, tries=14):
    """compile; while the only problem is something declared twice, drop FROM's copy (an include or a declaration) and retry.
    The byte compare afterwards is what makes this safe."""
    skip, err = set(), ''; body_drop = set(); f = fi.replace('\r\n', '\n').split('\n')
    incl = {key(l): re.sub(r'.*[<"]([^>"]+)[>"].*', r'\1', l).replace('\\', '/').casefold() for l in f if INC.match(l)}
    for _ in range(tries):
        nt = merge_text(ti, '\n'.join(l for i, l in enumerate(f) if i not in body_drop), order, skip)
        m, err = C(home, nt, fl)
        if m is not None: return nt, m, ''
        done = False; nl = nt.replace('\r\n', '\n').split('\n')
        for x in err.splitlines():
            g = re.match(r'\s*(.*?)\((\d+)\) : (?:fatal )?error (C\d+)', x)
            if not g or g[3] not in REDEF: continue
            fn = g[1].replace('\\', '/').casefold()
            if 'absorb_' in fn:
                r = enclosing(nl, min(int(g[2]), len(nl)) - 1)
                if not r: continue
                t = [l.strip() for l in nl[r[0]:r[1] + 1]]; n = len(t); live = [i for i in range(len(f)) if i not in body_drop]
                hit = next((live[k:k + n] for k in range(len(live) - n + 1) if [f[i].strip() for i in live[k:k + n]] == t), None)
                if hit: body_drop.update(hit); done = True; break
            h = [k for k, v in incl.items() if k not in skip and (fn.endswith('/' + v))]
            if h: skip.update(h); done = True; break
        if not done:
            q = [k for k in incl if '"' in k and k not in skip]    # a nested header clashes: go without FROM's own project headers
            if any(c in err for c in REDEF) and q: skip.update(q); continue
            return None, None, err
    return None, None, err


# ---------------------------------------------------------------- compile
class Compiler:
    def __init__(s):
        sys.path[:0] = [str(HERE), str(LK), str(ROOT / 'rebuild/2008-06/tests')]
        import compile_layout as cl, native_check_runner as runner
        s.cl, s.runner = cl, runner; cl.OUT = ROOT / 'out/one-build/fold'; (cl.OUT / 'obj').mkdir(parents=True, exist_ok=True)
        cl._MEMO_FILE = cl.OUT / 'stat-memo.json'; cl.STAGE = SG / 'layout-stage/overlay'; assert cl.STAGE.exists()
        cl.OUT.joinpath('pch').mkdir(exist_ok=True)
        cl.RBXGS_LAST = True; s.want = set((LK / 'srcgate-pch.txt').read_text().split())
        s.tls = threading.local(); ep = cl.ensure_pch
        cl.ensure_pch = lambda *a: ep(*a) if getattr(s.tls, 'on', False) else None
        s.tc = runner.selected_toolchain({}); s.ev = json.loads((L / 'evidence.json').read_text(encoding='utf-8')); s.n = 0; s.lock = threading.Lock()

    def flags(s, rel):
        return ((s.ev.get(EV + rel) or {}).get('build') or {}).get('flags') or s.cl.DEFAULT

    def __call__(s, rel, text, flags):
        with s.lock: s.n += 1; n = s.n
        p = (L / rel).parent / ('ABSORB_%d_%d_%s' % (os.getpid(), n, Path(rel).name)); s.tls.on = Path(rel).name in s.want
        p.write_bytes(text.encode('latin-1'))
        try:
            r = s.cl.compile_one(s.runner, s.tc, p, flags + ' /D__LAYOUT_OVERLAY__', s.cl.OUT / 'obj', {})
            if not r['ok']: return None, r.get('log') or r.get('error') or '?'
            c = Coff(r['object']); os.unlink(r['object']); return c, ''
        finally:
            p.unlink()


def incs(f): return [x for x in f.split() if x.startswith('/I')]


def flagsets(fi, ff):
    if set(fi.split()) == set(ff.split()): return [fi]
    core = [x for x in fi.split() if not x.startswith('/I')]
    a, b = incs(fi), incs(ff); u1 = ' '.join(core + a + [x for x in b if x not in a]); u2 = ' '.join(core + b + [x for x in a if x not in b])
    return list(dict.fromkeys([fi, u1, u2, ff]))


WEAK = None
FC = ROOT / 'out/one-build/fold/funcs'


def ofuncs(rel):
    """functions of a unit's current object: (funcs, weak names), cached on disk by the object's mtime and size"""
    import pickle
    o = OBJ / on(rel); st = o.stat(); f = FC / (o.name + '.pkl'); tag = (st.st_mtime_ns, st.st_size, 4)
    try:
        t, v = pickle.loads(f.read_bytes())
        if t == tag: return v
    except Exception: pass
    c = Coff(o); v = (c.funcs(), {Coff.norm(x) for x, (k, _) in c.defs.items() if c.secs[k][6] > 1})
    FC.mkdir(parents=True, exist_ok=True); t = f.with_suffix('.%d' % os.getpid()); t.write_bytes(pickle.dumps((tag, v))); os.replace(t, f)
    return v


def weak_elsewhere(n, parts):
    """a COMDAT the compiler no longer emits here is fine when another unit still provides it, or when it is an unreferenced constant"""
    global WEAK
    if re.search(r'@@2[HI_][BNI]|^__real@', n): return True
    if WEAK is None:
        WEAK = collections.Counter()
        for u in units(): WEAK.update(ofuncs(u)[1])
    return WEAK[n] > sum(any(Coff.norm(x) == n for x in p) for p in parts)


def differs(m, parts):
    """names whose definition in the merged object is not one of the originals' definitions"""
    got = m.funcs(); bad = []
    want = collections.defaultdict(set)
    for p in parts:
        for n, (h, sel, sec) in p.items(): want[Coff.norm(n)].add(h)
    g = {Coff.norm(n): v[0] for n, v in got.items()}
    for n, hs in want.items():
        if n not in g and all(v[1] > 1 for p in parts for x, v in p.items() if Coff.norm(x) == n) and weak_elsewhere(n, parts): continue
        if g.get(n) not in hs: bad.append(n)
    return bad, [n for n in g if n not in want]


REJ = ROOT / 'out/one-build/fold/rejects.json'      # (home text, FROM text, tool revision) -> reason: a pair that failed is not compiled again
REV = '3'


def pair_key(home, text, ft): return hashlib.sha1('\0'.join((REV, home, text, ft)).encode('latin-1')).hexdigest()


_C = None


def work(it):
    """one home, in its own process: fold its candidates one after another"""
    global _C
    _C = C = _C or Compiler(); home, fr, outd = it; outd = Path(outd); text = (L / home).read_bytes().decode('latin-1'); flags = C.flags(home); parts = [ofuncs(home)[0]]; ok, fails, newrej = [], {}, {}
    rej = json.loads(REJ.read_text()) if REJ.exists() else {}
    for f, why in sorted(fr, key=lambda x: (L / x[0]).stat().st_size):
        ft = (L / f).read_bytes().decode('latin-1'); fp = ofuncs(f)[0]; best = None; note = ''; pk = pair_key(home, text, ft)
        if pk in rej: fails[f] = [home, why, rej[pk]]; continue
        for fl in flagsets(flags, C.flags(f)):
            for order in (0, 1, 2, 3):
                nt, m, err = repair(C, home, text, ft, fl, order) if order < 3 else prefer_from(C, home, text, ft, fl)
                if m is None:
                    note = note or 'compile: ' + ' / '.join(x.split('error ')[-1][:140] for x in err.splitlines()[:3]); continue
                bad, extra = differs(m, parts + [fp])
                if not bad: best = (nt, fl); break
                note = 'bytes: %d %s' % (len(bad), bad[:2])
                if len(bad) > 12: break      # layouts or flags disagree: another include order will not repair that
            if best: break
        if best: text, flags = best; parts.append(fp); ok.append((f, why))
        else: fails[f] = [home, why, note]; newrej[pk] = note
    op = None
    if ok:
        tf = outd / 'text' / on(home).replace('.obj', ''); tf.write_bytes(text.encode('latin-1'))
        op = {'op': 'fold', 'into': home, 'from': [f for f, _ in ok], 'why': dict(ok), 'text': str(tf), 'flags': flags}
    return op, fails, newrej


def try_all(planf, outd):
    from concurrent.futures import ProcessPoolExecutor, as_completed
    rows = json.loads(Path(planf).read_text()); outd = Path(outd); (outd / 'text').mkdir(parents=True, exist_ok=True); t0 = time.time()
    taken = {r['from'] for r in rows}; groups = collections.defaultdict(list)
    for r in rows:
        h = next((x for x in r['homes'] if x[0] not in taken), None)
        if h: groups[h[0]].append((r['from'], h[1]))
    rej = json.loads(REJ.read_text()) if REJ.exists() else {}; ops, fails = [], {}
    with ProcessPoolExecutor(int(os.environ.get('FOLD_WORKERS', '18'))) as ex:
        list(ex.map(ofuncs, list(units()), chunksize=40)); print('objects read %ds' % (time.time() - t0), flush=True)
        for r in as_completed([ex.submit(work, (h, fr, str(outd))) for h, fr in sorted(groups.items(), key=lambda g: -len(g[1]))]):
            op, fa, nr = r.result(); fails.update(fa); rej.update(nr)
            if op: ops.append(op)
            (outd / 'ops.json').write_text(json.dumps(ops, indent=1)); (outd / 'fail.json').write_text(json.dumps(fails, indent=1))
    REJ.write_text(json.dumps(rej))
    print('FOLD done: %d homes, %d files merged, %d rejected, %ds' % (len(ops), sum(len(o['from']) for o in ops), len(fails), time.time() - t0))


if sys.platform == 'win32' and __name__ == '__main__':      # idle priority (children inherit it): a gate's timed game launch must not starve
    import ctypes; ctypes.windll.kernel32.SetPriorityClass(ctypes.c_void_p(-1), 0x40)

if __name__ == '__main__':
    {'plan': lambda: plan(sys.argv[2]), 'try': lambda: try_all(sys.argv[2], sys.argv[3])}[sys.argv[1]]()
