"""fold.py: evidence-ranked merges of small layout units into the file that owns their class, proved by a compile + byte compare
(seconds per pair) before the srcgate gate.
  fold.py plan OUT.json              list (from, home, evidence) for every unit
  fold.py try  PLAN.json OUT_DIR     compile each merge, keep the ones whose functions are byte-identical; writes OUT_DIR/ops.json for
                                     layout_auto.py ("fold" ops) and OUT_DIR/fail.json with the reason for every rejected pair
Evidence for a home, best first: the 2007 PDB module that holds the same Class::method; the PDB module that holds most of the class;
the layout file named after the class; the layout file that defines most of the class."""
import shutil, collections, hashlib, inspect, json, os, re, struct, sys, threading, time
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[2]
L = ROOT / 'rebuild/2008-06/layout'; LK = ROOT / 'work/native-client/link'; SG = ROOT / 'out/one-build/srcgate'
OBJ = SG / 'compile-layout/obj'; EV = 'rebuild/2008-06/layout/'
on = lambda rel: re.sub(r'[^\w.]', '_', rel) + '.obj'
PDBMODS = ROOT / 'work/native-client/layout/pdb2007-modules.json'

GENERIC = {'Instance', 'Name', 'Vector3', 'CoordinateFrame', 'BrickColor', 'Color3', 'Reflection', 'DescribedBase', 'PropertyDescriptor', 'Creatable', 'FactoryProduct', 'ServiceProvider', 'EnumDesc', 'Primitive'}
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

    def sechash(s, k, depth=3, at=None):
        m = s.__dict__.setdefault('_h', {})
        if (k, depth, at) not in m: m[k, depth, at] = s._sechash(k, depth, at)
        return m[k, depth, at]

    def slice(s, k, v):
        """(start, end) of the function at offset v in a section that holds the whole file's code (no /Gy)"""
        ends = [w for n, w, sec, sc in s.syms.values() if sec == k + 1 and sc in (2, 3) and w > v and n[0] not in '$.']
        e = min(ends, default=s.secs[k][1]); p = s.secs[k][2]
        while e > v + 1 and s.b[p + e - 1] == 0xCC: e -= 1
        return v, e

    def _sechash(s, k, depth, at=None):
        """content of a section with its relocations; local targets are compared by content, not by generated name.
        at: only the function at that offset."""
        nm, rsz, rptr, _, _, ch, _ = s.secs[k]; lo, hi = (0, rsz) if at is None else s.slice(k, at); rptr = rptr and rptr + lo; rsz = hi - lo
        d = bytearray(s.b[rptr:rptr + rsz]) if rptr else bytearray(); h = hashlib.sha1(('%s %d' % (nm, rsz)).encode()); t = []
        for va, si, ty in s.rel(k):
            if not lo <= va < hi: continue
            va -= lo; n, v, sec, sc = s.syms[si]
            if sc == 2 or sec <= 0:
                t.append((va, ty, s.norm(n)))
            else:
                add = struct.unpack_from('<i', d, va)[0] if va + 4 <= len(d) else 0
                sn = s.secs[sec - 1]
                if sec - 1 == k:
                    t.append((va, ty, 'self', v + add - lo) if lo <= v + add < hi or at is None else (va, ty, 'static', s.norm(n)))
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
            if s.secs[k][5] & 0x20 and not s.secs[k][5] & 0x1000: out[n] = (s.sechash(k, 3, v), s.secs[k][6], s.secs[k][0])
            elif s.secs[k][5] & 0x1000 or s.secs[k][5] & 0x20: out[n] = (s.sechash(k), s.secs[k][6], s.secs[k][0])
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


def undname(n, _c={}):
    """Namespace::Class<Args>::function, as the PDB spells it"""
    if n not in _c:
        import ctypes
        b = ctypes.create_string_buffer(4096); d = ctypes.WinDLL('dbghelp'); k = d.UnDecorateSymbolName(n.encode('latin-1'), b, 4096, 0x1000 | 0x8000)
        _c[n] = b.value.decode('latin-1') if k else n
    return _c[n]


def spell(n): return re.sub(r'\s+', '', re.sub(r'\b(class|struct|enum|union) ', '', n))


def units():
    rj = json.loads((SG / 'compile-layout/report.json').read_text())['files']
    return {k: v for k, v in rj.items() if k.startswith('client/') and v.get('ok') and (L / k).exists()}


def plan(out):
    us = units(); info, inst, smem = {}, {}, {}
    for u in us:
        c = Coff(OBJ / on(u)); info[u] = [simple(x) or x for x in c.strong()]
        stat = [x for x, (k, v) in c.defs.items() if re.match(r'\?\w+@[\w@]+?@@[012]', x) and c.secs[k][6] <= 1]      # static members the unit defines
        inst[u] = [undname(x) for x, (k, v) in c.defs.items() if c.secs[k][0].startswith('.text') and c.secs[k][6] > 1]
        smem[u] = [simple(x) for x in stat if simple(x) and '::' in simple(x)]
    mods = json.loads(PDBMODS.read_text()); byproc, bytmpl, bycls = collections.defaultdict(set), collections.defaultdict(set), collections.defaultdict(collections.Counter)
    for obj, lib, procs in mods:
        b = Path(obj.replace('\\', '/')).stem
        for p in procs:
            if 'RBX::' in p and not re.match(r'(std|boost|G3D|stdext)::', p): bytmpl[spell(p)].add(b)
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
        if not named and Path(u).stem.casefold() not in known:
            v = collections.Counter(m for x in inst[u] for m in bytmpl.get(spell(x), ()) if len(bytmpl[spell(x)]) == 1)
            tot = sum(v.values()); hs = [(x, 'pdb-instance') for m, k in v.most_common(1) if k * 2 > tot for x in near(m, u) if x != u]
            ar = collections.Counter(a for x in inst[u] if '<' in x and not x.startswith('std::') for a in set(re.findall(r'RBX::(?:\w+::)*(\w+)(?=[,>* ])', x)) if a.casefold() in known)
            if ar and hs:      # an instance over class X found in another file only counts with several witnesses
                a = ar.most_common(1)[0][0]
                if Path(hs[0][0]).stem.casefold() != a.casefold() and v.most_common(1)[0][1] < 3: hs = []
            if not hs and smem[u]:
                t2, k2 = collections.Counter(x.rsplit('::', 1)[0] for x in smem[u]).most_common(1)[0]; st = t2.rsplit('::', 1)[-1]
                if k2 * 2 > len(smem[u]) and t2 not in NAMESPACES:
                    mod = st if st.casefold() in known or not bycls.get(t2) else bycls[t2].most_common(1)[0][0]
                    hs = [(x, 'static-member') for x in near(mod, u) if x != u]
            if not hs:         # every template here is instantiated for one class: it belongs with that class
                own = [x for x in inst[u] if not re.match(r'(std|stdext)::', x)]; fa = collections.Counter()
                for x in own:
                    for a in dict.fromkeys(re.findall(r'<(?:const )?(?:RBX::)((?:\w+::)*\w+)(?=[,>* ])', x)): fa[a] += 1
                fa = collections.Counter({a: k for a, k in fa.items() if a.split('::')[-1] not in GENERIC})
                if fa:
                    a, k = fa.most_common(1)[0]; st = a.split('::')[-1]; second = fa.most_common(2)[1][1] if len(fa) > 1 else 0
                    if k > second and k * 5 >= 3 * sum(fa.values()):
                        m2 = bycls.get('RBX::' + a) or {}; mod = st if st.casefold() in known else (max(m2, key=m2.get) if m2 else st)
                        hs = [(x, 'template-class') for x in near(mod, u) if x != u]
            if hs: rows.append({'from': u, 'class': '', 'n': 0, 'homes': hs})
            continue
        if not named: continue
        cls = collections.Counter(f.rsplit('::', 1)[0] for f in named); top, n = cls.most_common(1)[0]
        if n * 2 < len(named): continue
        cand = []; ns = top in NAMESPACES; stem = top.rsplit('::', 1)[-1]
        if ns and len(named) < len(fs): continue
        pm = collections.Counter(m for f in named for m in byproc.get(f, ()) if len(byproc[f]) == 1)
        if pm:                        # an inline method is emitted in whatever module used it: trust the module only if it is a main one for the
            mod = pm.most_common(1)[0][0]      # class, or no layout file is named after the class
            c = bycls.get(top) or {}
            if (ns or c.get(mod, 0) * 2 >= sum(c.values())) and (ns or mod.casefold() == stem.casefold() or stem.casefold() not in known):
                cand += [(x, 'pdb-method') for x in near(mod, u)]
        if ns: pass
        elif bycls.get(top) and stem.casefold() not in known and max(bycls[top].values()) >= max(3, 0.7 * sum(bycls[top].values())): cand += [(x, 'pdb-class') for x in near(bycls[top].most_common(1)[0][0], u)]
        if not ns: cand += [(x, 'class-name') for x in near(top.rsplit('::', 1)[-1], u)]
        big = owner[top].most_common(1)[0]
        if not ns and big[1] > owner[top][u]: cand.append((big[0], 'class-owner'))
        seen = []; here = Path(u).parent
        for h, why in cand:
            if not why.startswith('pdb') and Path(h).parent != here and h != u: continue
            if h == u:                           # this unit is the home, unless the PDB already named another file
                if not (seen and seen[0][1].startswith('pdb') and Path(u).stem.casefold() not in known): seen = []
                break
            if h not in [s[0] for s in seen]: seen.append((h, why))
        if seen: rows.append({'from': u, 'class': top, 'n': len(named), 'homes': seen[:3]})
    Path(out).write_text(json.dumps(rows, indent=1))
    print(len(us), 'units', len(rows), 'candidates', collections.Counter(r['homes'][0][1] for r in rows))


# ---------------------------------------------------------------- merge text
def nslevel(ls):
    """for each line: does it start at file or namespace level (not inside a function, class or initialiser)?"""
    t = '\n'.join(ls); t = re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', lambda m: re.sub(r'[^\n]', ' ', m[0]), t, flags=re.S); out, st, last = [], [], ''
    for l in t.split('\n'):
        out.append(all(st)); 
        if l.lstrip().startswith('#'): continue
        for c in l:
            if c == '{': st.append(bool(re.search(r'(\bnamespace(\s+\w+)?|\bextern\s+"?\s*C?\s*"?)\s*$', last))); last = ''
            elif c == '}':
                if st: st.pop()
                last = ''
            elif c == ';': last = ''
            else: last = (last + c)[-80:]
        last += ' '
    return out


def blocks(ls):
    """top-level (brace depth relative) declarations in a list of lines: [(start, end, normalised text)]"""
    out, i, n = [], 0, len(ls); top = nslevel(ls)
    while i < n:
        s = ls[i]
        if top[i] and re.match(r'\s*(typedef|struct|class|enum|union|inline|static|extern|template|using|const)\b', s) and not re.match(r'\s*extern\s+"C"\s*\{?\s*$', s):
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


def leading(t):
    """the directive block a file starts with, up to its last leading #include"""
    ls = t.replace('\r\n', '\n').split('\n'); z = 0; d = 0
    for i, l in enumerate(ls):
        x = l.strip()
        if x and not x.startswith(('//', '#')): break
        if re.match(r'#\s*if', x): d += 1
        if re.match(r'#\s*endif', x): d -= 1
        if (INC.match(l) or x.startswith('#')) and d == 0: z = i + 1
    return '\n'.join(ls[:z]) + '\n' if z else ''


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
    if order in (4, 5) and finc:                    # FROM's preamble (defines, undefs, includes in their own order) stays in one piece
        pre = [l for l in fl[k:finc[-1] + 1] if l.strip() and not l.lstrip().startswith('//') and not (INC.match(l) and key(l) in skip)]
        body = [l for i, l in enumerate(fl[finc[-1] + 1:])]
        dr = set()
        for a, z, t in blocks(body):
            if t in seen and len(t) > 12: dr.update(range(a, z + 1))
        body = [l for i, l in enumerate(body) if i not in dr]
        hd = [l for l in tl[:1] if l.startswith('// RoConstruct:')]; rest = tl[len(hd):]
        if order == 4: # directives FROM needs first, then INTO unchanged
            mine = {key(l) for l in pre if INC.match(l)}
            out = hd + pre + [l for i, l in enumerate(rest) if not (INC.match(l) and key(l) in mine and i + len(hd) <= (tinc[-1] if tinc else 0))] + [''] + body
        else: out = tl + [''] + pre + [''] + body
        t = re.sub(r'\n{3,}', '\n\n', '\n'.join(out)).rstrip('\n') + '\n'
        return t.replace('\n', '\r\n') if crlf else t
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


def repair(C, home, ti, fi, fl, order, tries=8):
    """compile; while the only problem is something declared twice, drop FROM's copy (an include or a declaration) and retry.
    The byte compare afterwards is what makes this safe."""
    pre = leading(ti) if order in (0, 5) else None; skip, err = set(), ''; body_drop = set(); f = fi.replace('\r\n', '\n').split('\n')
    incl = {key(l): re.sub(r'.*[<"]([^>"]+)[>"].*', r'\1', l).replace('\\', '/').casefold() for l in f if INC.match(l)}
    for _ in range(tries):
        nt = merge_text(ti, '\n'.join(l for i, l in enumerate(f) if i not in body_drop), order, skip)
        m, err = C(home, nt, fl, pre)
        if m is not None and pre: m, err = C(home, nt, fl)      # the snapshot changes a few inlining choices: it only screens errors
        if m is not None: return nt, m, ''
        done = False; nl = nt.replace('\r\n', '\n').split('\n'); live = [i for i in range(len(f)) if i not in body_drop]; S = [f[i].strip() for i in live]
        sig = lambda ls: re.sub(r'\s+', '', ' '.join(re.sub(r'//.*', '', l) for l in ls).split('{')[0]); own = None
        for x in err.splitlines():          # every duplicate the compiler reports, in one go
            g = re.match(r'\s*(.*?)\((\d+)\) : (?:fatal )?error (C\d+)', x)
            if not g or g[3] not in REDEF: continue
            fn = g[1].replace('\\', '/').casefold()
            if 'absorb_' in fn:
                r = enclosing(nl, min(int(g[2]), len(nl)) - 1)
                if not r: continue
                t = [l.strip() for l in nl[r[0]:r[1] + 1]]; n = len(t)
                hit = next((live[k:k + n] for k in range(len(live) - n + 1) if S[k:k + n] == t), None)
                if not hit and '{' in ''.join(t):      # the compiler names INTO's copy: find FROM's by signature
                    if own is None:
                        own = {}
                        for k in range(len(live)):
                            if '{' in S[k]:
                                e = enclosing(S, k)
                                if e: own.setdefault(sig(S[e[0]:e[1] + 1]), live[e[0]:e[1] + 1])
                    hit = own.get(sig(t)) if len(sig(t)) > 8 else None
                if hit: body_drop.update(hit); done = True; continue
            h = [k for k, v in incl.items() if k not in skip and (fn.endswith('/' + v))]
            if h: skip.update(h); done = True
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
        s.cl, s.runner = cl, runner; s.out = ROOT / 'out/one-build/fold'; cl.OUT = s.out / ('w%d' % os.getpid())      # own folder per worker: they used to overwrite one shared .pch
        for d in s.out.glob('w*'):
            try:
                if time.time() - d.stat().st_mtime > 10800: shutil.rmtree(d, ignore_errors=True)
            except FileNotFoundError: pass      # another worker removed it first
        (cl.OUT / 'obj').mkdir(parents=True, exist_ok=True)
        cl._MEMO_FILE = cl.OUT / 'stat-memo.json'; cl.STAGE = SG / 'layout-stage/overlay'; assert cl.STAGE.exists()
        cl.OUT.joinpath('pch').mkdir(exist_ok=True)
        cl.RBXGS_LAST = True; s.want = set((LK / 'srcgate-pch.txt').read_text().split())
        def run_cl(runner, tc, args, d):      # one attempt: most merge tests are meant to fail
            pre = getattr(s.tls, 'pre', None); pch = pre and s.pch(runner, tc, args, d, pre)
            for _ in range(8):     # C3190 / C2770 on boost::function explicit instantiations come and go for the same input
                r = runner.rebuild.run(tc, 'cl', args[:-1] + ['/Zm400', '/Yu', '/Fp' + str(pch), args[-1]] if pch else args, d)
                if r[0] == 0 or not ('C3190' in r[1] or 'C2770' in r[1]): break
            return r
        cl.run_cl = run_cl
        s.tls = threading.local(); ep = cl.ensure_pch
        cl.ensure_pch = lambda *a: ep(*a) if getattr(s.tls, 'on', False) else None
        s.tc = runner.selected_toolchain({}); s.ev = json.loads((L / 'evidence.json').read_text(encoding='utf-8')); s.n = 0; s.lock = threading.Lock()

    def pch(s, runner, tc, args, d, pre):
        """snapshot of a home's leading include block (90% of a compile is header parsing); shared by all workers"""
        a = [x for x in args[:-1] if not x.startswith(('/Fo', '/Fd', '/showIncludes'))]; k = hashlib.sha1('\0'.join(a + [pre, str(Path(args[-1]).parent)]).encode('latin-1')).hexdigest()[:16]
        if shutil.disk_usage(s.out).free < 5 << 30: return None      # snapshots are 20-60 MB each
        q = s.out / 'home-pch'; q.mkdir(exist_ok=True); f, ok, bad, lock = q / (k + '.pch'), q / (k + '.ok'), q / (k + '.bad'), q / (k + '.lock')
        for _ in range(600):
            if ok.exists(): return f
            if bad.exists(): return None
            try: os.close(os.open(lock, os.O_CREAT | os.O_EXCL)); break
            except OSError: time.sleep(0.3)
        else: return None
        c = Path(args[-1]).parent / ('ABSORB_pch_%s.cpp' % k); c.write_bytes((pre + '#pragma hdrstop\n').encode('latin-1'))
        try: code, _ = runner.rebuild.run(tc, 'cl', a + ['/Zm400', '/Yc', '/Fp' + str(f), '/Fo' + str(q / (k + '.obj')), '/Fd' + str(q / (k + '.pdb')), str(c)], d)
        finally: c.unlink()
        (ok if code == 0 else bad).write_text(''); lock.unlink(missing_ok=True); return f if code == 0 else None

    def wants(s, rel):
        """built with the precompiled header? srcgate-pch.txt lists file names and folders ('client/win/')"""
        return Path(rel).name in s.want or any(w[-1] == '/' and w in rel for w in s.want)

    def flags(s, rel):
        return ((s.ev.get(EV + rel) or {}).get('build') or {}).get('flags') or s.cl.DEFAULT

    def __call__(s, rel, text, flags, pre=None):
        """compile, or reuse the object an earlier tool made from the same text and flags (each keeps the list of files it included; dropped when one is newer, or when a header was added or removed)"""
        with s.lock:
            if not hasattr(s, 'hdr'):
                hs = [p for d in ('native-headers', 'native-headers-parent') for p in (L.parent / d).rglob('*') if p.is_file()] + [p for p in s.cl.STAGE.rglob('*') if p.is_file()]
                s.hdr = max(p.stat().st_mtime for p in hs); s.tree = hashlib.sha1('\0'.join(sorted(map(str, hs))).encode()).hexdigest(); s.mt = {}; s.oc = Path(os.environ['TEMP']) / 'roc_objcache'; s.oc.mkdir(exist_ok=True)
                for p in s.oc.glob('*.*'):
                    try:
                        if p.stat().st_mtime < time.time() - 86400: p.unlink(missing_ok=True)
                    except OSError: pass
                for n, q in enumerate(sorted((s.out / 'home-pch').glob('*.ok'), key=lambda q: -q.stat().st_mtime)):      # 70 MB each: newest 120, and none older than a header edit
                    try:
                        if n >= 120 or q.stat().st_mtime < max(s.hdr, time.time() - 86400): q.unlink(); [x.unlink() for x in (q.with_suffix('.pch'), q.with_suffix('.obj'))]
                    except OSError: pass
        # a header snapshot (pre) turns some inlined c_str() calls into real calls: exactness checks must compile without it
        q = s.oc / (hashlib.sha1('\0'.join((rel, flags + ' want' * (s.wants(rel)), 'pch%s' % s.hdr if pre else '', s.tree, text.replace('\r\n', '\n'))).encode('utf-8', 'replace')).hexdigest() + '.obj')
        if q.exists() and s.fresh(q): return Coff(str(q)), ''
        t0 = time.time(); m, e = s.compile(rel, text, flags, pre)
        if m is not None:
            dl = q.with_suffix('.%d.%d.d' % (os.getpid(), threading.get_ident())); dl.write_text('\n'.join([repr(t0)] + s.tls.deps), encoding='utf-8')
            try: os.replace(dl, q.with_suffix('.d'))
            except PermissionError: dl.unlink(missing_ok=True); return m, e
            r = q.with_suffix('.%d.%d' % (os.getpid(), threading.get_ident())); r.write_bytes(m.b)
            try: os.replace(r, q)
            except PermissionError: r.unlink(missing_ok=True)      # another thread is storing the same object
        return m, e

    def fresh(s, q):
        """no file the cached object included changed since its compile started"""
        try: t, *ds = q.with_suffix('.d').read_text(encoding='utf-8').split('\n')
        except OSError: return False
        for d in ds:
            if d not in s.mt:
                try: s.mt[d] = os.stat(d).st_mtime
                except OSError: s.mt[d] = 1e99
            if s.mt[d] >= float(t): return False
        return True

    def compile(s, rel, text, flags, pre=None):
        s.tls.pre = None
        if pre and text.replace('\r\n', '\n').startswith(pre):
            s.tls.pre = pre; text = pre + '#pragma hdrstop\n' + text.replace('\r\n', '\n')[len(pre):]
        with s.lock: s.n += 1; n = s.n
        p = (L / rel).parent / ('ABSORB_%d_%d_%s' % (os.getpid(), n, Path(rel).name)); s.tls.on = s.wants(rel)
        p.write_bytes(text.encode('latin-1'))
        try:
            for k in range(20):      # workers share the precompiled-header folder
                try: r = s.cl.compile_one(s.runner, s.tc, p, flags + ' /D__LAYOUT_OVERLAY__', s.cl.OUT / 'obj', {}); break
                except PermissionError: time.sleep(1 + k % 3)
            else: return None, 'shared folder busy'
            if not r['ok']: return None, r.get('log') or r.get('error') or '?'
            s.tls.deps = [x for x in r['deps'] if x != str(p)]; c = Coff(r['object']); os.unlink(r['object']); return c, ''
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


class Fns(dict): unit = None


def ofuncs(rel):
    v = _ofuncs(rel); f = Fns(v[0]); f.unit = rel; return f, v[1]


def _ofuncs(rel):
    """functions of a unit's current object: (funcs, weak names), cached on disk by the object's mtime and size"""
    import pickle
    o = OBJ / on(rel); st = o.stat(); f = FC / (o.name + '.pkl'); tag = (st.st_mtime_ns, st.st_size, 5)
    try:
        t, v = pickle.loads(f.read_bytes())
        if t == tag: return v
    except Exception: pass
    c = Coff(o); v = (c.funcs(), {Coff.norm(x) for x, (k, _) in c.defs.items() if c.secs[k][6] > 1})
    FC.mkdir(parents=True, exist_ok=True); t = f.with_suffix('.%d' % os.getpid()); t.write_bytes(pickle.dumps((tag, v)))
    try: os.replace(t, f)
    except OSError: t.unlink(missing_ok=True)      # another worker just wrote the same entry
    return v


def weak_elsewhere(n, parts):
    """a COMDAT the compiler no longer emits here is fine when another unit still provides it, or when it is an unreferenced constant"""
    global WEAK
    if re.search(r'@@2[HI_][BNI]|^__real@', n): return True
    if WEAK is None:
        WEAK = collections.Counter()
        for u in units(): WEAK.update(ofuncs(u)[1])
    return WEAK[n] > sum(any(Coff.norm(x) == n for x in p) for p in parts)


STRONG = None


def clashes(extra):
    """newly emitted {name: hash} that would collide at link time: another unit defines it as its own (explicit specialisation), or the
    copies the other units emit are all different from this one (whichever object comes first would win)"""
    global STRONG
    if STRONG is None:
        STRONG = (set(), collections.defaultdict(set))
        for u in units():
            for n, v in ofuncs(u)[0].items():
                n = Coff.norm(n); STRONG[1][n].add(v[0])
                if v[1] <= 1: STRONG[0].add(n)
    return [n for n, h in extra.items() if n in STRONG[0] or n in STRONG[1] and h not in STRONG[1][n]]


def known(n, h):
    clashes({}); return h in STRONG[1].get(n, ())


COP = None; LIVE = set()


def copies(n):
    """(copies of n as [(link position, unit, hash)] first one wins, object that supplied it in the last clean link, its hash)"""
    global COP
    if COP is None:
        a = json.loads((ROOT / 'out/one-build/addr.json').read_text()); tag = sorted(SG.glob('*/srcgate.rsp'), key=lambda f: f.stat().st_mtime)
        pos, c = {}, collections.defaultdict(list)
        for l in tag[-1].read_text(errors='replace').splitlines(): pos.setdefault(l.strip().strip('"').replace(chr(92), '/').rsplit('/', 1)[-1], len(pos))
        for u in units():
            for x, v in ofuncs(u)[0].items(): c[Coff.norm(x)].append((pos.get(on(u), 1 << 30), u, v[0]))
        for x in c.values(): x.sort()
        COP = c, {Coff.norm(k): v[1] for k, v in a.items()}, {on(u): u for u in units()}, pos
        r = ROOT / 'out/one-build'; clean = [r / 'run' / ('srcgate-%s.map' % l.split()[1]) for l in (r / 'srcgate/last-clean.txt').read_text().splitlines()]; live = next(f for f in reversed(clean) if f.exists()).read_text(errors='ignore'); LIVE.update(Coff.norm(x) for x in re.findall(r'(?m)^ [0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)', live))
    o = COP[1].get(n); c = COP[0].get(n, []); u = COP[2].get(o)
    return c, o, next((h for _, x, h in c if x == u), None)


AT = None


def differs(m, parts):
    """names whose definition in the merged object is not one of the originals' definitions, or for an inline: names where the
    linker would keep another copy than it does now. AT: the object the merged unit must be linked before so that every inline keeps
    its present copy (None: the home's own place is fine)"""
    global AT
    got = m.funcs(); bad = []; us = {p.unit for p in parts}; home = parts[0].unit; rules = []; none = re.compile(r'@@2[HI_][BNI]|^__real@')
    want = collections.defaultdict(set); weak = collections.defaultdict(lambda: True)
    for p in parts:
        for n, (h, sel, sec) in p.items(): n = Coff.norm(n); want[n].add(h); weak[n] &= sel > 1
    g = {Coff.norm(n): v[0] for n, v in got.items()}; ex = [n for n in g if n not in want]; clash = set(clashes({n: g[n] for n in ex}))
    for n in [*want, *ex]:
        if n in want and not weak[n] or n in ex and n in STRONG[0]:
            if n in clash or n in want and g.get(n) not in want[n]: bad.append(n)
            continue
        c, o, h = copies(n); left = [x for x in c if x[1] not in us]
        if o and o not in COP[2] or n not in want and not c: continue                       # a library supplies it / nobody else has it
        if h is None:
            if n in clash or n in want and g.get(n) not in want[n] and (n in g and not known(n, g[n]) or n not in g and n in LIVE and not weak_elsewhere(n, parts)): bad.append(n)
            continue
        mine, other = g.get(n) == h, bool(left) and left[0][2] == h
        if n not in g: bad += [n] * (n in LIVE and not other and (bool(left) or not none.search(n)))      # not in the link's map: /OPT:REF dropped it, nobody calls it
        elif not left: bad += [n] * (not mine)
        elif not mine and not other: bad.append(n)
        elif mine != other: rules.append((n, left[0][0], mine))      # mine: link before that copy; other: after it
    at = COP[3].get(on(home), 1 << 30); fails = lambda a: [n for n, q, first in rules if (a < q) != first]
    best = min([at] + [q + 0.5 for _, q, first in rules if not first], key=lambda a: (len(fails(a)), abs(a - at)))
    AT = None if best == at else min((q, o) for o, q in COP[3].items() if q > best and COP[2].get(o) not in us)[1] if best < max(COP[3].values()) else ''
    return bad + fails(best), ex


REJ = ROOT / 'out/one-build/fold/rejects.json'      # (home text, FROM text, tool revision) -> reason: a pair that failed is not compiled again
REV = '11'


def pair_key(home, text, ft): return hashlib.sha1('\0'.join((REV, home, text, ft)).encode('latin-1')).hexdigest()


_C = None
BUDGET = 10      # compiles spent on one pair


def comp():
    global _C
    _C = _C or Compiler()
    return _C


def one(home, text, flags, parts, f, plans):
    """try to add FROM to a home text: (text, flags, plan) or (None, reason)"""
    C = comp(); ft = re.sub(r'(?m)^// native-(?:flags|profile): .*\r?\n?', '', (L / f).read_bytes().decode('latin-1')); fp = ofuncs(f)[0]; note = ''; n0 = C.n; errs = set()
    for fl, order in plans:
        if C.n - n0 >= BUDGET: break
        nt, m, err = repair(C, home, text, ft, fl, order) if order != 3 else prefer_from(C, home, text, ft, fl)
        if m is None:
            e = ' / '.join(x.split('error ')[-1][:140] for x in err.splitlines()[:3]); note = note or 'compile: ' + e; continue
        bad, _ = differs(m, parts + [fp])
        if not bad: return nt, fl, order
        note = 'bytes: %d %s' % (len(bad), bad[:2])
    return None, note, None


def solo(it):
    """one pair against the unmerged home"""
    home, f = it; C = comp(); fs = flagsets(C.flags(home), C.flags(f))
    plans = [(fs[0], 0), (fs[0], 4)] + [(x, o) for x in fs[1:] for o in (0, 4)] + [(fs[0], o) for o in (5, 3, 1, 2)]
    t, a, b = one(home, (L / home).read_bytes().decode('latin-1'), C.flags(home), [ofuncs(home)[0]], f, plans)
    g = re.match(r'bytes: (\d+)', a or '')
    if t is None and g and int(g[1]) <= 5:      # a now visible function got inlined: try inlining only what is declared inline
        x = fs[0].replace('/Ob2', '/Ob1'); t, a2, b = one(home, (L / home).read_bytes().decode('latin-1'), C.flags(home), [ofuncs(home)[0]], f, [(x, 0), (x, 4)]); a = a2 if t is not None else a
    return home, f, t is not None, (a, b) if t is not None else a


def join(it):
    """all pairs that worked alone, added to one home in turn"""
    home, fr, outd = it; C = comp(); text = (L / home).read_bytes().decode('latin-1'); flags = C.flags(home); parts = [ofuncs(home)[0]]; ok, fails = [], {}
    for f, why, (fl, order) in sorted(fr, key=lambda x: (L / x[0]).stat().st_size):
        fs = list(dict.fromkeys([flags, fl] + flagsets(flags, fl)))
        t, a, b = one(home, text, flags, parts, f, [(x, o) for x in fs for o in dict.fromkeys((order, 0, 4))])
        if t is None: fails[f] = [home, why, 'with others: ' + a]; continue
        text, flags, at = t, a, AT; parts.append(ofuncs(f)[0]); ok.append((f, why))
    if not ok: return None, fails
    tf = Path(outd) / 'text' / on(home).replace('.obj', ''); tf.write_bytes(text.encode('latin-1'))
    return {'op': 'fold', 'into': home, 'from': [f for f, _ in ok], 'why': dict(ok), 'text': str(tf), 'flags': flags, **({'before': at} if at else {})}, fails


def try_all(planf, outd):
    from concurrent.futures import ProcessPoolExecutor, as_completed
    rows = json.loads(Path(planf).read_text()); outd = Path(outd); (outd / 'text').mkdir(parents=True, exist_ok=True); t0 = time.time()
    taken = {r['from'] for r in rows}; rej = json.loads(REJ.read_text()) if REJ.exists() else {}; ops, fails, jobs, why, pk = [], {}, [], {}, {}
    for r in rows:
        h = next((x for x in r['homes'] if x[0] not in taken), None)
        if not h: continue
        f = r['from']; pk[f] = pair_key(h[0], (L / h[0]).read_bytes().decode('latin-1'), (L / f).read_bytes().decode('latin-1')); why[f] = h[1]
        if pk[f] in rej: fails[f] = [h[0], h[1], rej[pk[f]]]
        else: jobs.append((h[0], f))
    good = collections.defaultdict(list)
    with ProcessPoolExecutor(int(os.environ.get('FOLD_WORKERS', '6'))) as ex:
        list(ex.map(ofuncs, list(units()), chunksize=40)); print('%d pairs, %d known rejects, objects read %ds' % (len(jobs), len(fails), time.time() - t0), flush=True)
        for n, r in enumerate(as_completed([ex.submit(solo, j) for j in jobs])):
            home, f, ok, x = r.result()
            if ok: good[home].append((f, why[f], x))
            else: fails[f] = [home, why[f], x]; rej[pk[f]] = x
            if n % 20 == 19: print('%d tried, %d fit, %ds' % (n + 1, sum(map(len, good.values())), time.time() - t0), flush=True); REJ.write_text(json.dumps(rej))
        for op, fa in ex.map(join, [(h, fr, str(outd)) for h, fr in good.items()]):
            fails.update(fa); ops += [op] if op else []
    import shutil; shutil.rmtree(ROOT / 'out/one-build/fold/home-pch', ignore_errors=True)
    REJ.write_text(json.dumps(rej)); (outd / 'ops.json').write_text(json.dumps(ops, indent=1)); (outd / 'fail.json').write_text(json.dumps(fails, indent=1))
    print('FOLD done: %d homes, %d files merged, %d rejected, %ds' % (len(ops), sum(len(o['from']) for o in ops), len(fails), time.time() - t0))


if sys.platform == 'win32' and __name__ == '__main__':      # idle priority (children inherit it): a gate's timed game launch must not starve
    import ctypes; ctypes.windll.kernel32.SetPriorityClass(ctypes.c_void_p(-1), 0x40)

if __name__ == '__main__':
    {'plan': lambda: plan(sys.argv[2]), 'try': lambda: try_all(sys.argv[2], sys.argv[3])}[sys.argv[1]]()
