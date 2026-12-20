"""layout_autoname.py: propose readable names for layout units named by address or tool (func_XXXXXXXX, AutoRecover_, AddrRange_,
Inferred_, OneBuild..., Thunk_, Native_, bare hex). The name comes from the external functions the unit's compiled object defines:
one class -> Class_method (single function) or Class_firstMethod (several); free functions -> the function name. Units whose
functions are only templates/compiler names keep their name. Writes autoname.json (pairs for layout_move.py); changes nothing."""
import collections, json, re, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE))
import coff_compare as cc  # noqa: E402
LAYOUT = ROOT / 'rebuild/2008-06/layout'
OBJ = ROOT / 'out/one-build/srcgate/compile-layout/obj'
JUNK = re.compile(r'^(func_|fn_|_fn_|Fn_|AutoRecover_|AddrRange_|Inferred_|OneBuild|Thunk_|Native_|RocLib_|[0-9a-f]{8}\.c)', re.I)
SPECIAL = {'0': 'ctor', '1': 'dtor', '_G': 'dtor', '_E': 'dtor', '4': 'assign'}


def parse(name):
    """(class or None, function) of an MSVC-decorated function name; None for templates/operators/compiler names."""
    if name.startswith('??$') or not name.startswith('?'):
        return (None, name.lstrip('_')) if re.match(r'^_[A-Za-z]\w*$', name) else None
    m = re.match(r'^\?\?(_[A-Z]|[0-9])([^@?]+)@((?:[^@?]+@)*)@', name)
    if m:
        if m[1] not in SPECIAL:
            return None
        return '::'.join(reversed([m[2]] + [p for p in m[3].split('@') if p])), SPECIAL[m[1]]
    m = re.match(r'^\?([A-Za-z_]\w*)@((?:[A-Za-z_]\w*@)*)@', name)
    if not m:
        return None
    parts = [p for p in m[2].split('@') if p]
    return ('::'.join(reversed(parts)) if parts else None), m[1]


def main():
    out, n = {}, 0
    freq = collections.Counter()    # a function defined by 3+ objects is a header inline / template instance, not the unit's own code
    for o in OBJ.glob('client_*.obj'):
        try:
            freq.update({x['name'] for x in cc.parse(o)['symbols'] if x['section'] > 0 and x['type'] == 0x20 and x['storage'] == 2})
        except Exception:
            pass
    for p in sorted(LAYOUT.rglob('*.cpp')):
        rel = p.relative_to(LAYOUT).as_posix()
        if not rel.startswith('client/') or not JUNK.match(p.name):
            continue
        o = OBJ / (re.sub(r'[^\w.]', '_', rel) + '.obj')
        if not o.exists():
            continue
        n += 1
        fn = []
        sig = cc.parse(o)
        for s in sig['symbols']:   # out-of-line definitions only: header inlines and template instances sit in COMDAT sections
            if s['section'] > 0 and s['type'] == 0x20 and s['storage'] == 2 and freq[s['name']] < 3:
                r = parse(s['name'])
                if r and not re.search(r'(?i)^(fn|func|sub|thunk|local)_?[0-9a-f]{6,}', r[1]) and not (r[0] or '').startswith(('std::', 'stdext::', 'boost::', 'ATL::', 'Local_', 'Define_the_symbol')) and not r[1].startswith('_Afx'):
                    fn.append(r)
        if not fn:
            continue
        cls = collections.Counter(c for c, f in fn)
        c, k = cls.most_common(1)[0]
        if k * 2 < len(fn):
            continue
        meth = [f for cc_, f in fn if cc_ == c]
        short = (c or '').split('::')[-1]
        stem = (short + '_' + meth[0]) if short else meth[0]
        if short and len(set(meth)) > 3:
            stem = short + 'Methods' if not (p.parent / (short + '.cpp')).exists() else short + '_' + meth[0]
        stem = re.sub(r'[^\w]', '_', stem)[:60]
        new = p.parent / (stem + '.cpp')
        i = 2
        taken = set(v for v in out.values())
        while new.exists() or new.relative_to(LAYOUT).as_posix() in taken:
            new = p.parent / ('%s_%d.cpp' % (stem, i)); i += 1
        out[rel] = new.relative_to(LAYOUT).as_posix()
    (HERE / 'autoname.json').write_text(json.dumps(out, indent=1))
    print(n, 'junk-named units with objects;', len(out), 'proposals')


if __name__ == '__main__':
    main()
