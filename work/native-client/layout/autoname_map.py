"""autoname_map.py TAG [--apply]: rename junk-named layout units (junk_names.py rules) after the functions their object
contributes to the srcgate TAG link (srcgate.map). Out-of-line functions ('f', not 'f i') rank first, then COMDAT ones.
Name = Class_method for one function, Class_methodA_methodB for two, Class + 'Methods' for more of one class; free
functions use their own name; std/boost template internals give <Template><method> (e.g. TreeBuynode). Units with only
unnamed (fn_/sub_/compiler) symbols are left. Collisions get _2, _3. Writes autoname-map.json; --apply runs the moves."""
import collections, json, re, subprocess, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE))
from junk_names import classify, L  # noqa: E402
SPECIAL = {'0': 'ctor', '1': 'dtor', '_G': 'dtor', '_E': 'dtor', '4': 'assign', '8': 'eq', '9': 'ne', 'A': 'index', 'R': 'call',
           'M': 'lt', 'H': 'add', 'Y': 'addAssign', 'E': 'inc', 'D': 'deref', 'C': 'arrow', 'B': 'conv'}
UNNAMED = re.compile(r'^(fn|func|sub|dat|g|Local|roc|AutoRecover|Inferred|Thunk)_|^[0-9a-f]{8}$', re.I)
NS = {'RBX', 'G3D', 'std', 'stdext', 'boost', 'Ogre', 'Reflection', 'Network', 'Lua', 'HUMAN', 'Security', 'Soundscape', 'ATL', 'detail', 'signals', 'Gui', 'ViewNew', 'Profiling', 'Http', 'Math', 'Geometry', 'Aux', 'Kernel', 'Graphics', 'DataStructures', 'RakNet'}
STD = ('std', 'stdext', 'boost', 'ATL', 'G3D', 'Ogre')


def comp(tok):
    """name of one mangled component: plain, or ?$Tmpl@ -> Tmpl"""
    return tok[2:] if tok.startswith('?$') else tok


def parse(name):
    """(scope list outer..inner, function) or None"""
    if not name.startswith('?') or name.startswith(('??_C', '??_R', '??_7', '??_8', '??_E', '??__', '?$S', '??_B')):
        m = re.match(r'^_([A-Za-z]\w+)$', name)
        return ([], m[1]) if m else None
    m = re.match(r'^\?\?(_[A-Z]|[0-9A-Z])', name)
    if m:
        fn = SPECIAL.get(m[1]); rest = '@' + name[2 + len(m[1]):]
    else:
        m2 = re.match(r'^\?(\?\$)?([A-Za-z_]\w*)@', name)
        if not m2:
            return None
        fn = m2[2]; rest = name[len(m2[0]) - 1:]
        if m2[1]:   # function template ??$f@...: skip its args
            return None
    if fn is None:
        return None
    parts = []
    for tok in re.finditer(r'@(\?\$)?([A-Za-z_]\w*)', rest):
        if tok.start() and rest[tok.start() - 1] == '@':
            break
        if tok[1]:   # template class: name it after its first class-type argument, then stop
            a = re.match(r'(?:P[AB])?[VU]([A-Za-z_]\w*)@', rest[tok.end() + 1:])
            parts.append(tok[2] + (a[1] if a else ''))
            break
        parts.append(tok[2])
    if m:   # ctor/dtor/operator: the next name is the class
        pass
    return (list(reversed(parts)), fn)


def name_for(syms):
    good = []
    for s, own in syms:
        r = parse(s)
        if not r or UNNAMED.search(r[1]) or any(UNNAMED.search(p) for p in r[0]):
            continue
        good.append((r, own))
    if not good:
        return None
    pick = [g for g in good if g[1]] or good
    cls = collections.Counter('::'.join(r[0]) for r, _ in pick)
    c, _ = cls.most_common(1)[0]
    fns = list(dict.fromkeys(r[1] for r, _ in pick if '::'.join(r[0]) == c))
    sc = c.split('::') if c else []
    short = sc[-1] if sc else ''
    if short in ('Creator', 'holder', 'Item', 'Impl', 'Node') and len(sc) > 1:
        short = sc[-2] + short
    if short in NS:
        short = ''
    if short and len(short) <= 2:
        return None
    if short and c.split('::')[0] in ('std', 'stdext') or short.startswith('_'):
        short = short.lstrip('_').capitalize()
    if not short:
        stem = fns[0]
    elif len(fns) == 1:
        stem = short + '_' + fns[0]
    elif len(fns) == 2:
        stem = short + '_' + fns[0] + '_' + fns[1]
    else:
        stem = short + 'Methods'
    stem = re.sub(r'\W', '_', stem).strip('_')[:70]
    return stem if len(stem) >= 5 and not re.match(r'^(ctor|dtor|f|get|set|assign)(_|$)', stem) else None


def real_names():
    """fn_/sub_ symbol -> real mangled name, from /alternatename:REAL=PLACEHOLDER pragmas in the layout"""
    rn = {}
    for p in L.rglob('*.cpp'):
        t = p.read_bytes().decode('latin-1')
        if '/alternatename:' in t:
            for a, b in re.findall(r'/alternatename:([^=\s"]+)=([^"\s]+)"', t):
                if a.startswith('?') and UNNAMED.search(b.lstrip('?_@').split('@')[0]):
                    rn.setdefault(b, a)
    return rn


def main(tag, apply):
    rn = real_names()
    by = collections.defaultdict(list)
    for l in open(ROOT / 'out/one-build/srcgate' / tag / 'srcgate.map', errors='ignore'):
        m = re.match(r'\s*0001:[0-9a-f]{8}\s+(\S+)\s+[0-9a-f]{8}\s+f\s+(i\s+)?(\S+\.obj)\s*$', l)
        if m:
            by[m[3]].append((rn.get(m[1], m[1]), not m[2]))
    out, taken = {}, set()
    for p in sorted(L.rglob('*')):
        if p.suffix.lower() not in ('.cpp', '.c') or p.relative_to(L).parts[0] != 'client' or not classify(p.name):
            continue
        rel = p.relative_to(L).as_posix()
        stem = name_for(by.get(re.sub(r'[^\w.]', '_', rel) + '.obj', []))
        if not stem or classify(stem + p.suffix):
            continue
        new = p.parent / (stem + p.suffix); i = 2
        while new.exists() or new.relative_to(L).as_posix() in taken:
            new = p.parent / ('%s_%d%s' % (stem, i, p.suffix)); i += 1
        nr = new.relative_to(L).as_posix(); taken.add(nr); out[rel] = nr
    (HERE / 'autoname-map.json').write_text(json.dumps(out, indent=1))
    print(len(out), 'renames proposed')
    if apply and out:
        args = [x for kv in out.items() for x in kv]
        subprocess.run([sys.executable, str(HERE / 'layout_move.py')] + args, check=True, stdout=subprocess.DEVNULL)


if __name__ == '__main__':
    main(sys.argv[1], '--apply' in sys.argv)
