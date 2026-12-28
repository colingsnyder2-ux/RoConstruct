"""python mined.py ADDR... : prints the mined, server-checked source for a shipped address (follows roc-lib pointers).
python mined.py --list FILE : one line per address in column 4 of FILE: server score, size, where the source is."""
import re, sys
from pathlib import Path
R = Path(__file__).resolve().parents[3]; IDX = {}


def find(a):
    """(score line, flags, path, text without the assembly comments)"""
    p = R / 'src/2008-06' / (a + '.cpp')
    if not p.exists(): return None
    s = p.read_text(encoding='latin-1'); score = max([int(x) for x in re.findall(r'^// from server: (\d+)%', s, re.M)] or [0])
    fl = re.search(r'^// roc-flags: (.*)', s, re.M); lib = re.search(r'^// roc-lib: \S+ (\S+)', s, re.M)
    if lib:
        if not IDX:
            for d in (R / 'tools').glob('*rbx*'):
                for q in d.rglob('*.cpp'): IDX.setdefault(q.name, q)
        q = IDX.get(Path(lib[1]).name)
        if not q: return score, fl and fl[1], 'MISSING ' + lib[1], ''
        p, s = q, q.read_text(encoding='latin-1')
    s = re.sub(r'^// (?:[0-9a-f]{8}  .*|from server.*|roc 2008.*|Make this.*)?\n', '', s, flags=re.M)
    return score, fl and fl[1], p.relative_to(R).as_posix(), s


if __name__ == '__main__':
    if sys.argv[1] == '--list':
        for l in open(sys.argv[2]):
            c = l.rstrip('\n').split('\t'); r = find(c[3].strip()); print(c[3].strip(), c[2], c[1][:50], *(r and (str(r[0]) + '%', len(r[3]), r[2]) or ['none']))
    else:
        for a in sys.argv[1:]:
            r = find(a); print('//', a, *(r and r[:3] or ['none'])); print(r[3] if r else '')
