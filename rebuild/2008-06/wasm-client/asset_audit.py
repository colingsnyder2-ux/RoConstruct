"""Which assets do the staged maps ask for, and can the 2008 client show them?
usage: python asset_audit.py [dist] [out.json]     (reads only; prints counts, writes the details)"""
import collections, json, re, sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

PAGE = re.compile(rb'(?:asset/?\?(?:version=\d+&(?:amp;)?)?id=|shareddata/assets/|rbxassetid://)(\d+)', re.I)   # what index.html fetches
URL = re.compile(rb'<Content name="(\w+)">\s*<url>([^<]*)</url>')
QUOTED = re.compile(rb'(?:&quot;|["\'\[])((?:https?://|rbxasset|rbxhttp|rbxthumb)[^"\'&\]<>\s]*(?:&amp;[^"\'&\]<>\s]*)*)')


def scan(path):
    data = Path(path).read_bytes()
    ids = {x.decode() for x in PAGE.findall(data)}
    props = collections.Counter((p.decode(), u.decode('latin1').strip()) for p, u in URL.findall(data))
    quoted = collections.Counter(u.decode('latin1') for u in QUOTED.findall(data))
    return str(path), data[:8].decode('latin1'), sorted(ids), [[p, u, n] for (p, u), n in props.items()], list(quoted.items())


if __name__ == '__main__':
    dist = Path(sys.argv[1] if len(sys.argv) > 1 else 'work/wasm-client/stable-build')
    maps = sorted([*(dist / 'games').rglob('*.rbxl'), *(dist / 'maps').glob('*.rbxl')])
    with ProcessPoolExecutor(8) as ex:
        rows = list(ex.map(scan, map(str, maps), chunksize=8))
    out = Path(sys.argv[2] if len(sys.argv) > 2 else 'work/wasm-client/asset-audit/scan.json')
    out.write_text(json.dumps(rows), encoding='utf-8')
    print(len(rows), 'maps,', len({i for r in rows for i in r[2]}), 'ids; heads', collections.Counter(r[1] for r in rows).most_common(4))
    norm = lambda u: re.sub(r'\d+', 'N', u)[:90]
    forms = collections.Counter(); per = {}
    for f, _, ids, props, quoted in rows:
        for p, u, n in props:
            if u: forms[norm(u)] += n; per.setdefault(norm(u), set()).add(f)
    for k, n in forms.most_common(60): print(n, len(per[k]), k)
