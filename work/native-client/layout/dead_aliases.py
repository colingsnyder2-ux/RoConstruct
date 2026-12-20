"""dead_aliases.py TAG [--apply]: list (and with --apply delete) `#pragma comment(linker, "/alternatename:A=B")` lines in layout sources
whose A no linked object of srcgate TAG references as an undefined external. Such an alias never resolves anything."""
import re, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE))
import coff_compare as cc  # noqa: E402
L = ROOT / 'rebuild/2008-06/layout'
RX = re.compile(r'#pragma comment\(linker,\s*"/alternatename:([^=]+)=([^"]+)"\)')


def main(tag, apply):
    rsp = (ROOT / 'out/one-build/srcgate' / tag / 'srcgate.rsp').read_text(errors='ignore')
    objs = [x.strip('"') for x in re.findall(r'"[^"]+\.obj"|\S+\.obj', rsp)]
    undef = set()
    for o in objs:
        try:
            for s in cc.parse(Path(o))['symbols']:
                if s['section'] == 0 and s['storage'] == 2 and s['value'] == 0:
                    undef.add(s['name'])
        except Exception:
            pass
    tot = dead = 0
    for p in L.rglob('*.cpp'):
        raw = p.read_bytes().decode('latin-1')
        if '/alternatename:' not in raw:
            continue
        ls = raw.split('\n'); keep = []
        for l in ls:
            m = RX.search(l)
            if m:
                tot += 1
                if m[1] not in undef:
                    dead += 1
                    continue
            keep.append(l)
        if apply and len(keep) != len(ls):
            p.write_bytes('\n'.join(keep).encode('latin-1'))
    print(len(objs), 'objects;', tot, 'aliases;', dead, 'never referenced' + (' (removed)' if apply else ''))


if __name__ == '__main__':
    main(sys.argv[1], '--apply' in sys.argv)
