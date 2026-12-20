"""unclassified_place.py: propose a folder for every client/app/unclassified unit from the classes its compiled object defines.
For each layout unit outside unclassified/, count which folder defines functions of each class (MSVC scope of defined function
symbols). An unclassified unit goes to the folder that holds the most functions of its own majority class (ties and classes
seen in fewer than 2 other units: no proposal). Writes unclassified-place.json; changes nothing."""
import collections, json, re, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE))
import coff_compare as cc  # noqa: E402
LAYOUT = ROOT / 'rebuild/2008-06/layout'
OBJ = ROOT / 'out/one-build/srcgate/compile-layout/obj'


def scope(name):
    m = re.match(r'\?(?:\?[0-9A-Z_])?([^?@][^@]*)@((?:[^@?][^@]*@)*)@', name) if not name.startswith('??$') else None
    if not m:
        return None
    parts = [p for p in m[2].split('@') if p]
    if name.startswith('??') :   # ctor/dtor/operator: first component is the class
        parts = [m[1]] + parts
    return '::'.join(reversed(parts)) or None


def classes(obj):
    try:
        syms = cc.parse(obj)['symbols'] if isinstance(cc.parse(obj), dict) else None
    except Exception:
        return collections.Counter()
    c = collections.Counter()
    sig = cc.tu_signature(cc.parse(obj))
    for s in sig['symbols']:
        if s['section'] > 0 and s['type'] == 0x20 and s['storage'] == 2:
            k = scope(s['name'])
            if k and not k.startswith(('std::', 'boost::', 'stdext::', 'ATL::', 'Define_the_symbol')) and '?$' not in k:
                c[k] += 1
    return c


def main():
    units = [p for p in LAYOUT.rglob('*') if p.suffix.lower() in ('.cpp', '.c') and p.relative_to(LAYOUT).parts[0] == 'client']
    where = collections.defaultdict(collections.Counter)
    per = {}
    for p in units:
        rel = p.relative_to(LAYOUT).as_posix()
        o = OBJ / (re.sub(r'[^\w.]', '_', rel) + '.obj')
        if not o.exists():
            continue
        c = classes(o)
        per[rel] = c
        if '/unclassified/' not in rel:
            for k, n in c.items():
                where[k][str(Path(rel).parent.as_posix())] += n
    nunits = collections.Counter(k for rel, c in per.items() for k in c)
    out = {}
    for rel, c in per.items():
        if '/unclassified/' not in rel or not c:
            continue
        score = collections.Counter()
        for k, n in c.items():
            dirs = where.get(k)
            if not dirs or nunits[k] > 12:      # unknown elsewhere, or a class spread over many units (G3D value types, reflection bases)
                continue
            tot = sum(dirs.values())
            for d, m in dirs.items():
                score[d] += n * m / tot
        if not score:
            out[rel] = {'class': c.most_common(1)[0][0], 'target': None}
            continue
        (d1, s1), *rest = score.most_common(2)
        conf = round(s1 / sum(c.values()), 2)
        out[rel] = {'class': c.most_common(1)[0][0], 'target': d1 if (not rest or s1 >= 2 * rest[0][1]) else None, 'conf': conf,
                    'alt': rest[0][0] if rest else None}
    (HERE / 'unclassified-place.json').write_text(json.dumps(out, indent=1))
    t = [v for v in out.values() if v.get('target')]
    print(len(out), 'unclassified units with classes;', len(t), 'with a target;', collections.Counter(v['target'] for v in t).most_common(15))


if __name__ == '__main__':
    main()
