"""deadinst.py OUTDIR [FILE-SUBSTRING...]: remove explicit template instantiations ("template class X<Y>;") that the build does not need.
A line goes when every function left in the object is unchanged and everything it no longer emits is still provided, with the same
content, by another unit, or is neither referenced nor in the last linked client. Writes changed files to OUTDIR (path with __)."""
import re, sys, threading, collections
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
sys.path[:0] = [str(Path(__file__).parent)]; import fold

INST = re.compile(r'(?m)^[ \t]*template[ \t]+(?!<)[^;{}#]*;[ \t]*\n')
NOISE = set('template class struct union enum const void int bool char float double unsigned long std boost RBX Reflection detail function allocator operator virtual public private __cdecl __thiscall static'.split())
words = lambda s: [w for w in re.findall(r'[A-Za-z_]\w{2,}', s) if w not in NOISE]


def main(out, only):
    out.mkdir(parents=True, exist_ok=True); [p.unlink() for p in out.glob('*.cpp')]
    C, N = fold.comp(), fold.Coff.norm; fold.copies('')      # fills LIVE
    prov, refs, base = collections.defaultdict(dict), collections.Counter(), {}
    for q in fold.OBJ.glob('*.obj'):
        if q.name not in fold.COP[3]: continue      # left over from a deleted file
        m = fold.Coff(q); refs.update({N(n) for n, v, sec, sc in m.syms.values() if sc == 2 and sec == 0 and not v})
        fs = {N(n): v[0] for n, v in m.funcs().items()}; base[q.name] = fs
        for n, h in fs.items(): prov[n][q.name] = h
    refs.update(re.findall(r'/alternatename:[^=\s"]+=([^"\s]+)"', (fold.L / 'client/app/util/LinkerAliases.cpp').read_text(encoding='latin-1')))
    lock = threading.Lock()

    def check(o, m, commit):
        """names that would be missing or changed"""
        g, b = {N(n): v[0] for n, v in m.funcs().items()}, base[o]; bad = [n for n in g if n in b and g[n] != b[n]]
        und = {N(n) for n, v, sec, sc in m.syms.values() if sc == 2 and sec == 0 and not v}
        with lock:
            gone = [n for n in b if n not in g]
            for n in gone:
                if (n in fold.LIVE or refs[n] or n in und) and b[n] != min(((fold.COP[3].get(u, 1 << 30), h) for u, h in prov[n].items() if u != o), default=(0, 0))[1]: bad.append(n)
            if commit and not bad:
                for n in gone: prov[n].pop(o, None)
                refs.update(und)
        return bad

    def one(p):
        f = 'client/' + p.relative_to(fold.L / 'client').as_posix(); o = fold.on(f); t = p.read_bytes().decode('latin-1').replace('\r\n', '\n'); I = [m.span() for m in INST.finditer(t)]
        if not I or o not in base: return
        best = set(); tries = [0]
        def text(S):
            r = t
            for a, b in sorted(S, reverse=True): r = r[:a] + r[b:]
            return r
        def ok(S, commit=False):
            tries[0] += 1; m, e = C(f, text(S), C.flags(f)); return ['compile'] if m is None else check(o, m, commit)
        bad = ok(I)
        if bad:      # keep the lines whose own names all occur in a missing function, then test the rest in halves
            keep = {s for s in I if any(all(w in n for w in words(t[slice(*s)])) for n in bad)}
            def halves(S):
                nonlocal best
                if not S or tries[0] > 24: return
                if not ok(best | set(S)): best |= set(S); return
                if len(S) > 1: halves(S[:len(S) // 2]); halves(S[len(S) // 2:])
            halves([s for s in I if s not in keep]); halves(sorted(keep))
        else: best = set(I)
        if best and ok(best, True): return f, 'lost a race', len(I), 0
        if best:
            r = text(best); r2 = None
            while r != r2: r2 = r; r = re.sub(r'(?m)^[ \t]*namespace(?: \w+)?[ \t]*\n?[ \t]*\{\s*\}[ \t]*\n', '', r)
            (out / f[7:].replace('/', '__')).write_bytes(re.sub(r'\n{3,}', '\n\n', r).rstrip('\n').encode('latin-1') + b'\n')
        return f, 'ok', len(I), len(best)

    F = [p for p in (fold.L / 'client').rglob('*.cpp') if not p.name.startswith('ABSORB') and (not only or any(x in p.as_posix() for x in only))]
    with ThreadPoolExecutor(6) as ex:
        R = []
        for r in ex.map(one, F):
            if r: R.append(r); print(*r, flush=True)
    print('removed', sum(r[3] for r in R), 'of', sum(r[2] for r in R), 'instantiations in', len(R), 'files')


if __name__ == '__main__': main(Path(sys.argv[1]), sys.argv[2:])
