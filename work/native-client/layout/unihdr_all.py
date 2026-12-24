"""unihdr_all.py SURVEY.json OUT.json: put every surviving variant header (most used one per shared header) in one overlay, compile each
dependent unit once, and drop the headers a failing unit blames (tested singly) until every unit is unchanged.
OUT.json: {header: variant} that can replace the shared copies together."""
import collections, json, shutil, sys, tempfile, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import fold, unihdr
from concurrent.futures import ProcessPoolExecutor
if __name__ == '__main__':
    import ctypes; ctypes.windll.kernel32.SetPriorityClass(ctypes.c_void_p(-1), 0x40)
    rows = [r for r in json.loads(Path(sys.argv[1]).read_text()) if not r['failed'] and r['header'].endswith(('.h', '.hpp', '.inl'))]; D = unihdr.deps(); us = set(fold.units()); t0 = time.time()
    pick = {}
    for r in sorted(rows, key=lambda r: -r['users']): pick.setdefault(r['header'], r['variant'])
    root = Path(tempfile.mkdtemp(prefix='uniall_')); done = {}

    def overlay(name, hs):
        d = root / name
        for h in hs: (d / h).parent.mkdir(parents=True, exist_ok=True); shutil.copy(unihdr.H / pick[h] / h, d / h)
        return str(d)
    single = {h: overlay('s%d' % i, [h]) for i, h in enumerate(pick)}
    with ProcessPoolExecutor(18) as ex:
        list(ex.map(fold.ofuncs, list(us), chunksize=40)); todo = sorted({u for h in pick for u in D.get(h.casefold(), ()) if u in us})
        for rnd in range(6):
            inc = overlay('r%d' % rnd, pick); bad = [(u, w) for u, w in ex.map(unihdr.test, [(u, inc) for u in todo], chunksize=2) if w]
            print('round', rnd, len(pick), 'headers', len(todo), 'units', len(bad), 'changed; %ds' % (time.time() - t0), flush=True)
            for u, w in bad[:6]: print('   ', u, w)
            if not bad: break
            jobs = [(u, h) for u, _ in bad for h in pick if u in D.get(h.casefold(), ())]
            blame = collections.Counter(h for (u, h), (_, w) in zip(jobs, ex.map(unihdr.test, [(u, single[h]) for u, h in jobs], chunksize=2)) if w)
            print('   blamed', blame.most_common(), flush=True)
            if not blame: blame = {h: 1 for u, _ in bad for h in list(pick) if u in D.get(h.casefold(), ()) and pick[h] == min(pick.values())} or {next(iter(pick)): 1}
            for h in blame: pick.pop(h, None)
            todo = sorted({u for u, _ in bad} | {u for h in blame for u in D.get(h.casefold(), ()) if u in us})
    Path(sys.argv[2]).write_text(json.dumps(pick, indent=1)); print(len(pick), 'headers replaceable:', pick)
