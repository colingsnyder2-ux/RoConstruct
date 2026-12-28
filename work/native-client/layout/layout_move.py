"""layout_move.py OLD NEW [OLD NEW ...] [--dry]: move layout units (paths relative to rebuild/2008-06/layout) and keep in step:
banner name + Path lines, evidence.json key, srcgate-order.txt / srcgate-exclude.txt object names, srcgate-pch.txt file names (exact and 'name.cpp.' prefixes).
Refuses when NEW exists. The object changes name only; content is untouched apart from the comment banner."""
import json, re, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
L = ROOT / 'rebuild/2008-06/layout'
LK = ROOT / 'work/native-client/link'
K = 'rebuild/2008-06/layout/'


def on(rel):
    return re.sub(r'[^\w.]', '_', rel) + '.obj'


def main(args):
    dry = '--dry' in args
    args = [a for a in args if a != '--dry']
    pairs = list(zip(args[::2], args[1::2]))
    ev = json.loads((L / 'evidence.json').read_text(encoding='utf-8'))
    lists = {n: (LK / n).read_text().splitlines() for n in ('srcgate-order.txt', 'srcgate-exclude.txt')}
    pch = (LK / 'srcgate-pch.txt').read_text().split()   # unit FILE names built with a precompiled header: follow renames
    for a, b in pairs:
        pa, pb = L / a, L / b
        if not pa.exists() or pb.exists():
            print('skip', a, '->', b, '(missing source or target exists)'); continue
        raw = pa.read_bytes().decode('latin-1')
        lines = raw.split('\n')
        if lines and lines[0].startswith('// ===='):
            cr = '\r' if lines[1].endswith('\r') else ''
            lines[1] = '// ' + pb.name + cr
            for i in range(2, min(15, len(lines))):
                if lines[i].startswith('//   Path    :'):
                    lines[i] = '//   Path    : ' + K + b + ('\r' if lines[i].endswith('\r') else '')
        if lines and lines[0].strip() == '// ' + pa.name:
            lines[0] = lines[0].replace(pa.name, pb.name)
        if K + a in ev:
            ev[K + b] = ev.pop(K + a)
        oa, ob = on(a), on(b)
        for n, ls in lists.items():
            lists[n] = [ob if x == oa else (ob[:-3] if x == oa[:-3] else x) for x in ls]
        pch = [pb.name if x == pa.name else x for x in pch]
        print('move', a, '->', b)
        if not dry:
            pb.parent.mkdir(parents=True, exist_ok=True)
            pb.write_bytes('\n'.join(lines).encode('latin-1'))
            pa.unlink()
    if not dry:
        (L / 'evidence.json').write_text(json.dumps(ev, indent=1), encoding='utf-8', newline='\r\n')
        for n, ls in lists.items():
            (LK / n).write_text('\n'.join(ls) + '\n')
        (LK / 'srcgate-pch.txt').write_text('\n'.join(pch) + '\n')


if __name__ == '__main__':
    main(sys.argv[1:])
