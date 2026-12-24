"""drop_variants.py OUT.json: find build flags that no longer matter. Every /I{headers}/variants/... (and engine-world) a unit
carries is dropped in turn; it stays dropped when the object keeps every function byte for byte. Fewer private include
folders means more units share one set of flags and can merge. OUT.json: {unit: new flags}."""
import json, re, sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold
RX = r'/I\{headers\}/(?:variants/\S+|engine-world)'


def same(m, own): 
    g = m.funcs(); return all(n in g and g[n][0] == v[0] for n, v in own.items()) and set(g) == set(own)


def one(u):
    C = fold.comp(); f = f0 = C.flags(u); t = (fold.L / u).read_bytes().decode('latin-1'); own = fold.ofuncs(u)[0]; gone = []
    for x in re.findall(RX, f0):
        g = re.sub(r' ?' + re.escape(x) + r'(?=\s|$)', '', f, count=1).strip(); m, e = C(u, t, g)
        if m and same(m, own): f = g; gone.append(x.rsplit('/', 1)[1])
    return u, f if gone else None, gone


if __name__ == '__main__':
    C = fold.comp(); us = [u for u in fold.units() if re.search(RX, C.flags(u))]; out = {}
    with ProcessPoolExecutor(14) as ex:
        for u, f, g in ex.map(one, us):
            if f: out[u] = f; print(u[7:], g, flush=True)
    Path(sys.argv[1]).write_text(json.dumps(out, indent=1)); print('%d of %d units need fewer include folders' % (len(out), len(us)))
