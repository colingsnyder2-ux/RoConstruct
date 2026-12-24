"""use_inl.py [--make] [--write]: template bodies the shared headers only declare live once in an .inl file beside the header, instead of
being pasted into every .cpp that needs them. --make writes the .inl files from the most common pasted body; --write replaces the pasted
copies in every client unit whose compiled functions stay identical (group by group when the whole set does not)."""
import collections, re, shutil, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold
A = r'<[^<>]*>'
GROUPS = [      # (inl file, header it completes, pattern of the member before its parameter list, note)
    ('util/Object.inl', 'util/Object.h', r'\b(?:Non)?FactoryProduct%s::(?:Creator::)?~?\w+ ?\(' % A, None),
    ('reflection/reflection.inl', 'reflection/reflection.h', r'\bDescribedCreatable%s::\w+ ?\(' % A, None),
    ('v8tree/Service.inl', 'v8tree/Service.h', r'\bServiceProvider::(?:doGetClassIndex|callDoGetClassIndex|getClassIndex|find|create) ?\(\)', 'service lookup templates'),
    ('reflection/signal.inl', 'reflection/signal.h', r'\bSignalDescImpl<[12], ?\w+>::(?:GenericSlotAdapter::)?(?:GenericSlotAdapter|operator\(\)|connectGeneric) ?\(', 'generic slot adapters for one and two arguments'),
    ('reflection/type.inl', 'reflection/type.h', r'\bValue::(?:get|genericConvert) ?\(', 'value conversion templates'),
    ('v8datamodel/GlobalSettings.inl', 'v8datamodel/GlobalSettings.h', r'\bGlobalSettingsItem%s::~?\w+ ?\(' % A, 'settings singleton templates'),
]
INCDIR = fold.L / 'client/app/include'; STAGE = fold.SG / 'layout-stage/overlay'


def pasted(ls):
    for a, z, b in fold.blocks(ls):
        if '{' not in b or not b.startswith('template') or re.match(r'template ?< ?>', b): continue
        for g, (_, _, pat, _) in enumerate(GROUPS):
            if re.search(pat, b.split('{')[0]): yield a, z, g, b; break


def norm(t):
    m = re.match(r'template ?<([^>]*)>', t); n = t
    for i, p in enumerate(x.split()[-1].lstrip('*') for x in m[1].split(',') if x.split()): n = re.sub(r'\b%s\b' % re.escape(p), 'T%d' % i, n)
    return re.sub(r'\s+', '', re.sub(r'\b(typename|class) T', 'class T', n)).replace('==NULL', '==0').replace('RBX::', '')


def make():
    V = [collections.OrderedDict() for _ in GROUPS]
    for u in fold.units():
        ls = (fold.L / u).read_text(encoding='latin-1').replace('\r\n', '\n').split('\n')
        for a, z, g, b in pasted(ls):
            k = norm(b.split('{')[0]).replace(':T1()', ''); k = k.split(')const')[0] if 'const' in k else k
            V[g].setdefault(k, collections.defaultdict(list))[norm(b)].append('\n'.join(ls[a:z + 1]))
    for g, (inl, h, _, note) in enumerate(GROUPS):
        if not note or not V[g]: continue
        ns = 'Reflection' if inl.startswith('reflection/') else ''; o = ['// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)', '#pragma once', '#include "%s"' % h]
        if inl == 'v8tree/Service.inl': o += ['#include "util/Object.h"', '#include <boost/thread/once.hpp>']
        if inl.endswith('GlobalSettings.inl'): o += ['#include <G3D/format.h>', '#include <stdexcept>']
        if inl.endswith('type.inl'): o += ['#include <G3D/format.h>', '#include <stdexcept>']
        o += ['', '// INFERRED: %s that %s declares; the binary holds one copy per instantiation. The file name is inferred.' % (note, h), 'namespace RBX', '{'] + (['namespace Reflection', '{'] if ns else [])
        order = {'doGetClassIndex': 0, 'callDoGetClassIndex': 1, 'getClassIndex': 2, 'find': 3, 'create': 4}
        for k, c in sorted(V[g].items(), key=lambda kv: min((v for n, v in order.items() if '::' + n + '(' in kv[0]), default=9)):
            t = max(c.values(), key=len); o += [re.sub(r'^\s*//.*\n', '', t[0]), '']
        p = INCDIR / inl; p.parent.mkdir(parents=True, exist_ok=True); p.write_text('\n'.join(o + ['}'] * (2 if ns else 1)) + '\n', encoding='latin-1', newline='\n'); print(inl, len(V[g]), 'bodies')
        import subprocess, tidy
        r = subprocess.run([tidy.CF, '--style=' + tidy.STYLE, '--assume-filename=x.cpp'], input=p.read_bytes(), capture_output=True); p.write_bytes(r.stdout.replace(b'\r\n', b'\n'))


def rewrite(t, groups):
    ls = t.replace('\r\n', '\n').split('\n'); drop = set(); used = []; n = 0
    for a, z, g, b in pasted(ls):
        if g not in groups: continue
        n += 1; used.append(g); k = a
        while k and re.match(r'\s*//', ls[k - 1]) and 'native-flags' not in ls[k - 1] and re.search(r'template|declare|header|\.h\b|definition|instantiat', ls[k - 1], re.I): k -= 1
        drop.update(range(k, z + 1))
    if not n: return None, 0
    if 1 in used and 0 in used: used = [g for g in used if g]
    have = {fold.key(l) for l in ls if fold.INC.match(l)}
    inc = [l for l in ('#include "%s"' % GROUPS[g][0] for g in sorted(set(used))) if fold.key(l) not in have]; at = fold.leading('\n'.join(ls)).count('\n')
    r = '\n'.join([l for i, l in enumerate(ls[:at]) if i not in drop] + inc + [l for i, l in enumerate(ls[at:], at) if i not in drop]); q = ''
    while q != r: q = r; r = re.sub(r'(?m)^[ \t]*namespace(?: \w+)?\s*\{\s*\}[ \t]*\n', '', r)
    r = re.sub(r'\n{3,}', '\n\n', r)
    return (r.replace('\n', '\r\n') if '\r\n' in t else r), n


def work(u):
    t = (fold.L / u).read_bytes().decode('latin-1'); ls = t.replace('\r\n', '\n').split('\n'); gs = sorted({g for _, _, g, _ in pasted(ls)}); tot = len(list(pasted(ls))); done = 0; best = None; why = ''; C = fold.comp()
    for s in [gs] + ([[g] for g in gs] if len(gs) > 1 else []):
        r, n = rewrite(best or t, s)
        if not n: continue
        m, e = C(u, r, C.flags(u)); b = None if m is None else fold.differs(m, [fold.ofuncs(u)[0]])[0]
        if b == []:
            best = r; done += n
            if s == gs: break
        elif not why: why = 'compile ' + e.split('error ')[-1][:110] if m is None else 'bytes %d %s' % (len(b), b[0][:60])
    return u, done, tot - done, best, why


if __name__ == '__main__':
    if '--make' in sys.argv: make()
    for inl, *_ in GROUPS:
        if (INCDIR / inl).exists(): (STAGE / inl).parent.mkdir(parents=True, exist_ok=True); shutil.copy(INCDIR / inl, STAGE / inl)
    from concurrent.futures import ProcessPoolExecutor
    import ctypes; ctypes.windll.kernel32.SetPriorityClass(ctypes.c_void_p(-1), 0x40); c = collections.Counter()
    us = [u for u in fold.units() if list(pasted((fold.L / u).read_text(encoding='latin-1').replace('\r\n', '\n').split('\n')))]
    with ProcessPoolExecutor(18) as ex:
        list(ex.map(fold.ofuncs, list(fold.units()), chunksize=40))
        for u, d, l, r, why in ex.map(work, us):
            c['removed'] += d; c['left'] += l; c['files changed'] += bool(r)
            if r and '--write' in sys.argv: (fold.L / u).write_bytes(r.encode('latin-1'))
            if why and l: print(u[7:], l, why)
    print(dict(c))
