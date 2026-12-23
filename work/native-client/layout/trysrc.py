"""trysrc.py REL CANDIDATE.cpp [extra flags]: compile CANDIDATE as layout unit REL and compare every strong function with the unit's
current object: code bytes with relocations masked, then relocation targets (struct/class mangling ignored). Nothing is written to REL."""
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold, re


def body(c, n):
    k, v = c.defs[n]; _, rsz, rptr, *_ = c.secs[k]; d = bytearray(c.b[rptr:rptr + rsz]); t = []
    for va, si, ty in c.rel(k):
        d[va:va + 4] = b'\0\0\0\0'; s = c.syms[si]; t.append((va, c.norm(s[0]).replace('U', 'V') if s[3] == 2 else '<local>'))
    return bytes(d), t


key = lambda n: re.sub(r'@@[A-Z]+E?[A-Z]*.*', '', n)


def compare(old, new):
    O, N = {key(n): n for n in old.strong()}, {key(n): n for n in new.strong()}; res = {}
    for k, n in O.items():
        if k not in N: res[k] = 'missing'; continue
        (a, ta), (b, tb) = body(old, n), body(new, N[k])
        if a != b: res[k] = 'code differs: %d vs %d bytes, %d equal prefix' % (len(a), len(b), next((i for i, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b))))
        else:
            d = [(hex(x[0]), x[1][:70], y[1][:70]) for x, y in zip(ta, tb) if x != y]; res[k] = 'EXACT' + (' targets differ %s' % d[:3] if d else '')
    return res


if __name__ == '__main__':
    C = fold.Compiler(); rel = sys.argv[1]; m, e = C(rel, Path(sys.argv[2]).read_bytes().decode('latin-1').replace('\r\n', '\n'), ' '.join(sys.argv[3:]) or C.flags(rel))
    if m is None: print(e[:1500]); sys.exit(1)
    for k, r in compare(fold.Coff(fold.OBJ / fold.on(rel)), m).items(): print(k, '|', r)
