"""assemble.py OUT.json TEXTDIR LAYER...: one gate batch from several edited copies of the tree.
LAYER = folder of app__v8tree__X.cpp files; the originals they started from are in LAYER/base (missing = the present tree); LAYER/delete.txt lists files to drop ("a.cpp -> b.cpp" renames; the text is then staged under the new name).
Layers that touch the same file are merged three ways; a conflict keeps the earlier layers and is reported. Dead aliases are dropped at the end."""
import difflib, json, re, subprocess, sys, tempfile; from pathlib import Path
sys.path[:0] = [str(Path(__file__).parent)]; import fold, tidy

out, txt, layers = Path(sys.argv[1]), Path(sys.argv[2]), [Path(x) for x in sys.argv[3:]]; txt.mkdir(parents=True, exist_ok=True); C = fold.comp()
rd = lambda p: p.read_bytes().decode('latin-1').replace('\r\n', '\n'); cur, dead, had, mv, like = {}, [], {}, {}, {}; tmp = Path(tempfile.mkdtemp())
for l in layers:
    for x in (l / 'delete.txt').read_text().splitlines() if (l / 'delete.txt').exists() else []:
        x = [y.strip() if y.strip().startswith('libraries/') else 'client/' + re.sub(r'^(.*layout/)?client/', '', y.strip()) for y in x.split('->') if y.strip()]
        if len(x) == 2: mv[x[1]] = x[0]
        elif x and x[0] not in dead: dead.append(x[0])
org = lambda f: mv.get(f, f); long = lambda f: f if f.startswith('libraries/') else 'client/' + f; short = lambda f: f if f.startswith('libraries/') else f[7:]
for l in layers:
    for p in sorted(l.glob('*__*.cpp')):
        f = long(p.name.replace('__', '/'))
        f = {v: k for k, v in mv.items()}.get(f, f)
        if f in dead: continue
        new = l / 'new.txt'      # "new.cpp like old.cpp": a file the layer adds, with the flags of another
        nw = dict(x.split(' like ') for x in new.read_text().splitlines()) if new.exists() else {}
        if short(f) in nw: like[f] = long(nw[short(f)].strip())
        if not (fold.L / org(f)).exists() and f not in like: print('no such file', f, l); continue
        tree = rd(fold.L / org(f)) if f not in like else ''; b = l / 'base' / p.name; b = rd(b) if b.exists() else tree; a = cur.get(f, tree); n = rd(p)
        if n == b: continue
        if a != b:
            q = [tmp / x for x in 'abn']; [x.write_bytes(y.encode('latin-1')) for x, y in zip(q, (a, b, n))]
            r = subprocess.run(['git', 'merge-file', '-p', str(q[0]), str(q[1]), str(q[2])], capture_output=True)
            if r.returncode:      # overlapping clean-ups: the side that adds code, without the lines the other side dropped
                B, X, N = b.split('\n'), a.split('\n'), n.split('\n'); oc = lambda q: difflib.SequenceMatcher(None, B, q, autojunk=False).get_opcodes()
                adds = lambda q, o: [x for t, _, _, j1, j2 in oc(q) if t in ('insert', 'replace') for x in q[j1:j2] if x.strip() and x not in o]
                gone = lambda q: {i for t, i1, i2, _, _ in oc(q) if t != 'equal' for i in range(i1, i2)}
                p1, p2 = adds(X, N), adds(N, X); main, other = (N, X) if len(p2) >= len(p1) else (X, N); g = gone(other)
                keep = {j1 + k: i1 + k for t, i1, i2, j1, j2 in oc(main) if t == 'equal' for k in range(i2 - i1)}; cur[f] = '\n'.join(x for q, x in enumerate(main) if keep.get(q) not in g)
                if p1 and p2: print('union', f, l.name, 'not carried:', (p1 if main is N else p2)[:4])
                had.setdefault(f, []).append(l.name); continue
            n = r.stdout.decode('latin-1').replace('\r\n', '\n')
        cur[f] = n; had.setdefault(f, []).append(l.name)
fl = dict(x.split('\t') for l in layers if (l / 'flags.txt').exists() for x in (l / 'flags.txt').read_text().splitlines() if x.strip())      # "home.cpp<TAB>flags"
ops, k = [dict(op='move', to=b, **{'from': a}) for b, a in mv.items()], 0
od = dict(x.split('\t') for l in layers if (l / 'order.txt').exists() for x in (l / 'order.txt').read_text().splitlines() if x.strip())      # "home.cpp<TAB>other.cpp": link home just before other
for f in {**fl, **od}: long(f) in cur or cur.setdefault(long(f), rd(fold.L / org(long(f))))      # flags or link position change alone
for f, t in sorted(cur.items()):
    t = tidy.tidy(t); p = txt / short(f).replace('/', '__'); p.write_bytes(t.encode('latin-1')); k += (0 if f in like else rd(fold.L / org(f)).count('\n')) - t.count('\n'); ops.append(dict(op='text', into=f, text=str(p.resolve()), flags=fl.get(short(f)) or C.flags(like.get(f, org(f)))))
for f in dict.fromkeys(dead): k += rd(fold.L / f).count('\n'); ops.append(dict(op='delete', path=f))
for o in ops:
    if o['op'] == 'text' and o['into'][7:] in od: o['before'] = fold.on('client/' + od[o['into'][7:]])
la = 'client/app/util/LinkerAliases.cpp'; has = (fold.L / la).exists() and la not in dead
if has: ops.append(dict(op='subst', files=[la], pairs=[['', '']]))
out.write_text(json.dumps(ops, indent=1))
if has: subprocess.run([sys.executable, str(Path(__file__).with_name('deadalias.py')), str(out)], check=True)
print(len(cur), 'files,', len(set(dead)), 'deleted,', k, 'lines fewer')
