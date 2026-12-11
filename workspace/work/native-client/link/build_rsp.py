"""canonical.rsp + fresh objs (in place) + pending swaps/aliases + extra objs -> OUT.in.rsp
python build_rsp.py OUT [extra.obj ...]"""
import pathlib, sys
R = pathlib.Path(r'C:\Users\colin\RoConstruct')
H = R / 'work/native-client/link'
NS = R / 'out/one-build/native-sources'
ls = (H / 'canonical.rsp').read_text().splitlines()
import os
fresh = {p.stem.lower(): p for p in (R / 'out/one-build/fresh').glob('*.obj')}
if os.environ.get('FRESH_ONLY'):
    keep = set(open(os.environ['FRESH_ONLY']).read().lower().split())
    fresh = {k: v for k, v in fresh.items() if k in keep}
swaps = {}
pf = H / 'pending-swaps.txt'
if pf.exists():
    for l in pf.read_text().splitlines():
        if '=' in l:
            a, b = l.split('=', 1); swaps[a.strip().lower()] = NS / b.strip()
n = s = 0
for i, l in enumerate(ls):
    p = l.strip().strip('"')
    if not p.lower().endswith('.obj'):
        continue
    for k, v in swaps.items():
        if p.lower().endswith(k):
            ls[i] = '"%s"' % v; s += 1; break
    else:
        if 'native-sources' in p.lower():
            continue
        st = pathlib.Path(p).stem.lower().replace('optin_', '').replace('fresh_', '')
        if st in fresh:
            ls[i] = '"%s"' % fresh[st]; n += 1
i = next(i for i, l in enumerate(ls) if 'IPipelined2008.obj' in l) + 1
extra = ['"%s"' % (NS / e) for e in sys.argv[2:]]
pa = H / 'pending-aliases.txt'
if pa.exists():
    extra += [l for l in pa.read_text().splitlines() if l.strip()]
ls[i:i] = extra
pathlib.Path(sys.argv[1]).write_text('\n'.join(ls) + '\n')
print('fresh', n, 'swaps', s, 'extra', len(extra))
