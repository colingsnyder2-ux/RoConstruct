"""promote_variants.py [VARIANT...]: could a variant header replace the main one? For every unit that reads the main header
(and not the variant), compile it with the variant in front; report how many units change or fail. 0 = promote."""
import collections, json, re, sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold, drop_variants
FULL = ('part-embedded',)      # worth a complete list: the 2008 Primitive layout
NH = fold.ROOT / 'rebuild/2008-06/native-headers'


def deps():
    e = json.loads((fold.ROOT / 'out/one-build/srcgate/compile-layout/cache.json').read_text()); t = [str(x[0] if isinstance(x, list) else x).replace('\\', '/').casefold() for x in e['t']]
    return {u: {t[i] for i in v.get('deps_ids') or ()} for u, v in e['e'].items()}


def one(it):
    u, v = it; C = fold.comp(); t = (fold.L / u).read_bytes().decode('latin-1'); m, e = C(u, t, '/I{headers}/variants/%s ' % v + C.flags(u))
    if not m: return u, v, 'fails: ' + (e.split('error ')[-1][:110] if e else '?')
    return u, v, '' if drop_variants.same(m, fold.ofuncs(u)[0]) else 'changes %d' % len(fold.differs(m, [fold.ofuncs(u)[0]])[0])


if __name__ == '__main__':
    D = deps(); U = set(fold.units()); jobs = []
    for v in sys.argv[1:] or sorted(d.name for d in (NH / 'variants').iterdir() if d.is_dir()):
        own = [f.relative_to(NH / 'variants' / v).as_posix() for f in (NH / 'variants' / v).rglob('*.*') if f.is_file()]; base = {('native-headers/' + o).casefold() for o in own if (NH / o).exists()}
        if not base or len(base) < len(own): print('%-32s adds a header the main tree lacks (%s)' % (v, own[:2])); continue
        us = [u for u in U if any(d.endswith(tuple(base)) for d in D.get(u, ()))]
        jobs.append((v, sorted(us, key=lambda u: __import__('zlib').crc32(u.encode()))))      # stable shuffle
    with ProcessPoolExecutor(12, max_tasks_per_child=40) as ex:
        for v, us in sorted(jobs, key=lambda j: len(j[1])):
            b = []; n = 0
            for i in range(0, len(us), 24):
                for u, _, x in ex.map(one, [(u, v) for u in us[i:i + 24]]): n += 1; b += [(x, u[7:])] if x else []
                if len(b) > 6 and v not in FULL: break
            print('%-28s %d/%d of %d units affected %s' % (v, len(b), n, len(us), b if v in FULL else b[:3]), flush=True)
