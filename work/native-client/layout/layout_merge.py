"""layout_merge.py INTO FROM: append FROM's code to INTO (layout-relative paths). Union of #includes (FROM's new ones go after INTO's
last include), FROM's body appended after INTO, FROM deleted with its evidence/order/exclude entries. The gate decides if it holds."""
import re, subprocess, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent; L = HERE.parents[1] / '2008-06/layout' if False else HERE.parents[2] / 'rebuild/2008-06/layout'


def split(t):
    ls = t.split('\n'); inc = [i for i, l in enumerate(ls) if re.match(r'\s*#\s*include\b', l)]
    return ls, inc


into, frm = sys.argv[1], sys.argv[2]
ti = (L / into).read_bytes().decode('latin-1'); fi = (L / frm).read_bytes().decode('latin-1')
crlf = '\r\n' in ti; ti = ti.replace('\r\n', '\n'); fi = fi.replace('\r\n', '\n')
tl, tinc = split(ti); fl, finc = split(fi)
have = {re.sub(r'\s+', '', tl[i].split('//')[0]) for i in tinc}
new = [fl[i].split('//')[0].rstrip() for i in finc if re.sub(r'\s+', '', fl[i].split('//')[0]) not in have]
if finc:
    body = fl[finc[-1] + 1:]
else:   # no includes: drop the leading banner comment block
    k = 0
    while k < len(fl) and (fl[k].startswith('//') or not fl[k].strip()):
        k += 1
    body = fl[k:]
at = tinc[-1] + 1 if tinc else next((i for i, l in enumerate(tl) if not l.startswith('//') and l.strip()), 0)
tl[at:at] = new
out = '\n'.join(tl).rstrip('\n') + '\n\n// ---- merged from %s ----\n' % Path(frm).name + '\n'.join(body).strip('\n') + '\n'
(L / into).write_bytes((out.replace('\n', '\r\n') if crlf else out).encode('latin-1'))
subprocess.run([sys.executable, str(HERE / 'layout_delete.py'), frm], capture_output=True)
