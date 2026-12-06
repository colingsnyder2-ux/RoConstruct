"""Static /alternatename audit (no link). Run: python alias_audit.py
Reads canonical.rsp + every listed .obj (COFF symbols + .drectve). .lib files are skipped.
Classes: dead (FROM defined in an obj, or never referenced as undefined), abi (sig mismatch),
toy (TO is placeholder func_/sub_/fn_/loc_ or toy/analog/stub name), ok.
Writes alias-audit.tsv and alias-audit-removals.txt (dead + abi unique FROM=TO pairs)."""
import re, struct, os, sys, collections
HERE = os.path.dirname(os.path.abspath(__file__))
RSP = os.path.join(HERE, 'canonical.rsp')
ALT = re.compile(rb'/alternatename:([^\s\x00=]+)=([^\s\x00]+)')

def coff(d):
    """-> (defined set, undefined set); externals only (COMDAT defs included)"""
    if len(d) < 20 or struct.unpack_from('<H', d, 0)[0] != 0x14c: return set(), set()
    ptr, n = struct.unpack_from('<II', d, 8); st = ptr + 18 * n
    de, un = set(), set(); i = 0
    while i < n:
        o = ptr + 18 * i; nm, val, sec, typ, cls, aux = struct.unpack_from('<8sIhHBB', d, o)
        if nm[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', nm, 4)[0]; name = d[st+off:d.index(b'\0', st+off)].decode('latin1')
        else: name = nm.rstrip(b'\0').decode('latin1')
        if cls == 2:
            if sec == 0 and val == 0: un.add(name)
            elif sec != 0: de.add(name)
        i += 1 + aux
    return de, un

# ---- minimal MSVC x86 mangled signature parser ----
class Bad(Exception): pass
def p_name(s, i):
    while True:
        if i >= len(s): raise Bad
        if s[i].isdigit(): i += 1
        else:
            if s.startswith('?$', i):
                i += 2
                while s[i] != '@': i += 1
                i += 1
                while s[i] != '@': i = p_type(s, i)
                i += 1
            else:
                while s[i] != '@': i += 1
                i += 1
        if i >= len(s): raise Bad
        if s[i] == '@': return i + 1
def p_type(s, i):
    c = s[i]
    if c in 'CDEFGHIJKMNX': return i + 1
    if c == '_': return i + 2
    if c.isdigit(): return i + 1
    if c in 'UVT': return p_name(s, i + 1)
    if c == 'W': return p_name(s, i + 2)
    if c in 'PQRSA':
        if s[i+1] == '6':
            i += 3; i = p_type(s, i) if s[i] != '@' else i + 1
            while s[i] not in '@Z': i = p_type(s, i)
            return i + 1 + (1 if s[i] == '@' and s[i+1] == 'Z' else 0)
        return p_type(s, i + 2)
    raise Bad
def sig(s):
    """-> dict(kind, member, conv, nargs) or None"""
    if not s.startswith('?') or s.startswith('?$'): return None
    try:
        i = 2 if s[1] == '?' else 1
        if s[1] == '?':
            i += 2 if s[2] == '_' else 1
        i = p_name(s, i)
        c = s[i]
        if c.isdigit(): return dict(kind='data')
        if c == 'Y': member, i = False, i + 1
        elif c in 'CDKLST' and 'A' <= c <= 'V': member, i = False, i + 2 if False else i + 1; 
        elif 'A' <= c <= 'V': member, i = True, i + 2   # access + this-quals
        else: return None
        conv = s[i]; i += 1
        if s[i] == '@': i += 1
        elif s[i] == '?': i += 2 + 1; i = p_type(s, i - 1) if False else i
        else: i = p_type(s, i)
        n = 0
        while s[i] not in '@Z':
            i = p_type(s, i); n += 1
        return dict(kind='fn', member=member, conv=conv, nargs=n)
    except (Bad, IndexError): return None

ADDR = re.compile(r'(?:fn|func|sub|loc)_([0-9a-fA-F]{8})|^([0-9a-fA-F]{8})')
MAP = os.environ.get('ROC_MAP') or os.path.normpath(os.path.join(HERE, '..', '..', '..', 'out', 'one-build', 'run', open(os.path.join(HERE, 'canonical.gate')).read().split()[1] + '.map'))  # canonical gate's map
TOYTO = re.compile(r'^\?\??[0-9A-Z_]{0,2}[A-Za-z_][A-Za-z0-9_]*@@')  # single-scope name = analog placeholder, not RBX::/boost::/std::
def collide(rows, defobjs):
    """TO defined by >=2 objs -> alias-collide.tsv; used obj from link map vs FROM's address"""
    cs = {r[3] for r in rows if r[4] != 'FROM defined by linked obj' and len(defobjs.get(r[3], ())) >= 1 and TOYTO.match(r[3])}
    used = {}
    if os.path.isfile(MAP):
        for ln in open(MAP, encoding='latin1'):
            w = ln.split()
            if len(w) >= 5 and w[1] in cs: used.setdefault(w[1], w[-1])
    out = []
    fan = collections.Counter(r[3] for r in rows if r[3] in cs)
    for c, src, f, t, why in rows:
        if t not in cs or why == 'FROM defined by linked obj' or not TOYTO.match(t): continue
        m = ADDR.search(f) or ADDR.search(src)
        fa = (m.group(1) or m.group(2)).lower() if m else '?'
        u = used.get(t) or (sorted(defobjs[t])[0] if len(defobjs[t]) == 1 else '?'); ua = (ADDR.search(u).group(1) or ADDR.search(u).group(2)).lower() if ADDR.search(u) else '?'
        v = 'UNKNOWN' if '?' in (fa, ua) else ('RIGHT' if fa == ua else 'WRONG')
        out.append((v, f, t, fa, u, str(len(defobjs[t])), ','.join(sorted(defobjs[t]))[:300], src, str(fan[t]), c))
    out.sort(key=lambda r: ({'WRONG': 0, 'UNKNOWN': 1}.get(r[0], 2), r[2]))
    with open(os.path.join(HERE, 'alias-collide.tsv'), 'w', encoding='utf-8') as o:
        o.write('verdict\tfrom\tto\tfrom_addr\tused_obj\tndefs\tdef_objs\tsrc\n')
        for r in out: o.write('\t'.join(r) + '\n')
    print('collide=%d targets=%d %s' % (len(out), len(cs), dict(collections.Counter(r[0] for r in out))))

TOY = re.compile(r'(?:^|[_@?])(?:func|sub|fn|loc)_[0-9a-fA-F]{6,8}|toy|analog|stub|placeholder|dummy', re.I)

def main():
    pairs, files = [], []
    for ln in open(RSP, encoding='utf-8', errors='replace'):
        ln = ln.strip().strip('"')
        if ln.startswith('/alternatename:'):
            f, t = ln[15:].split('=', 1); pairs.append((f, t, 'rsp'))
        elif ln and not ln.startswith('/'): files.append(ln)
    defined, undef, miss = set(), set(), 0
    defobjs = collections.defaultdict(set)
    nalias = 0
    for p in dict.fromkeys(files):
        if not p.lower().endswith('.obj') or not os.path.isfile(p):
            miss += not os.path.isfile(p); continue
        d = open(p, 'rb').read()
        de, un = coff(d); defined |= de; undef |= un
        for x in de: defobjs[x].add(os.path.basename(p))
        if p.lower().endswith('_alias.obj'):
            nalias += 1
            for m in ALT.finditer(d): pairs.append((m.group(1).decode(), m.group(2).decode(), os.path.basename(p)))
    seen, rows = set(), []
    for f, t, src in pairs:
        if (f, t) in seen: continue
        seen.add((f, t))
        if f in defined: c, why = 'dead', 'FROM defined by linked obj'
        elif f not in undef: c, why = 'dead', 'FROM never referenced'
        else:
            sf, st = sig(f), sig(t)
            if TOY.search(t): c, why = 'toy', 'TO placeholder/analog name'
            elif sf and st and sf['kind'] != st['kind']: c, why = 'abi', 'kind %s/%s' % (sf['kind'], st['kind'])
            elif sf and st and sf['kind'] == 'fn' and (sf['member'], sf['conv'], sf['nargs']) != (st['member'], st['conv'], st['nargs']):
                c, why = 'abi', 'this/conv/nargs %s/%s/%s vs %s/%s/%s' % (sf['member'], sf['conv'], sf['nargs'], st['member'], st['conv'], st['nargs'])
            else: c, why = 'ok', ('TO undefined' if t not in defined else '')
        rows.append((c, src, f, t, why))
    with open(os.path.join(HERE, 'alias-audit.tsv'), 'w', encoding='utf-8') as o:
        o.write('class\tsource\tfrom\tto\tdetail\n')
        for r in rows: o.write('\t'.join(r) + '\n')
    with open(os.path.join(HERE, 'alias-audit-removals.txt'), 'w', encoding='utf-8') as o:
        for r in rows:
            if r[0] in ('dead', 'abi'): o.write('%s\t%s=%s\n' % (r[0], r[2], r[3]))
    collide(rows, defobjs)
    cnt = collections.Counter(r[0] for r in rows)
    print('pairs=%d alias_objs=%d missing=%d | %s' % (len(rows), nalias, miss, ' '.join('%s=%d' % kv for kv in sorted(cnt.items()))))
if __name__ == '__main__': main()
