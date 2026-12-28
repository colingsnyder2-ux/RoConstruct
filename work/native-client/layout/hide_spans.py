"""find a function definition in source text (used by hide.py and perm.py)"""
import re


def spans(t, sym):
    """text ranges of the out-of-class definitions of a function"""
    m = re.match(r'\?(\?\d|\?_G|)(\w+)(?:@([\w@]*?))?@@', sym)
    if not m: return []
    n, cls = m[2], [x for x in (m[3] or '').split('@') if x and x != 'RBX']
    q = (re.escape(n) + '::~?' + re.escape(n)) if m[1] else (re.escape(cls[0]) + r'::' if cls else r'\b') + re.escape(n)
    out = []
    for x in re.finditer(r'(?m)^(\t*)(?![\t/# ]).*' + q + r'\([^;]*?\n\1\{', t):
        e = t.find('\n' + x[1] + '}\n', x.end()); out.append((x.start(), e + len(x[1]) + 3, t[x.start():x.end() - len(x[1]) - 2].split(')')[0]))
    return out
