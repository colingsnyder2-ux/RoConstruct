"""unihdr.py OUT.json: which private header variants can replace the shared native-headers copy? For each variant header with a shared
counterpart, compile every client unit that includes the shared one against the variant instead and compare functions.
OUT.json: [{variant, header, users, dependents, failed: [...]}]; failed == [] means the variant can become the shared header."""
import collections, json, os, re, sys, tempfile, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold
H = fold.ROOT / 'rebuild/2008-06/native-headers'


def deps():
    d = json.loads((fold.SG / 'compile-layout/cache.json').read_text()); t = d['t']; out = collections.defaultdict(set); h = str(H).replace('\\', '/').casefold() + '/'
    ids = {i: p.replace('\\', '/').casefold()[len(h):] for i, (p, _) in enumerate(t) if p.replace('\\', '/').casefold().startswith(h)}
    for u, e in d['e'].items():
        for i in e.get('deps_ids', []) if isinstance(e, dict) else []:
            if i in ids: out[ids[i]].add(u)
    return out


def test(it):
    u, inc = it; C = fold.comp(); m, e = C(u, (fold.L / u).read_bytes().decode('latin-1'), '/I%s ' % inc + C.flags(u))
    if m is None: return u, 'compile ' + e.split('error ')[-1][:110]
    b = fold.differs(m, [fold.ofuncs(u)[0]])[0]
    return u, ('bytes %d %s' % (len(b), b[0][:70])) if b else ''


def main():
    from concurrent.futures import ProcessPoolExecutor
    D = deps(); us = set(fold.units()); ev = json.loads((fold.L / 'evidence.json').read_text(encoding='utf-8')); use = collections.Counter(); rows = []; t0 = time.time()
    for u in us:
        s = (((ev.get(fold.EV + u) or {}).get('build') or {}).get('flags') or '') + ' ' + ' '.join(re.findall(r'(?m)^// native-flags: (.*)', (fold.L / u).read_text(encoding='latin-1')))
        for x in set(re.findall(r'/I\{headers\}/(?!\.\.)([\w\-/]+)', s)): use[x] += 1
    tmp = Path(tempfile.mkdtemp(prefix='unihdr_')); jobs = []
    for v in sorted(use):
        for f in sorted((H / v).rglob('*')) if (H / v).is_dir() else []:
            rel = f.relative_to(H / v).as_posix()
            if not f.is_file() or not (H / rel).exists(): continue
            d = tmp / str(len(rows)); (d / rel).parent.mkdir(parents=True); (d / rel).write_bytes(f.read_bytes())
            dep = sorted(D.get(rel.casefold(), set()) & us); rows.append({'variant': v, 'header': rel, 'users': use[v], 'dependents': len(dep), 'failed': []})
            jobs += [(len(rows) - 1, u, str(d)) for u in dep]
    import random
    random.seed(1); by = collections.defaultdict(list)
    for j in jobs: by[j[0]].append(j)
    first = [j for i, js in by.items() for j in random.sample(js, min(12, len(js)))]; print(len(rows), 'variant headers;', len(first), 'sample compiles', flush=True)
    with ProcessPoolExecutor(18) as ex:
        list(ex.map(fold.ofuncs, list(us), chunksize=40))
        for (i, u, _), (_, why) in zip(first, ex.map(test, [(u, d) for _, u, d in first], chunksize=2)):
            if why: rows[i]['failed'].append([u, why])
        s = {(i, u) for i, u, _ in first}; rest = [j for j in jobs if not rows[j[0]]['failed'] and j[:2] not in s]
        for i, r in enumerate(rows): r['sampled'] = bool(r['failed'])
        print(sum(not r['failed'] for r in rows), 'variants survive the sample;', len(rest), 'compiles left; %ds' % (time.time() - t0), flush=True)
        Path(sys.argv[1]).write_text(json.dumps(rows, indent=1))
        for (i, u, _), (_, why) in zip(rest, ex.map(test, [(u, d) for _, u, d in rest], chunksize=2)):
            if why: rows[i]['failed'].append([u, why])
    Path(sys.argv[1]).write_text(json.dumps(rows, indent=1)); print(sum(not r['failed'] for r in rows), 'variants can become the shared header; %ds' % (time.time() - t0))


if sys.platform == 'win32' and __name__ == '__main__':
    import ctypes; ctypes.windll.kernel32.SetPriorityClass(ctypes.c_void_p(-1), 0x40)
if __name__ == '__main__': main()
