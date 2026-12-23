"""unflag.py OUT.json: for every client unit with private header-variant dirs or redundant switches, drop each one that does not change
the unit's compiled functions. `unflag.py --apply OUT.json` writes the shorter flags to evidence.json (and to a pinned native-flags line)."""
import json, os, re, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold


def work(u):
    C = fold.comp(); t = (fold.L / u).read_bytes().decode('latin-1'); P = fold.ofuncs(u)[0]; pin = re.search(r'(?m)^// native-flags: ([^\r\n]*)', t)
    f0 = pin[1].strip() if pin else C.flags(u); f = list(dict.fromkeys(f0.split())); n = 0
    cand = [x for x in f if re.match(r'/I\{headers\}/(?!\.\.)', x) or x.startswith('/D') and x not in ('/D_AFXDLL', '/DNDEBUG', '/D_MBCS')] + [x for x in f if 'tools/rbxgs' in x or 'tools\\rbxgs' in x]
    for x in cand:
        g = [y for y in f if y != x]; tt = t.replace(pin[0], '// native-flags: ' + ' '.join(g)) if pin else t
        m, e = C(u, tt, C.flags(u) if pin else ' '.join(g))
        if m is not None and not fold.differs(m, [P])[0]: f = g; n += 1; t = tt; pin = re.search(r'(?m)^// native-flags: ([^\r\n]*)', t) if pin else None
    return u, f0, ' '.join(f), n, bool(pin)


def main():
    if sys.argv[1] == '--apply':
        d = json.loads(Path(sys.argv[2]).read_text()); p = fold.L / 'evidence.json'; ev = json.loads(p.read_text(encoding='utf-8')); n = 0
        for u, (a, b, pin) in d.items():
            q = fold.L / u
            if not q.exists(): continue
            if pin: q.write_bytes(q.read_bytes().replace(b'// native-flags: ' + a.encode(), b'// native-flags: ' + b.encode()))
            else: ev[fold.EV + u]['build']['flags'] = b
            n += 1
        p.write_text(json.dumps(ev, indent=1), encoding='utf-8', newline='\r\n'); print(n, 'units applied'); return
    from concurrent.futures import ProcessPoolExecutor
    ev = json.loads((fold.L / 'evidence.json').read_text(encoding='utf-8')); us = []; t0 = time.time()
    for u in fold.units():
        s = (((ev.get(fold.EV + u) or {}).get('build') or {}).get('flags') or '') + ' '.join(re.findall(r'(?m)^// native-flags: (.*)', (fold.L / u).read_text(encoding='latin-1')))
        if re.search(r'/I\{headers\}/|rbxgs|/D(?!_AFXDLL|NDEBUG|_MBCS)', s): us.append(u)
    out, k = {}, 0
    with ProcessPoolExecutor(18) as ex:
        list(ex.map(fold.ofuncs, list(fold.units()), chunksize=40))
        for u, a, b, n, pin in ex.map(work, us):
            if n: out[u] = [a, b, pin]; k += n
    Path(sys.argv[1]).write_text(json.dumps(out, indent=1)); print(len(us), 'units with private flags;', len(out), 'can drop', k, 'flags; %ds' % (time.time() - t0))


if sys.platform == 'win32' and __name__ == '__main__':
    import ctypes; ctypes.windll.kernel32.SetPriorityClass(ctypes.c_void_p(-1), 0x40)
if __name__ == '__main__': main()
