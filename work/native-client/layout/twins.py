"""twins.py TAG OUT.json: the link folds identical functions (/OPT:ICF), so names of different units at one address are the same code
with the same callees. A unit whose own functions all share their address with another unit adds nothing: its linker aliases can point
at the other name and the file can go."""
import collections, json, re, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold


def main(tag, out):
    at, addr = collections.defaultdict(list), {}
    for l in open(fold.ROOT / ('out/one-build/run/srcgate-%s.map' % tag), errors='ignore'):
        m = re.match(r'\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+f\s*i?\s*(\S*)', l)
        if m: at[m[2]].append((m[1], m[3])); addr[m[1], m[3]] = m[2]
    res = {}
    for u in fold.units():
        o = fold.on(u); own = [n for n, v in fold.ofuncs(u)[0].items() if v[1] <= 1 and (n, o) in addr]; every = [n for n, v in fold.ofuncs(u)[0].items() if v[1] <= 1]
        if not own: continue
        tw = {n: [x for x in at[addr[n, o]] if x[1] != o and x[1].endswith('.obj')][:5] for n in own}
        if any(tw.values()): res[u] = {'all': all(tw.values()), 'own': len(every), 'live': len(own), 'twins': tw}
    Path(out).write_text(json.dumps(res, indent=1)); print('%d units share code, %d completely' % (len(res), sum(v['all'] for v in res.values())))


main(*sys.argv[1:3])
