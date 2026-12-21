"""layout_auto.py OPS.json TAG "commit message" [--no-push] [--rounds N]: apply a batch of layout cleanup ops, prove it with
srcgate (--compile --srcgate-libs --checks --probe), revert only the ops that broke it, re-gate, and commit + push on a clean
gate. Prints one SRCGATE line per round and a final summary line; nothing else, so the caller spends no tokens on logs.

OPS.json: list of ops, applied in order:
  {"op": "move",   "from": REL, "to": REL}          (layout_move.py: file, banner, evidence key, srcgate lists, pch names)
  {"op": "delete", "path": REL}                       (layout_delete.py)
  {"op": "subst",  "files": [REL...], "pairs": [[old, new], ...]}   literal text replacement; files are repo-relative
REL = path under rebuild/2008-06/layout.
Blame: compile failures name their unit; each bodydiff function maps (via srcgate.map) to its provider object in the new link
and in the last clean link; unresolved symbols blame every delete op. An op is reverted when any unit it touched is blamed.
Revert = restore the touched files and the working-branch lists from the state before the batch (a snapshot taken first)."""
import json, re, shutil, subprocess, sys, tempfile
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[2]
L = ROOT / 'rebuild/2008-06/layout'; LK = ROOT / 'work/native-client/link'; SG = ROOT / 'out/one-build/srcgate'
LISTS = [LK / 'srcgate-order.txt', LK / 'srcgate-exclude.txt', LK / 'srcgate-pch.txt', L / 'evidence.json']
on = lambda rel: re.sub(r'[^\w.]', '_', rel) + '.obj'
fp = lambda t: ROOT / t if t.startswith(('rebuild/', 'work/')) else L / t   # op path: layout-relative, or repo-relative outside layout


def run(*a, **k):
    return subprocess.run(a, cwd=ROOT, capture_output=True, text=True, **k)


def touched(op):
    if op['op'] == 'move':
        return [op['from'], op['to']]
    if op['op'] == 'delete':
        return [op['path']]
    if op['op'] == 'merge':
        return [op['into'], op['from']]
    return [f[len('rebuild/2008-06/layout/'):] if f.startswith('rebuild/2008-06/layout/') else f for f in op['files']]


def shadowed(op):
    """a move into a folder holding a same-named header changes what the unit's quoted #includes resolve to"""
    if op['op'] != 'move':
        return None
    src, dst = L / op['from'], (L / op['to']).parent
    if not src.exists() or src.parent == dst:
        return None
    for i in re.findall(r'#\s*include\s+"([^"]+)"', src.read_bytes().decode('latin-1')):
        if (dst / i).exists() and not (src.parent / i).exists():
            return i
    return None


def apply(op):
    if op['op'] == 'move':
        run(sys.executable, str(HERE / 'layout_move.py'), op['from'], op['to'])
    elif op['op'] == 'delete':
        run(sys.executable, str(HERE / 'layout_delete.py'), op['path'])
    elif op['op'] == 'merge':
        run(sys.executable, str(HERE / 'layout_merge.py'), op['into'], op['from'])
    else:
        for f in op['files']:
            p = fp(f)
            b = p.read_bytes().decode('latin-1'); nb = b
            for o, n in op['pairs']:
                nb = nb.replace(o, n)
            if nb != b:
                p.write_bytes(nb.encode('latin-1'))


def gate(tag):
    out = SG / (tag + '.log')
    with open(out, 'w') as fh:
        subprocess.run([sys.executable, str(LK / 'srcgate.py'), tag, '--compile', '--srcgate-libs', '--checks', '--probe'],
                       cwd=ROOT, stdout=fh, stderr=subprocess.STDOUT, timeout=3500, env={**__import__('os').environ, 'SRCGATE_WORKERS': '6'})
    line = next((l for l in out.read_text(errors='ignore').splitlines() if l.startswith('SRCGATE')), 'SRCGATE %s none' % tag)
    v = dict(re.findall(r'(\w+)=(\S+)', line))
    ok = v.get('unresolved') == '0' and v.get('dups') == '0' and v.get('bdiff') == '0' and v.get('datascan') == '0' and 'PLAYSOLO_REGRESSION_PASS' in line
    return ok, v, line[:170]


def providers(tag):
    m = {}
    p = SG / tag / 'srcgate.map'
    if p.exists():
        for l in open(p, errors='ignore'):
            x = re.match(r'\s*000\d:[0-9a-f]{8}\s+(\S+)\s+[0-9a-f]{8}\s+.*?(\S+\.obj)\s*$', l)
            if x:
                m.setdefault(x[1], x[2])
    return m


def blamed_objs(tag, last):
    objs = set()
    rep = json.loads((SG / 'compile-layout/report.json').read_text())
    fs = rep.get('files', {})
    for k, v in (fs.items() if isinstance(fs, dict) else enumerate(fs)):
        if isinstance(v, dict) and not v.get('ok', True):
            s = str(v.get('source', k)).replace('\\', '/')
            if 'layout/' in s:
                objs.add(on(s.split('layout/', 1)[1]))
    bd = run(sys.executable, str(LK / 'bodydiff_check.py'), str(SG / tag / 'srcgate.exe'), str(SG / tag / 'srcgate.map'), timeout=1800).stdout
    new, old = providers(tag), providers(last) if last else {}
    for l in bd.splitlines():
        f = l.split('\t')
        if len(f) > 3 and '.dll' not in l:
            sym = next((s for s in new if s.startswith(f[1][:60])), None)
            objs.add(f[3])
            if sym and sym in old:
                objs.add(old[sym])
    return objs


def unresolved_owners(tag, last, live):
    """obj names of deleted units (from the last clean link) that define a symbol listed unresolved in TAG, or its canonical provider"""
    sys.path.insert(0, str(HERE)); import coff_compare as cc
    want = set()
    for l in (SG / tag / 'unresolved.tsv').read_text(errors='ignore').splitlines()[1:]:
        f = l.split('\t'); want.add(f[0]); f[2:3] and want.add(f[2])
    rsp = (SG / last / 'srcgate.rsp').read_text(errors='ignore')
    names = {on(op['path']) for op in live if op['op'] == 'delete'}
    out = set()
    for x in re.findall(r'"[^"]+\.obj"|\S+\.obj', rsp):
        x = x.strip('"')
        if Path(x).name in names:
            try:
                if any(s['name'] in want for s in cc.parse(Path(x))['symbols'] if s['storage'] == 2 and s['section'] > 0):
                    out.add(Path(x).name)
            except Exception:
                pass
    return out or names


def main():
    ops = json.loads(Path(sys.argv[1]).read_text()); tag = sys.argv[2]; msg = sys.argv[3]
    rounds = int(sys.argv[sys.argv.index('--rounds') + 1]) if '--rounds' in sys.argv else 3
    last = next((l.split()[1] for l in reversed((SG / 'last-clean.txt').read_text().splitlines())), None) if (SG / 'last-clean.txt').exists() else None
    snap = Path(tempfile.mkdtemp(prefix='layout_auto_'))
    for f in LISTS:
        shutil.copy(f, snap / f.name)
    files = {t for op in ops for t in touched(op)}
    for t in files:
        p = fp(t)
        if p.exists():
            (snap / 'files' / t).parent.mkdir(parents=True, exist_ok=True); shutil.copy(p, snap / 'files' / t)
    live = [op for op in ops if not shadowed(op)]
    for op in ops:
        if op not in live:
            print('AUTO skip (header shadowed in destination: %s): %s' % (shadowed(op), op['from']))
    for op in live:
        apply(op)
    for r in range(rounds):
        t = tag if r == 0 else '%s%c' % (tag, 'abcdefgh'[r])
        ok, v, line = gate(t)
        print(line, flush=True)
        if ok:
            (SG / 'last-clean.txt').open('a').write('clean %s\n' % t)
            if '--no-commit' not in sys.argv:
                run(sys.executable, str(HERE / 'layout_commit_disk.py'), '%s (srcgate %s clean, Play Solo pass)' % (msg, t))
                run('git', 'add', '-f', *[str(f.relative_to(ROOT)) for f in LISTS[:3]])
                run('git', 'commit', '-q', '-m', '%s: srcgate lists (%s clean)\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>' % (msg[:60], t))
                if '--no-push' not in sys.argv:
                    run('git', 'push', '-q', 'origin', 'refs/heads/layout/2008-06:refs/heads/layout/2008-06'); run('git', 'push', '-q', 'origin', 'HEAD')
            print('AUTO done: %d/%d ops kept, gate %s' % (len(live), len(ops), t)); return
        bad = blamed_objs(t, last)
        if v.get('unresolved', '0') != '0':
            bad |= unresolved_owners(t, last, live)
        drop = [op for op in live if any(on(x) in bad for x in touched(op))]
        if not drop:   # not attributable: bisect (revert the later half, keep the earlier half)
            drop = live[len(live) // 2:] if len(live) > 1 else list(live)
        # revert: restore everything to the snapshot, then re-apply the surviving ops (lists stay consistent)
        for op in reversed(live):
            for x in touched(op):
                p, s = fp(x), snap / 'files' / x
                if s.exists():
                    p.parent.mkdir(parents=True, exist_ok=True); shutil.copy(s, p)
                elif p.exists():
                    p.unlink()
        for f in LISTS:
            shutil.copy(snap / f.name, f)
        live = [op for op in live if op not in drop]
        for op in live:
            apply(op)
        print('AUTO reverted %d ops: %s' % (len(drop), ', '.join(Path(touched(o)[0]).name for o in drop)[:300]), flush=True)
    print('AUTO gave up after %d rounds; tree left with %d ops applied' % (rounds, len(live)))


if __name__ == '__main__':
    main()
