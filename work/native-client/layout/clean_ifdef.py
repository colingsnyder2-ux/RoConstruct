"""clean_ifdef.py [--dry]: resolve recovery-scaffolding conditionals in layout .cpp files. A macro counts as decided when it is a
project macro (NATIVE_*, *_HEADER_DECLARES_*, *_DUPLICATE_*, *2008*) that no header and no compile flag of any unit defines (undefined
branch stays), or that the unit's own evidence flags define (defined branch stays). Objects must stay identical (gate)."""
import json, re, sys
from pathlib import Path
R = Path(__file__).resolve().parents[3]; L = R / 'rebuild/2008-06/layout'; H = R / 'rebuild/2008-06/native-headers'
PROJ = re.compile(r'^(NATIVE_\w+|\w*HEADER_DECLARES\w*|\w*_DUPLICATE_\w*|\w*2008\w*|\w+_IN_\w+_UNIT)$')
D = re.compile(r'^\s*#\s*define\s+(\w+)', re.M); hdr = set()
for d in (H, L):
    for p in d.rglob('*'):
        if p.suffix.lower() in ('.h', '.hpp', '.inl') and p.is_file(): hdr |= set(D.findall(p.read_text(encoding='latin-1')))
ev = json.loads((L / 'evidence.json').read_text(encoding='utf-8')); n = k = 0; seen = {}
for p in sorted((L / 'client').rglob('*.cpp')):
    if p.name.startswith('ABSORB_'): continue
    b = p.read_bytes().decode('latin-1'); t = b.replace('\r\n', '\n')
    if '#line' in t or not re.search(r'#\s*if', t): continue
    fl = ((ev.get(p.relative_to(R).as_posix()) or {}).get('build') or {}).get('flags') or ''; fl += ' '.join(re.findall(r'native-flags: (.*)', t))
    on = set(re.findall(r'/D(\w+)', fl)); own = set(D.findall(t)); out = []; st = []      # stack: None = kept conditional, else (state, live)
    live = lambda: all(s is None or s for s in st)
    for l in t.split('\n'):
        m = re.match(r'\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b\s*(.*)', l)
        if not m:
            if live(): out.append(l)
            continue
        c, a = m[1], m[2].split('//')[0].strip()
        if c in ('ifdef', 'ifndef', 'if'):
            q = a if c != 'if' else (re.match(r'^!?\s*defined\s*\(?\s*(\w+)\s*\)?$', a) or [None, None])[1]; neg = c == 'ifndef' or (c == 'if' and a.startswith('!'))
            if q and PROJ.match(q) and q not in own and (q in on or q not in hdr):
                st.append((q in on) != neg); seen[q] = q in on; continue
            if live(): out.append(l)
            st.append(None); continue
        if st[-1] is None:
            keep = all(s is None or s for s in st[:-1])
            if keep: out.append(l)
            if c == 'endif': st.pop()
        elif c == 'else': st[-1] = not st[-1]
        elif c == 'endif': st.pop()
        else: raise SystemExit('elif in %s' % p)
    r = re.sub(r'\n{3,}', '\n\n', '\n'.join(out))
    if r != t:
        n += 1; k += t.count('\n') - r.count('\n')
        if '--dry' not in sys.argv: p.write_bytes((r.replace('\n', '\r\n') if '\r\n' in b else r).encode('latin-1'))
print(n, 'files,', k, 'lines;', len(seen), 'macros', sorted(seen.items())[:12])
