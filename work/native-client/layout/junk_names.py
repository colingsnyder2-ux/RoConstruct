"""junk_names.py [--list]: count layout units whose file name is a tool/temp name rather than a source-like one
(address or tool prefixes, address suffixes, double-underscore splitter names, lane tags). Exit status 0 always."""
import collections, re, sys
from pathlib import Path
L = Path(__file__).resolve().parents[3] / 'rebuild/2008-06/layout'
RULES = [
    ('prefix', re.compile(r'^(AutoRecover_|AddrRange_|func_|fn_|_fn_|Fn_|Fn[0-9a-f]{8}|Inferred_|Thunk_|Native_|Native[A-Z]|OneBuild|Local_|RocLib_|Exact2?_|AppUnit[0-9A-F]|AppLeaves|Leaves2008|Q\d|L\d_|Live[AB0-9]?_?[A-Z]|Nam_|Unclassified|GeneratedInit|TmplInst_|FunctorInst_|CloneProp_|V8kernelMisc)')),
    ('hex', re.compile(r'^_?[0-9a-f]{6,8}(\.|_)', re.I)),
    ('addr-suffix', re.compile(r'_[0-9a-f]{8}(_\d+)?\.(cpp|c)$', re.I)),
    ('double-underscore', re.compile(r'[A-Za-z0-9]__[A-Za-z_]')),
    ('lane-tag', re.compile(r'(Fix2008|Recovery|Stub|_TEMP|Analog|Stopgap|STOPGAP|Probe|Lane|Scratch|Misc[A-Z]{0,2})(\d*|_\w+)?\.(cpp|c)$')),
]


def classify(name):
    for k, rx in RULES:
        if rx.search(name):
            return k
    return None


units = [p for p in L.rglob('*') if p.suffix.lower() in ('.cpp', '.c') and p.relative_to(L).parts[0] == 'client']
hits = [(classify(p.name), p.relative_to(L).as_posix()) for p in units]
hits = [h for h in hits if h[0]]
print(len(hits), 'junk-named client units of', len(units), dict(collections.Counter(k for k, _ in hits)))
if '--list' in sys.argv:
    for k, r in sorted(hits):
        print(k, r)
