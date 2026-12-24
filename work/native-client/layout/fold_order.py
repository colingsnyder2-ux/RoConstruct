"""fold_order.py ADDR.json OUT_PREFIX: merge candidates from the order of functions in the shipped exe (ADDR.json: addrmap.py).

The linker lays out one object file after another, so a file's own functions sit together. A unit whose addressed
functions all lie inside the window of a larger unit belongs to that unit's file. The window is the tightest range that
holds 80% of the larger unit's functions. Writes OUT_PREFIX1.json (tightest home), OUT_PREFIX2.json (next) for fold.py try.
OUT_PREFIX3.json: two halves of one file, woven together (most of the smaller one inside the larger one's window, not all)."""
import bisect, collections, json, math, sys
from pathlib import Path
sys.path[:0] = [str(Path(__file__).resolve().parent)]
import fold


def windows(rows):
    g = collections.defaultdict(list)
    for i, (_, u) in enumerate(rows): g[u].append(i)
    w = {}
    for u, v in g.items():
        k = math.ceil(len(v) * .8)
        if len(v) >= 3: w[u] = min(((v[i + k - 1] - v[i], v[i], v[i + k - 1]) for i in range(len(v) - k + 1)))[1:]
    return g, {u: x for u, x in w.items() if x[1] - x[0] + 1 <= 3 * len(g[u])}      # a scattered unit is no evidence


def main(addr, out):
    A = json.load(open(addr)); own = {}
    for u in fold.units():
        for n, v in fold.ofuncs(u)[0].items():
            if v[1] <= 1 and v[2].startswith('.text') and n in A: own.setdefault(int(A[n][0], 16), u)
    g, w = windows(sorted(own.items())); ranks = [[], [], []]
    st = lambda x: Path(x.replace('\\', '/')).stem.casefold()      # a unit named like an original source file stays its own file
    known = {st(x) for x in json.loads((fold.HERE / 'pdb2007-sources.json').read_text())} | {st(o) for o, _, _ in json.loads(fold.PDBMODS.read_text())}
    for u, v in g.items():
        if st(u) in known: continue
        h = sorted((b - a, H) for H, (a, b) in w.items() if H != u and len(g[H]) > len(v) and a < v[0] and v[-1] < b)
        if not h and len(v) > 1:
            m = [(-sum(a < i < b for i in v), b - a, H) for H, (a, b) in w.items() if H != u and (len(g[H]), H) > (len(v), u)]
            m = min(m, default=(0, 0, ''))
            if -m[0] * 2 >= len(v): ranks[2].append({'from': u, 'class': '', 'n': len(v), 'homes': [[m[2], 'shipped order: woven with its functions']]})
        for r, (_, H) in zip(ranks, h): r.append({'from': u, 'class': '', 'n': len(v), 'homes': [[H, 'shipped order: inside its functions']]})
    for i, r in enumerate(ranks): Path('%s%d.json' % (out, i + 1)).write_text(json.dumps(r, indent=1))
    print('units with addresses %d, windows %d, candidates %s' % (len(g), len(w), [len(r) for r in ranks]))
    for r in ranks[0]: print(' ', r['from'][7:], '->', r['homes'][0][0][7:], r['n'])


if __name__ == '__main__':
    t = [(i, x) for i, x in enumerate('AABAACCDC')]; g, w = windows(t); assert w['A'] == (0, 4) and 'B' not in w
    main(*sys.argv[1:3])
