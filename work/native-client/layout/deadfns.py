"""deadfns.py OUTDIR [LAYER...]: remove every made-up function (fn_/func_/sub_ADDR and helpers of the same file) the last link threw away.
Nothing live can refer to a function that /OPT:REF dropped, so all of them go in one step, callers and callees together.
A file is kept only if it still compiles, its other functions are unchanged and it lost no name that live code of another unit uses."""
import collections, re, sys; from pathlib import Path
sys.path[:0] = [str(Path(__file__).parent)]; import fold; from deadglobals import statements

FN = r'\b(?:fn|func|sub|Fn)_?[0-9a-f]{8}\w*'
bare = lambda s: re.sub(r'//[^\n]*|/\*.*?\*/', '', s, flags=re.S)


def main(out, layers):
    fold.copies(''); C = fold.comp(); out.mkdir(parents=True, exist_ok=True); [p.unlink() for p in out.glob('*.cpp')]; rd = lambda p: p.read_bytes().decode('latin-1').replace('\r\n', '\n')
    src = {p.relative_to(fold.L).as_posix(): rd(p) for p in (fold.L / 'client').rglob('*.cpp') if not p.name.startswith('ABSORB')}; la = src.pop('client/app/util/LinkerAliases.cpp')
    for l in layers:
        for x in (l / 'delete.txt').read_text().splitlines() if (l / 'delete.txt').exists() else []: src.pop('client/' + x.split('->')[0].strip(), None)
        for p in l.glob('*__*.cpp'): src['client/' + p.name.replace('__', '/')] = rd(p)
    libs = '\n'.join(rd(p) for p in (fold.L / 'libraries').rglob('*.c*') if p.is_file()); live = {x for n in fold.LIVE for x in re.findall(FN, n)}
    live |= set(re.findall(FN, libs)) | {x for a, b in re.findall(r'/alternatename:([^=\s"]+)=([^"\s]+)"', la) for x in re.findall(FN, b) if a.lstrip('@_?') and fold.Coff.norm(a) in fold.LIVE}
    P = {f: statements(t) for f, t in src.items() if re.search(FN, t)}
    isfn = lambda s: re.search(r'\)\s*(?:const\s*)?\{', bare(s)) and bare(s).rstrip().endswith('}')
    name = lambda s: (re.findall(FN, bare(s).split('{')[0].split('(')[0]) or [None])[-1]
    dead = {name(s) for S in P.values() for s in S if isfn(s)} - live - {None}
    # a name some surviving statement uses stays
    while True:
        held = {x for S in P.values() for s in S if not (isfn(s) and name(s) in dead) and not re.match(r'\s*(?:extern[^{=]*|[\w\s*&]+\([^{]*\)\s*);\s*$', bare(s)) for x in re.findall(FN, bare(s))} & dead
        if not held: break
        dead -= held
    print(len(dead), 'dead functions'); k = 0
    for f, S in sorted(P.items()):
        T = [s for s in S if not (isfn(s) and name(s) in dead)]
        if len(T) == len(S): continue
        while True:      # prototypes nobody uses any more
            use = collections.Counter(x for s in T for x in set(re.findall(FN, bare(s)))); U = [s for s in T if not (re.match(r'\s*(?:extern[^{=]*|[\w\s*&]+\([^{]*\)\s*);\s*$', bare(s)) and (n := re.findall(FN, bare(s))) and all(use[x] == 1 for x in n))]
            if len(U) == len(T): break
            T = U
        t = re.sub(r'\n{3,}', '\n\n', ''.join(T)); m, e = C(f, t, C.flags(f)); b, _ = C(f, src[f], C.flags(f))
        if m is None: print('compile', f[7:], [x.split(' : ', 1)[-1][:120] for x in e.splitlines() if 'error' in x][:3]); continue
        new = [n for n, h in m.funcs().items() if (o := b.funcs().get(n)) and o[0] != h[0]]; lost = [n for n in b.defs if n not in m.defs and fold.Coff.norm(n) in fold.LIVE and not re.search(FN, n)]
        if new: print('changed', f[7:], new[:3]); continue
        k += src[f].count('\n') - t.count('\n'); print(f[7:], len(S) - len(T), 'pieces', src[f].count('\n'), '->', t.count('\n'), 'only copy gone? ' + str(lost[:4]) if lost else '', flush=True); (out / f[7:].replace('/', '__')).write_bytes(t.encode('latin-1'))
    print(k, 'lines')


if __name__ == '__main__': main(Path(sys.argv[1]), [Path(x) for x in sys.argv[2:]])
