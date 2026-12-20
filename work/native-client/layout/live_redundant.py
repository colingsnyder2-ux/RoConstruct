"""live_redundant.py TAG: for linked layout units, find those whose every function/data symbol the map assigns to them is
also defined (as a COMDAT or plain external) by another linked object. Dropping such a unit lets the linker take the other
copy; srcgate then proves bytes are unchanged. Writes live-redundant.json {unit: n_symbols}."""
import collections, json, re, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE))
import coff_compare as cc  # noqa: E402
from junk_names import classify  # noqa: E402
L = ROOT / 'rebuild/2008-06/layout'


def main(tag):
    G = ROOT / 'out/one-build/srcgate' / tag
    rsp = (G / 'srcgate.rsp').read_text(errors='ignore')
    objs = [x.strip('"') for x in re.findall(r'"[^"]+\.obj"|\S+\.obj', rsp)]
    defs = collections.defaultdict(set)
    for o in objs:
        try:
            for s in cc.parse(Path(o))['symbols']:
                if s['section'] > 0 and s['storage'] == 2:
                    defs[s['name']].add(Path(o).name)
        except Exception:
            pass
    mine = collections.defaultdict(set)
    for l in open(G / 'srcgate.map', errors='ignore'):
        m = re.match(r'\s*000[1-9]:[0-9a-f]{8}\s+(\S+)\s+[0-9a-f]{8}\s+.*?(\S+\.obj)\s*$', l)
        if m:
            mine[m[2]].add(m[1])
    on = {re.sub(r'[^\w.]', '_', p.relative_to(L).as_posix()) + '.obj': p.relative_to(L).as_posix() for p in L.rglob('*') if p.suffix.lower() in ('.cpp', '.c')}
    out = {}
    for o, syms in mine.items():
        if o not in on:
            continue
        if all(len(defs.get(s, ())) > 1 for s in syms):
            out[on[o]] = len(syms)
    (HERE / 'live-redundant.json').write_text(json.dumps(out, indent=1))
    junk = [u for u in out if classify(Path(u).name)]
    print(len(out), 'linked units fully covered by other objects;', len(junk), 'of them junk-named')


if __name__ == '__main__':
    main(sys.argv[1])
