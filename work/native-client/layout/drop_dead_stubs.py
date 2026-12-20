"""drop_dead_stubs.py SRCGATE_TAG [--dry]: remove placeholder functions (`// INFERRED: ...sub_XXXXXXXX (placeholder name ...`)
the srcgate map does not contain (dropped by /OPT:REF, so not in the exe). Removes the comment, any lines between it and the
definition (includes, `namespace X {`), the brace-matched body, and the closing braces of namespaces the region opened."""
import re, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
L = ROOT / 'rebuild/2008-06/layout'


def main(tag, dry):
    live = set(re.findall(r'sub_([0-9a-f]{8})@', (ROOT / 'out/one-build/srcgate' / tag / 'srcgate.map').read_text(errors='ignore')))
    n = 0
    for f in sorted(L.glob('client/**/*.cpp')):
        raw = f.read_bytes().decode('latin-1')
        if 'placeholder name' not in raw:
            continue
        ls = raw.split('\n')
        i, changed = 0, False
        while i < len(ls):
            m = re.match(r'\s*// INFERRED: [\w:]*sub_([0-9a-f]{8}) \(placeholder name', ls[i])
            if not m or m[1] in live:
                i += 1; continue
            a = m[1]
            j = next((k for k in range(i + 1, min(i + 40, len(ls))) if re.search(r'\bsub_%s\s*\(' % a, ls[k]) and not ls[k].rstrip().endswith(';')), None)
            if j is None:
                i += 1; continue
            depth, k, seen = 0, j, False
            while k < len(ls):
                depth += ls[k].count('{') - ls[k].count('}')
                seen = seen or '{' in ls[k]
                if seen and depth <= 0:
                    break
                k += 1
            opened = sum(1 for x in ls[i:j] if re.match(r'\s*namespace\s+\w+\s*$|\s*namespace\s+\w+\s*\{\s*$', x))
            opened -= sum(1 for x in ls[i:j] if x.strip() == '}')
            e = k + 1
            while opened > 0 and e < len(ls):
                if ls[e].strip() == '':
                    e += 1; continue
                if ls[e].strip().startswith('}'):
                    opened -= 1; e += 1; continue
                break
            if opened > 0:
                i += 1; continue
            del ls[i:e]
            n += 1; changed = True
        if changed and not dry:
            f.write_bytes('\n'.join(ls).encode('latin-1'))
    print(n, 'dead placeholder stubs removed' + (' (dry)' if dry else ''))


if __name__ == '__main__':
    main(sys.argv[1], '--dry' in sys.argv)
