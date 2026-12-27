"""tidy.py REL...: mechanical junk removal -> clean/<REL with / as __>. Merge reopened namespaces, drop empty ones,
duplicate includes/declarations, merge banners, double blank lines. No token changes otherwise."""
import re, sys
from pathlib import Path
L = Path(__file__).resolve().parents[3] / 'rebuild/2008-06/layout/client'; OUT = Path('clean')

def mask(t):      # comments, strings, preprocessor lines -> spaces (same length)
    return re.sub(r'//(?:[^\n]*\\\n)*[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|^[ \t]*#(?:[^\n]*\\\n)*[^\n]*',
                  lambda m: re.sub(r'[^\n]', ' ', m[0]), t, flags=re.S if False else re.M) if '/*' not in t else \
           re.sub(r'(?s:/\*.*?\*/)|//(?:[^\n]*\\\n)*[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|^[ \t]*#(?:[^\n]*\\\n)*[^\n]*',
                  lambda m: re.sub(r'[^\n]', ' ', m[0]), t, flags=re.M)

def namespaces(m):
    """[(kw_start, open_brace, close_brace, path)]"""
    st, out = [], []
    opens = {x.end() - 1: (x.start(), x[1] or '') for x in re.finditer(r'\bnamespace\b\s*([A-Za-z_]\w*)?\s*\{', m)}
    for i, ch in enumerate(m):
        if ch == '{': st.append((i, opens.get(i)))
        elif ch == '}':
            o, ns = st.pop()
            if ns: out.append((ns[0], o, i, tuple(s[1][1] for s in st if s[1]) + (ns[1],)))
    return out

def pp_between(t, a, b): return re.search(r'^[ \t]*#', t[a:b], re.M)

def merge(t):
    while True:
        m = mask(t); ns = namespaces(m); byk = {k: (k, o, c, p) for k, o, c, p in ns}
        for k, o, c, p in ns:
            x = re.compile(r'\s*').match(m, c + 1).end(); n = byk.get(x)
            if n and n[3] == p and not pp_between(t, c, n[1]):
                t = t[:c] + re.sub(r'^[ \t]*;?[ \t]*(//[ \t]*(end )?(of )?namespace[^\n]*)?', '', t[c + 1:n[0]]) + t[n[1] + 1:]; break
            if not m[o + 1:c].strip() and not pp_between(t, o, c):
                t = t[:k] + t[o + 1:c].strip() + '\n' + t[c + 1:]; break
        else: return t

def dups(t):
    m = mask(t); ns = namespaces(m); seen = set(); out = []; pos = 0; cond = 0; depth = 0
    for line, ml in zip(t.split('\n'), m.split('\n')):
        s = line.strip(); drop = False
        if re.match(r'#\s*if', s): cond += 1
        elif re.match(r'#\s*endif', s): cond -= 1
        elif not cond:
            path = next((p for k, o, c, p in sorted(ns, key=lambda n: -n[1]) if o < pos < c), ())
            inner = depth == len(path)
            if re.match(r'#\s*include\s', s) or (inner and re.match(r'(class|struct|extern|using)\b[^{}]*;\s*(//.*)?$', s)):
                key = (path, re.sub(r'\s*//.*', '', s)); drop = key in seen; seen.add(key)
        if re.match(r'\s*//\s*(-{2,}|={3,}).*(-{2,}|={3,})?\s*$|\s*//.*\bmerged (from|in)\b', line): drop = True
        if not drop: out.append(line)
        depth += ml.count('{') - ml.count('}'); pos += len(line) + 1
    return '\n'.join(out)

def notes(t):
    seen = set(); out = []
    for l in t.split('\n'):
        if re.match(r'\s*//\s*(\[dedup\]|from tests/\S+\.cpp\s*$)', l): continue
        if re.match(r'\s*// (RoConstruct: |native-flags:|Explicit instantiations: they give|where other files used them)', l):
            if l.strip() in seen: continue
            seen.add(l.strip())
        out.append(l)
    return '\n'.join(out)

def tidy(t):
    if re.search(r'^#line \d', t, re.M): return t      # its asserts record line numbers
    t = notes(t)
    t = merge(dups(merge(t)))
    t = re.sub(r'[ \t]+$', '', t, flags=re.M)
    t = re.sub(r'\n{3,}', '\n\n', t)
    t = re.sub(r'\{\n\n+', '{\n', t); t = re.sub(r'\n\n+([ \t]*\})', r'\n\1', t)
    return t.strip('\n') + '\n'

if __name__ == '__main__':
    OUT.mkdir(exist_ok=True)
    for rel in sys.argv[1:]:
        b = (L / rel).read_bytes(); t = b.decode('latin-1').replace('\r\n', '\n'); n = tidy(t)
        if b'\r\n' in b: n = n.replace('\n', '\r\n')
        (OUT / rel.replace('/', '__')).write_bytes(n.encode('latin-1'))
        print(rel, t.count('\n'), n.count('\n'))
