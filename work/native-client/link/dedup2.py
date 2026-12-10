"""dedup2.py ROWS.tsv OUTDIR_LAYOUT [--native] : strict-same rows -> precise cut of the loser's single out-of-line definition.
Demangles with VS2008 undname, parses top-level function definitions of the loser source (comments/strings/preprocessor masked), matches
class-qualified name + const + parameter types (loose token match), cuts with line padding and `// dedup: <name> defined in <winner obj>`.
Layout losers (client_*.cpp.obj): cut copies of rebuild/2008-06/layout-snapshot/<REL> -> OUTDIR/<REL> + OUTDIR/cuts.tsv (no compile).
Native losers (rebuild/2008-06/native-classes/<stem>.cpp): edited in place only with --native.
Skipped (reported): home-file loser + mined/one-build winner, no/multi match, free fn needing its own prototype, inline/static free fns.
Only function definitions are cut; `template class X<..>;` explicit instantiation lines are never touched. 12-07 ldd3."""
import re, sys, collections, json
from pathlib import Path
H = Path(__file__).resolve().parent; R = H.parents[2]; sys.path.insert(0, str(H)); sys.path.insert(0, str(H.parent))
import identity_unlock_common as ic
rows_f, out = sys.argv[1], Path(sys.argv[2]); NATIVE = '--native' in sys.argv
snap = R / 'rebuild/2008-06/layout-snapshot'; ncls = R / 'rebuild/2008-06/native-classes'
layout = {}
for p in snap.rglob('*.cpp'):
    rel = p.relative_to(snap).as_posix(); layout[rel.replace('/', '_').lower() + '.obj'] = rel
KW = r'\b(?:class|struct|enum|union)\s+'
def mask(s):
    o = list(s); n = len(s); i = 0; bol = True
    while i < n:
        c = s[i]
        if c == '/' and s[i:i+2] == '//':
            j = s.find('\n', i); j = n if j < 0 else j
            for k in range(i, j): o[k] = ' '
            i = j
        elif c == '/' and s[i:i+2] == '/*':
            j = s.find('*/', i + 2); j = n if j < 0 else j + 2
            for k in range(i, j):
                if s[k] not in '\r\n': o[k] = ' '
            i = j
        elif c in '"\'':
            j = i + 1
            while j < n and s[j] != c and s[j] != '\n':
                j += 2 if s[j] == '\\' else 1
            for k in range(i + 1, min(j, n)): o[k] = '_'
            i = j + 1; bol = False
        elif c == '#' and bol:
            j = i
            while True:
                e = s.find('\n', j); e = n if e < 0 else e
                if e > 0 and s[e-1:e] == '\\' or s[max(0, e-2):e] == '\\\r': j = e + 1; continue
                if e > 0 and s[e-1] == '\r' and e > 1 and s[e-2] == '\\': j = e + 1; continue
                break
            for k in range(i, min(e, n)):
                if s[k] not in '\r\n': o[k] = ' '
            i = e
        else:
            if c == '\n': bol = True
            elif c not in ' \t\r': bol = False
            i += 1
    return ''.join(o)
def match_br(m, i):
    d = 0
    while i < len(m):
        if m[i] == '{': d += 1
        elif m[i] == '}':
            d -= 1
            if d == 0: return i
        i += 1
    return -1
def split_top(s, sep):
    res, d, cur, i = [], 0, '', 0
    while i < len(s):
        c = s[i]
        if c in '<(': d += 1
        elif c in '>)' : d -= 1
        if d == 0 and s.startswith(sep, i) and not (sep == ',' and False):
            res.append(cur); cur = ''; i += len(sep); continue
        cur += c; i += 1
    res.append(cur); return res
def strip_q(s): return re.sub(r'\b[A-Za-z_]\w*\s*::\s*', '', s)
def nrm(s): return re.sub(r'\s+', '', strip_q(re.sub(KW, '', s)))
def comp_norm(c, last):
    c = c.strip()
    if c.startswith('operator'): return re.sub(r'\s+', '', c)
    if last: c = re.sub(r'<.*>$', '', c)       # function-template args (explicit specialisation) dropped
    c = re.sub(r'&?\s*(?:char|int|long|unsigned|short|bool|void)\s*\*', '', c)  # demangled non-type arg: &char *sX -> sX
    c = re.sub(r'(?<=[<,])&', '', c)
    return nrm(c)
def _collapse_bs(p):
    # demangled std::basic_string<char,traits,alloc<..>> vs source std::string: collapse balanced <> span
    while True:
        i = p.find('basic_string<')
        if i < 0: return p
        d = 0; j = i + len('basic_string')
        while j < len(p):
            if p[j] == '<': d += 1
            elif p[j] == '>':
                d -= 1
                if d == 0: break
            j += 1
        if j >= len(p): return p
        p = p[:i] + 'string' + p[j+1:]
def ptoks(p):
    p = re.sub(r'=.*$', '', p); p = _collapse_bs(p); p = strip_q(re.sub(KW, '', p)); p = re.sub(r'__ptr64|__cdecl', '', p)
    return re.findall(r'[A-Za-z_]\w*|\*|&|\.\.\.', p)
SKIPW = {'const', 'volatile'}
def p_ok(dm, src):
    a, b = ptoks(dm), ptoks(src)
    if a.count('*') != b.count('*') or a.count('&') != b.count('&'): return False
    aw = collections.Counter(w for w in a if w not in '*&' and w not in SKIPW); bw = collections.Counter(w for w in b if w not in '*&' and w not in SKIPW)
    if aw - bw: return False
    if (bw - aw) and sum((bw - aw).values()) > 1: return False
    return a.count('const') == b.count('const') or True
def params_ok(dps, sps):
    if dps == ['void'] or dps == ['']: dps = []
    sps = [x for x in sps]
    if [x.strip() for x in sps] in (['void'], ['']): sps = []
    return len(dps) == len(sps) and all(p_ok(a, b) for a, b in zip(dps, sps))
def parse_dem(d):
    if d is None or '`' in d.replace("`anonymous namespace'::", ''): return None
    d = d.replace("`anonymous namespace'::", '')
    m = re.search(r'__(?:thiscall|cdecl|stdcall|fastcall)\s+', d)
    if not m: return None
    member = bool(re.match(r'(public|private|protected):', d)); rest = d[m.end():].strip()
    cv = re.search(r'\)\s*((?:const|volatile|\s)*)(?:__ptr64)?\s*$', rest)
    if not cv or '(' not in rest: return None
    const = 'const' in cv.group(1); body = rest[:cv.start() + 1]
    dd, i = 0, len(body) - 1
    while i >= 0:
        if body[i] == ')': dd += 1
        elif body[i] == '(':
            dd -= 1
            if dd == 0: break
        i -= 1
    fq, par = body[:i].strip(), body[i + 1:-1]
    k = fq.rfind('operator')
    if k >= 0: head, nm = fq[:k].rstrip(':').strip(), fq[k:]; comps = split_top(head, '::') if head else []; comps.append(nm)
    else: comps = split_top(fq, '::')
    return dict(member=member, const=const, comps=[comp_norm(c, i == len(comps) - 1) for i, c in enumerate(comps)], params=split_top(par, ','), disp=fq)
NAMERE = re.compile(r'((?:[\w~]+(?:\s*<[^()]*?>)?\s*::\s*)*)(operator\s*(?:\(\s*\)|[^\s\w(]+|[\w\s*&]+?)|~?\w+(?:\s*<[^()]*?>)?)\s*\(')
def parse_defs(src):
    m = mask(src); defs = []; i = 0; n = len(m); last = -1; stack = 0
    while i < n:
        c = m[i]
        if c == ';' or c == '}': last = i; i += 1; continue
        if c == '{':
            hdr = m[last + 1:i]; hs = last + 1 + (len(hdr) - len(hdr.lstrip()))
            h = hdr.strip()
            if re.search(r'\bnamespace\b|extern\s*"\w*"\s*$', h) and '(' not in h.split('namespace')[-1] if 'namespace' in h else re.search(r'extern\s*"\w*"\s*$', h):
                last = i; i += 1; continue
            e = match_br(m, i)
            if e < 0: break
            pre = h.split('(')[0]
            if '(' in h and not re.search(r'\b(class|struct|union|enum)\b', pre) and not h.rstrip().endswith('=') and not re.match(r'(if|for|while|switch|do)\b', h):
                defs.append((hs, e + 1, h))
            last = e; i = e + 1; continue
        i += 1
    return defs, m
def def_info(h):
    h2 = re.sub(r'^\s*template\s*<>\s*', '', h); isinl = bool(re.match(r'(.*\s)?(inline|static|__forceinline)\b', h2.split('(')[0]))
    for mm in NAMERE.finditer(h2):
        nm = mm.group(2).strip()
        if nm in ('__declspec', 'throw', 'DECLSPEC') or re.match(r'(return|if|while|for|switch)$', nm): continue
        if h2[:mm.start()].count('(') != h2[:mm.start()].count(')'): continue
        j = mm.end(); d = 1
        while j < len(h2) and d:
            d += (h2[j] == '(') - (h2[j] == ')'); j += 1
        par = h2[mm.end():j - 1]; after = h2[j:].split(':')[0] if True else ''
        comps = split_top(mm.group(1).rstrip(), '::')[:-1] if mm.group(1).strip() else []
        comps = [x for x in comps if x.strip()] + [nm]
        return dict(comps=[comp_norm(c, k == len(comps) - 1) for k, c in enumerate(comps)], params=split_top(par, ','),
                    const=bool(re.match(r'\s*(const|volatile)', after)) or ' const' in ' ' + after.split('{')[0].split(':')[0], qualified=len(comps) > 1, inl=isinl)
    return None
def matches(dm, di):
    if di['comps'] == [] or len(di['comps']) > len(dm['comps']): return False
    if di['comps'] != dm['comps'][-len(di['comps']):]: return False
    if dm['member'] and len(di['comps']) < 2: return False
    if dm['const'] != di['const'] and dm['member']: return False
    return params_ok(dm['params'], di['params'])
MINED = re.compile(r'^(Fn_|Unit_|OneBuild|dup5_|[0-9a-f]{6,8}[._]|revtp|.*\.s\.obj$)', re.I)
def winner_mined(w):
    if w.lower() in layout: return False
    return not (ncls / (w[:-4] + '.cpp')).exists() or bool(MINED.match(w))
def home(stem, dm):
    cl = dm['comps'][-2] if len(dm['comps']) > 1 else dm['comps'][0]; cl = re.sub(r'<.*', '', cl).lower().lstrip('t') if False else re.sub(r'<.*', '', cl).lower()
    s = re.sub(r'^(appunit[0-9a-f]+_?(2008)?|unit_[0-9a-f]+|client_)', '', stem.lower())
    return len(cl) >= 4 and (cl in stem.lower() or (len(s) >= 4 and s in cl))
rows = [l.rstrip('\n').split('\t') for l in open(rows_f)]; rows = [r for r in rows if r[0] == 'same' and r[2] != r[3]]
ic.undname_many([r[1] for r in rows if not r[1].startswith('_g_')])
srcs = {}; cuts = []; skip = collections.Counter(); notes = []; seen = set()
PINNED = {(f['symbol'], f['obj'].lower()) for f in json.load(open(H / 'fixes.json'))}  # 12-07: n19 cut a fixes.json provider (fix_gate FAIL)
for k, sym, loser, winner in rows:
    if (sym, loser.lower()) in PINNED: skip['pinned-fix'] += 1; continue
    if loser.lower() in layout: kind, path = 'layout', snap / layout[loser.lower()]; rel = layout[loser.lower()]
    elif (ncls / (loser[:-4] + '.cpp')).exists(): kind, path = 'native', ncls / (loser[:-4] + '.cpp'); rel = path.relative_to(R).as_posix()
    elif (srcd := R / 'src/2008-06' / (loser[:-4] + '.cpp')).exists() or (srcd := R / 'src/2008-06' / (re.sub(r'^(Unit_|Fn_)', '', loser[:-4], flags=re.I) + '.cpp')).exists(): kind, path = 'native', srcd; rel = path.relative_to(R).as_posix()
    else: skip['other'] += 1; continue
    dm = parse_dem(ic._UND.get(sym))
    if not dm: skip['data/special'] += 1; continue
    if path not in srcs:
        t = open(path, encoding='latin-1', newline='').read(); d, _ = parse_defs(t); srcs[path] = (t, d, [])
    t, defs, done = srcs[path]
    hit = []
    for d in defs:
        di = def_info(d[2])
        if di and matches(dm, di): hit.append((d, di))
    if len(hit) != 1:
        skip['nodef' if not hit else 'multi'] += 1; notes.append('%s\t%s\t%s\t%s' % ('nodef' if not hit else 'multi', loser, winner, ic._UND.get(sym))); continue
    (s, e, h), di = hit[0]
    if (s, e) in done: continue
    stem = Path(rel).stem
    if winner_mined(winner) and home(stem, dm) and not __import__('os').environ.get('DEDUP2_CUT_HOME'): skip['home-vs-mined'] += 1; notes.append('HOME\t%s\t%s\t%s' % (rel, dm['disp'], winner)); continue
    if not dm['member'] and (di['inl'] or not di['qualified']):
        nm = re.escape(di['comps'][-1])
        if di['inl']: skip['free-inline/static'] += 1; continue
        mt = mask(t)
        others = [x for x in re.finditer(r'\b' + nm + r'\b', mt) if not (s <= x.start() < e)]  # any use incl. fn-ptr (call_once(initLocalScope,...) broke Guid.cpp compile)
        decl = [x for x in others if mt.find(';', x.end()) >= 0 and re.match(r'[^;{}]*\)[^;{}]*;', mt[x.start():x.start() + 400]) and x.start() < s and re.match(r'[^\n]*\n?', mt[mt.rfind('\n', 0, x.start()) + 1:x.start()]).group(0).strip() != '' and not mt[mt.rfind('\n', 0, x.start()) + 1:x.start()].lstrip().startswith(('return', 'if'))]
        if others and not decl: skip['free-needs-proto'] += 1; continue
    # inline hazard (n19 audit): if another def in this TU calls a short function, the exe may inline it there;
    # cutting the def changes that caller. Block small bodies (<=25 lines) called elsewhere in the file.
    nm = re.sub(r'<.*', '', di['comps'][-1]).lstrip('~')
    if re.match(r'^[A-Za-z_]\w*$', nm) and t[s:e].count('\n') <= 25:
        mt = mask(t); caller = [x for x in re.finditer(r'\b' + re.escape(nm) + r'\s*\(', mt)
                                if not (s <= x.start() < e) and any(a + len(hh) < x.start() < b for a, b, hh in defs)]
        if caller: skip['inline-hazard'] += 1; notes.append('HAZARD\t%s\t%s\t%s' % (rel, dm['disp'], winner)); continue
    done.append((s, e)); cuts.append((kind, rel, dm['disp'], sym, winner, s, e, path))
byfile = collections.defaultdict(list)
for c in cuts: byfile[c[7]].append(c)
tsv = []; cnt = collections.Counter()
for path, cs in byfile.items():
    t = srcs[path][0]; nl = '\r\n' if '\r\n' in t else '\n'
    for kind, rel, disp, sym, winner, s, e, _ in sorted(cs, key=lambda c: -c[5]):
        t = t[:s] + '// dedup: %s defined in %s' % (disp, winner) + nl * t[s:e].count('\n') + t[e:]
        tsv.append((kind, rel, disp, winner)); cnt[kind] += 1
    if cs[0][0] == 'layout': dst = out / cs[0][1]; dst.parent.mkdir(parents=True, exist_ok=True)
    elif NATIVE:  # 12-07: back up first (untracked natives lost their cut bodies once; inlined cuts must be restorable)
        dst = path; bk = out / 'backup' / path.name; bk.parent.mkdir(parents=True, exist_ok=True); bk.write_bytes(open(path, 'rb').read())
    else: continue
    open(dst, 'w', encoding='latin-1', newline='').write(t)
out.mkdir(parents=True, exist_ok=True)
(out / 'cuts.tsv').write_text(''.join('\t'.join(c) + '\n' for c in tsv)); (out / 'skipped-home.tsv').write_text('\n'.join(notes) + '\n')
print('cuts', dict(cnt), 'files', len(byfile), 'skip', dict(skip))
