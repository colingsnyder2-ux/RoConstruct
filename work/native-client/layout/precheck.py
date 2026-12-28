import os
"""precheck.py OPS.json [REGEX]: (REGEX = also recompile units whose text matches, for a changed shared header) seconds instead of a gate. Compiles the batch's texts and reports what the link would trip over:
missing = a name only a removed or rewritten unit defined, which a remaining unit still uses;
winner  = an inline whose linked copy lived in a removed or rewritten unit and whose next copy has another body that is not exact;
dup     = a plain (non-COMDAT) definition that another unit also defines;
vtable  = a vtable whose next copy points at other functions;
init    = a start-up initialiser (factory registration, descriptor) no unit has any more: bytes match, the class is never registered;
inexact = a function that was exact against the shipped client and no longer is."""
from collections import Counter
import json, re, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold


def main(p):
    ops = json.load(open(p)); C = fold.comp(); la = 'client/app/util/LinkerAliases.cpp'; norm = fold.Coff.norm
    dead = {o['path'] for o in ops if o['op'] == 'delete'} | {f for o in ops for f in ([o['from']] if o['op'] == 'move' else o.get('from') or [])}; new = {}
    texts = {o['into'] for o in ops if 'text' in o}
    for o in ops:      # a rename compiles the same text under its new name
        if o['op'] == 'move':
            if Path(o['from']).name in C.want: C.want.add(Path(o['to']).name)
            if o['to'] not in texts: new[o['to']] = C(o['to'], (fold.L / o['from']).read_text(encoding='latin-1'), C.flags(o['from']))[0]
    T = [o for o in ops if 'text' in o]
    if len(sys.argv) > 2: T += [dict(into=f, text=fold.L / f) for f in fold.units() if f not in dead | texts and f.startswith('client/') and re.search(sys.argv[2], (fold.L / f).read_text(encoding='latin-1'))]; print(len(T), 'units')
    with ThreadPoolExecutor(6) as ex:
        for o, (m, e) in zip(T, ex.map(lambda o: C(o['into'], Path(o['text']).read_text(encoding='latin-1'), o.get('flags') or C.flags(o['into'])), T)):
            if m is None: print('compile', o['into'], *[l[-200:] for l in e.splitlines() if 'error' in l][:3], sep='\n  '); return 1
            new[o['into']] = m
    gone = {fold.on(f) for f in dead | set(new)}; ids = {fold.on(f): f for f in dead | set(new)}
    rest = {f: fold.Coff(q) for f in fold.units() if f not in dead and f not in new and (q := fold.OBJ / fold.on(f)).exists()} | new
    t = (fold.L / la).read_text(encoding='latin-1').replace('\r\n', '\n') if (fold.L / la).exists() and not any(o['op']=='delete' and o['path'].endswith('LinkerAliases.cpp') for o in ops) else ''
    for o in ops:
        if o['op'] == 'subst' and la in o['files']:
            for a, b in o['pairs']: t = t.replace(a, b)
    al = dict(re.findall(r'/alternatename:([^=\s"]+)=([^"\s]+)"', t)); have = {n for m in rest.values() for n in m.defs}
    own = lambda c: {a.decode('latin-1'): b.decode('latin-1') for a, b in re.findall(rb'/alternatename:([^=\s"]+)=([^"\s\0]+)', c.b)}      # aliases a unit carries itself
    for f, m in rest.items():
        if f != la: al.update(own(m))
    olds = [fold.Coff(fold.OBJ / fold.on(f)) for f in ids.values() if (fold.OBJ / fold.on(f)).exists()]
    was = {n for c in olds for n in [*c.defs, *own(c)]} - have; bad = 0
    lost = lambda n: n in was and (n not in al or lost(al[n])) or n not in have and al.get(n) in was and lost(al[n])
    for f, m in rest.items():
        for n in {n for n, v, sec, sc in m.syms.values() if sc == 2 and sec == 0 and not v}:
            if lost(n): print('missing', n[:150], '<-', f[7:]); bad += 1
    libs = {p: p.read_text(encoding='latin-1') for p in (fold.L / 'libraries').rglob('*.c*') if p.is_file() and p.relative_to(fold.L).as_posix() not in dead}      # their objects live elsewhere: look for the names
    for n in was - set(al):
        if (b := re.search(r'(?:fn|func|sub|g)_[0-9a-f]{8}', n)):
            for p, x in libs.items():
                if re.search(b[0] + r'\b', x): print('missing', n[:150], '<- library', p.name); bad += 1
    import exact; lk = {norm(k): v[0] for k, v in exact.LINKED.items()}; fold.copies(''); pos = fold.COP[3]
    for o in ops:
        if o['op'] == 'move': pos[fold.on(o['to'])] = pos.get(fold.on(o['from']), 1 << 30)
    for o in ops:
        if o.get('before'): pos[fold.on(o['into'])] = pos[o['before']] - .5
    byobj = {fold.on(f): m for f, m in rest.items()}; lib = {}      # library units are linked beside the client's and can supply the winning copy
    for q in fold.OBJ.glob('libraries_*.obj'):
        if q.name in pos:
            for n, v in fold.ofuncs(q.name[:-4])[0].items(): lib.setdefault(norm(n), []).append((pos[q.name], q.name, v[0]))
    def coff(g):
        g = fold.on(g) if '/' in g else g
        if g not in byobj: byobj[g] = fold.Coff(fold.OBJ / g)
        return byobj[g]
    def ok(g, n): m = coff(g); r = next((x for x in m.funcs() if norm(x) == n), None); return r and n in lk and not exact.diff(m, r, int(lk[n], 16))
    got = {}
    for f, m in new.items():
        for n, v in m.funcs().items(): got.setdefault(norm(n), {})[fold.on(f)] = v[0]
    for n in {norm(x) for g in gone if (fold.OBJ / g).exists() for x in fold.Coff(fold.OBJ / g).defs}:
        c, o, h = fold.copies(n)
        if h is None or not c or o not in gone or n not in fold.LIVE: continue
        left = [x for x in c if fold.on(x[1]) not in gone] + lib.get(n, []) + [(pos.get(g, 1 << 30), g, hh) for g, hh in got.get(n, {}).items()]
        if left and min(left)[2] != h and min(left)[1] != o and not ok(min(left)[1], n): print('winner', n[:120], ':', o, '->', min(left)[1]); bad += 1
    def table(m, n): k, v = m.defs[n]; return [(va, re.sub(r'^\?\?_[EG]', '??_', m.syms[si][0])) for va, si, ty in m.rel(k)]      # a vtable: the functions it points at
    same = lambda t: (t[0], (exact.LINKED.get(t[1]) or (None,))[0] or t[1])      # two names for one shipped address are the same slot
    first = lambda d: min((pos.get(g, 1 << 30), g) for g in d)[1]; vo, vn = {}, {}
    for g in ids:
        if (fold.OBJ / g).exists():
            m = fold.Coff(fold.OBJ / g)
            for n in m.defs:
                if n.startswith('??_7'): vo.setdefault(n, {})[g] = m
    for f, m in rest.items():
        for n in m.defs:
            if n in vo: vn.setdefault(n, {})[fold.on(f)] = m
    for n, d in vo.items():
        w = first({**{g: 0 for g in vn.get(n, {})}, **d}) if n in vn else None      # who supplied it (as far as the batch can see) and who will
        if w in d and (x := first(vn[n])) and [same(t) for t in table(d[w], n)] != [same(t) for t in table(vn[n][x], n)]: print('vtable', n[:100], ':', w, '->', x, [t[1][:60] for t, u in zip(table(vn[n][x], n), table(d[w], n)) if t != u][:3]); bad += 1
    plain = lambda m: {n for n, (k, v) in m.defs.items() if not m.secs[k][5] & 0x1000}
    where = {}
    for f, m in rest.items():
        for n in m.defs: where.setdefault(n, []).append(f)
    dup = {(n, x) for f, m in new.items() for n in plain(m) for x in where[n] if x != f} | {(n, f) for f, m in rest.items() if f not in new for n in plain(m) for x in where[n] if x in new}
    def once(m):      # names in 'no duplicates' COMDATs (explicit specialisations): any second copy is LNK4006
        import struct
        b, (o, k) = m.b, struct.unpack_from('<II', m.b, 8); sel, i = {}, 0
        while i < k:
            v, sec, ty, sc, aux = struct.unpack_from('<IhHBB', b, o + 18 * i + 8)
            if sc == 3 and aux and not v and sec > 0: sel.setdefault(sec, b[o + 18 * (i + 1) + 14])
            i += 1 + aux
        return {n for n, v, sec, sc in m.syms.values() if sec > 0 and sc == 2 and sel.get(sec) == 1}
    on1 = {f: once(m) for f, m in rest.items()}
    dup |= {(n, x) for f, m in new.items() for n in on1[f] for x in where[n] if x != f} | {(n, f) for f, m in rest.items() if f not in new for n in on1[f] for x in where[n] if x in new}
    for n, f in sorted(dup): print('dup', n[:150], 'also in', f[7:]); bad += 1
    inits = lambda m: {norm(n) for n, v, sec, sc in m.syms.values() if sec > 0 and n.startswith('??__E')}
    left = set().union(*map(inits, rest.values()))
    # a descriptor that moved into a namespace only changes the qualifier, so a name is lost when fewer units define the bare name
    bare = lambda ms: Counter(n.split('@')[0] for m in ms for n in inits(m)); had, has = bare(olds), bare(new.values())
    for n in sorted(set().union(*map(inits, olds)) - left):
        if not re.search(os.environ.get('GONE') or 'OutOfLine', n) and has[n.split('@')[0]] < had[n.split('@')[0]]: print('init', n[:150]); bad += 1
    old = {fold.on(f): fold.Coff(fold.OBJ / fold.on(f)) for f in ids.values() if (fold.OBJ / fold.on(f)).exists()}
    for f, m in new.items():
        for n in m.funcs():
            a, o = exact.LINKED.get(n, (None, ''))
            if a is None or o not in old or n not in old[o].defs or n[0] in '$_': continue
            if o != fold.on(f) and (n in rest.get(ids[o], new[f]).defs and ids[o] in rest): continue      # the untouched-order owner still defines it
            if first([fold.on(x) for x in where[n]]) != fold.on(f): continue      # this copy is not the one that links
            if m.funcs()[n][0] == old[o].funcs()[n][0]: continue
            if (d := exact.diff(m, n, int(a, 16))) and not exact.diff(old[o], n, int(a, 16)): print('inexact', len(d), a, n[:120], 'in', f[7:]); bad += 1
    print('precheck:', bad, 'problems'); return bad


if __name__ == '__main__': sys.exit(bool(main(sys.argv[1])))
