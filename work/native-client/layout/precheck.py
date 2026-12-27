"""precheck.py OPS.json: seconds instead of a gate. Compiles the batch's texts and reports what the link would trip over:
missing = a name only a removed or rewritten unit defined, which a remaining unit still uses;
winner  = an inline whose linked copy lived in a removed or rewritten unit and whose next copy has another body."""
import json, re, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold


def main(p):
    ops = json.load(open(p)); C = fold.comp(); la = 'client/app/util/LinkerAliases.cpp'; norm = fold.Coff.norm
    dead = {o['path'] for o in ops if o['op'] == 'delete'} | {f for o in ops for f in ([o['from']] if o['op'] == 'move' else o.get('from') or [])}; new = {}
    T = [o for o in ops if 'text' in o]
    with ThreadPoolExecutor(6) as ex:
        for o, (m, e) in zip(T, ex.map(lambda o: C(o['into'], Path(o['text']).read_text(encoding='latin-1'), o.get('flags') or C.flags(o['into'])), T)):
            if m is None: print('compile', o['into'], *[l[-200:] for l in e.splitlines() if 'error' in l][:3], sep='\n  '); return 1
            new[o['into']] = m
    gone = {fold.on(f) for f in dead | set(new)}; ids = {fold.on(f): f for f in dead | set(new)}
    rest = {f: fold.Coff(q) for f in fold.units() if f not in dead and f not in new and (q := fold.OBJ / fold.on(f)).exists()} | new
    t = (fold.L / la).read_text(encoding='latin-1').replace('\r\n', '\n')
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
    libs = {p: p.read_text(encoding='latin-1') for p in (fold.L / 'libraries').rglob('*.c*') if p.is_file()}      # their objects live elsewhere: look for the names
    for n in was - set(al):
        if (b := re.search(r'(?:fn|func|sub|g)_[0-9a-f]{8}', n)):
            for p, x in libs.items():
                if re.search(b[0] + r'\b', x): print('missing', n[:150], '<- library', p.name); bad += 1
    got = {}
    for f, m in new.items():
        for n, v in m.funcs().items(): got.setdefault(norm(n), {})[fold.on(f)] = v[0]
    fold.copies(''); pos = fold.COP[3]
    for n in {norm(x) for g in gone if (fold.OBJ / g).exists() for x in fold.Coff(fold.OBJ / g).defs}:
        c, o, h = fold.copies(n)
        if h is None or not c or o not in gone or n not in fold.LIVE: continue
        left = [x for x in c if fold.on(x[1]) not in gone] + [(pos.get(g, 1 << 30), g, hh) for g, hh in got.get(n, {}).items()]
        if left and min(left)[2] != h and min(left)[1] != o: print('winner', n[:120], ':', o, '->', min(left)[1]); bad += 1
    print('precheck:', bad, 'problems'); return bad


if __name__ == '__main__': sys.exit(bool(main(sys.argv[1])))
