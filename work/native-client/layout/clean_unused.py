"""clean_unused.py [--dry]: drop one-line extern declarations of address-named symbols (g_<addr>, fn_<addr>, ...) that the file never
uses, and repeated identical #include lines outside #if blocks. The object files must stay identical (layout_auto.py --objfast)."""
import re, sys
from collections import Counter
from pathlib import Path
L = Path(__file__).resolve().parents[3] / 'rebuild/2008-06/layout'
DECL = re.compile(r'^\s*extern\b(?:\s*"C")?[^;{}]*?\b(\w*_00[4-9a][0-9a-f]{5}\w*)\s*(?:\[\w*\]|\([^;{}]*\))?\s*;\s*(//.*)?$')
n = k = 0
for p in sorted((L / 'client').rglob('*.cpp')):
    if p.name.startswith('ABSORB_'): continue
    b = p.read_bytes().decode('latin-1'); ls = b.replace('\r\n', '\n').split('\n')
    while True:
        words = Counter(re.findall(r'\w+', '\n'.join(l.split('//')[0] if '#pragma' not in l else l for l in ls))); depth = 0; seen = set(); out = []
        for i, l in enumerate(ls):
            m = DECL.match(l)
            if m and words[m[1]] == 1 and not (i and ls[i - 1].rstrip().endswith('\\')): continue
            if re.match(r'\s*#\s*if', l): depth += 1
            if re.match(r'\s*#\s*endif', l): depth -= 1
            if re.match(r'\s*#\s*(define|undef|pragma)', l): seen.clear()      # a repeated include may depend on the macro
            if re.match(r'\s*#\s*include\b', l) and not depth:
                q = re.sub(r'\s+', '', l.split('//')[0])
                if q in seen: continue
                seen.add(q)
            out.append(l)
        if len(out) == len(ls): break
        k += len(ls) - len(out); ls = out
    t = re.sub(r'\n{3,}', '\n\n', '\n'.join(ls)); t = t.replace('\n', '\r\n') if '\r\n' in b else t
    if t != b:
        n += 1
        if '--dry' not in sys.argv: p.write_bytes(t.encode('latin-1'))
print(n, 'files,', k, 'lines dropped')
