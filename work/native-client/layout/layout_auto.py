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
import json, os, re, shutil, subprocess, sys, tempfile
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[2]
WORKERS = os.environ.get('SRCGATE_WORKERS', str(min(16, max(6, (os.cpu_count() or 6) - 2))))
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
    if op['op'] == 'fold':
        return [op['into'], *op['from']]
    if op['op'] == 'text':
        return [op['into']]
    if op['op'] == 'split':
        return [op['into'], *[x['from'] for x in op['parts']]]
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
    _apply(op)
    if op.get('before'):      # link place that keeps the present copy of every shared inline (fold.differs)
        o = LISTS[0].read_text().split(); me = op['into'].replace('/', '_') + '.obj'; o.remove(me); o.insert(o.index(op['before']), me); LISTS[0].write_text('\n'.join(o) + '\n')


def _apply(op):
    if op['op'] == 'move':
        run(sys.executable, str(HERE / 'layout_move.py'), op['from'], op['to'])
    elif op['op'] == 'delete':
        run(sys.executable, str(HERE / 'layout_delete.py'), op['path'])
    elif op['op'] == 'merge':
        run(sys.executable, str(HERE / 'layout_merge.py'), op['into'], op['from'])
    elif op['op'] == 'text':
        (L / op['into']).write_bytes(Path(op['text']).read_bytes())
        if op.get('flags'):
            ev = json.loads((L / 'evidence.json').read_text(encoding='utf-8')); ev.setdefault('rebuild/2008-06/layout/' + op['into'], {}).setdefault('build', {})['flags'] = op['flags']
            (L / 'evidence.json').write_text(json.dumps(ev, indent=1), encoding='utf-8', newline='\r\n')
    elif op['op'] == 'split':
        for x in op['parts']:
            if x['rest']: (L / x['from']).write_bytes(Path(x['rest']).read_bytes())
        gone = [x['from'] for x in op['parts'] if not x['rest']]; q = {'into': op['into'], 'from': gone, 'text': op['text'], 'flags': op['flags']}
        if gone: t = Path(tempfile.mkdtemp()) / 'op.json'; t.write_text(json.dumps(q)); run(sys.executable, str(HERE / 'layout_fold.py'), str(t))
        else: (L / op['into']).write_bytes(Path(op['text']).read_bytes())
    elif op['op'] == 'fold':
        t = Path(tempfile.mkdtemp()) / 'op.json'; t.write_text(json.dumps(op)); run(sys.executable, str(HERE / 'layout_fold.py'), str(t))
    else:
        for f in op['files']:
            p = fp(f)
            b = p.read_bytes().decode('latin-1'); nb = b if b.endswith('\n') else b + '\n'
            if '\r\n' in b: op = dict(op, pairs=[[o.replace('\r\n', '\n').replace('\n', '\r\n'), n.replace('\r\n', '\n').replace('\n', '\r\n')] for o, n in op['pairs']])
            for o, n in op['pairs']:
                if o not in nb: print('AUTO subst matched nothing in', f, repr(o[:90]), flush=True)
                nb = nb.replace(o, n)
            if nb != b:
                p.write_bytes(nb.encode('latin-1'))


def gate(tag, compiled=False):
    out = SG / (tag + '.log')
    cflag = ['--layout-report', str(SG / 'compile-layout/report.json')] if compiled else ['--compile']
    with open(out, 'w') as fh:
        subprocess.run([sys.executable, str(LK / 'srcgate.py'), tag, *cflag, '--srcgate-libs', '--checks', '--probe', '--no-companion', '--fail-fast'],
                       cwd=ROOT, stdout=fh, stderr=subprocess.STDOUT, timeout=3500, env={**os.environ, 'SRCGATE_WORKERS': WORKERS})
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
    lk = SG / tag / 'link.log'
    for m in re.finditer(r'(\S+\.obj) : (?:warning LNK4006|error LNK2005).*? already defined in (\S+\.obj)', lk.read_text(errors='ignore') if lk.exists() else ''):
        objs |= set(m.groups())
    bd = run(sys.executable, str(LK / 'bodydiff_check.py'), str(SG / tag / 'srcgate.exe'), str(SG / tag / 'srcgate.map'), timeout=1800).stdout
    new, old = providers(tag), providers(last) if last else {}
    dsf = LK / 'rounds' / ('datascan-srcgate-%s.tsv' % tag)
    for l in (dsf.read_text(errors='ignore').splitlines() if dsf.exists() else []):
        f = l.split('\t')
        if len(f) > 4 and re.match(r'conflicting-mapping|bytes-differ|reloc-differ', f[4]):
            objs.add(f[1]); print('AUTO datascan', f[0][:80], f[1], f[4], flush=True)
            sym = next((s for s in old if s.startswith(f[0][:80])), None)
            if sym: objs.add(old[sym])
    for l in bd.splitlines():
        f = l.split('\t')
        if len(f) > 3 and '.dll' not in l:
            print('AUTO bdiff', l[:200], flush=True)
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


def compile_bad():
    """units whose compile failed in the last compile-layout report (obj names)."""
    rep = json.loads((SG / 'compile-layout/report.json').read_text()); fs = rep.get('files', {}); bad = set()
    for k, v in (fs.items() if isinstance(fs, dict) else enumerate(fs)):
        if isinstance(v, dict) and not v.get('ok', True):
            s = str(v.get('source', k)).replace('\\', '/')
            bad.add(on(s.split('layout/', 1)[1] if 'layout/' in s else s))
    return bad


def precompile(live, snap):
    """compile-only screen: ~1-2 min per round instead of a full ~8 min gate; reverts ops whose unit fails to compile."""
    for _ in range(6):
        with open(SG / 'precompile.log', 'w') as fh:
            subprocess.run([sys.executable, str(LK / 'srcgate_compile.py')], cwd=ROOT, stdout=fh, stderr=subprocess.STDOUT, timeout=3000,
                           env={**os.environ, 'SRCGATE_WORKERS': WORKERS})
        bad = compile_bad()
        drop = [op for op in live if any(on(x) in bad for x in touched(op))]
        if not drop:
            return live
        live = revert(live, drop, snap)
        print('AUTO precompile reverted %d ops: %s' % (len(drop), ', '.join(Path(touched(o)[0]).name for o in drop)[:300]), flush=True)
    return live


def strong(rels):
    """plain and no-duplicates function definitions of each unit's present object"""
    import fold; r = {}
    for x in rels:
        q = fold.OBJ / on(x)
        r[x] = {n for n, v in fold.Coff(q).funcs().items() if v[1] < 2} if (L / x).exists() and q.exists() else set()
    return r


def together(live, drop, was, now):
    """drop plus every op that took a function from, or gave one to, an op in it: half a move is a duplicate or a missing symbol"""
    out = {x: was[x] - now[x] for x in was}; into = {x: now[x] - was[x] for x in was}; todo = {x for op in drop for x in touched(op)}; seen = set()
    while todo:
        a = todo.pop(); seen.add(a)
        for b in was:
            if b not in seen and a in was and (out[a] & into[b] or into[a] & out[b]): todo |= {x for op in live if b in touched(op) for x in touched(op)} - seen
    return [op for op in live if op in drop or set(touched(op)) & seen]


def revert(live, drop, snap):
    # restore everything to the snapshot, then re-apply the surviving ops (lists stay consistent)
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
    return live


def coffhash(b):
    # hash of a COFF object ignoring .debug sections, timestamp and symbol-table indices (line numbers/paths change with comments)
    import hashlib, struct
    nsec, symptr, nsyms = struct.unpack_from('<HxxxxII', b, 2)[0], struct.unpack_from('<I', b, 8)[0], struct.unpack_from('<I', b, 12)[0]
    strtab = symptr + 18 * nsyms
    def sname(i):
        o = symptr + 18 * i
        if b[o:o+4] == b'\0\0\0\0': n = struct.unpack_from('<I', b, o + 4)[0]; e = b.index(b'\0', strtab + n); return bytes(b[strtab+n:e])
        return bytes(b[o:o+8]).rstrip(b'\0')
    h = hashlib.sha1()
    for s in range(nsec):
        o = 20 + 40 * s
        name = bytes(b[o:o+8]); rsz, rptr, relp = struct.unpack_from('<IIII', b, o + 16)[0:1][0], struct.unpack_from('<I', b, o + 20)[0], struct.unpack_from('<I', b, o + 24)[0]
        nrel = struct.unpack_from('<H', b, o + 32)[0]; chars = struct.unpack_from('<I', b, o + 36)[0]
        if name.startswith(b'.debug'): continue
        h.update(name + struct.pack('<II', rsz, chars)); h.update(bytes(b[rptr:rptr+rsz]) if rptr else b'')
        for r in range(nrel):
            ro = relp + 10 * r; va, si, ty = struct.unpack_from('<IIH', b, ro)
            h.update(struct.pack('<IH', va, ty) + sname(si))
    for i in range(nsyms):
        o = symptr + 18 * i
        sc = b[o + 16]
        if sc == 2: h.update(sname(i))   # external symbols
    return h.hexdigest()


def undefs(skip=()):
    # {obj: set(undefined external symbols)}, {defined external symbols}
    import struct
    u, d = {}, set()
    for f in (SG / 'compile-layout' / 'obj').glob('*.obj'):
        if f.name in skip: continue      # objects of deleted units stay on disk
        b = f.read_bytes(); symptr, nsyms = struct.unpack_from('<II', b, 8); strtab = symptr + 18 * nsyms
        s = set(); i = 0
        while i < nsyms:
            o = symptr + 18 * i; sec = struct.unpack_from('<h', b, o + 12)[0]; sc = b[o + 16]
            if b[o:o+4] == b'\0\0\0\0':
                n = struct.unpack_from('<I', b, o + 4)[0]; nm = bytes(b[strtab+n:b.index(b'\0', strtab+n)])
            else: nm = bytes(b[o:o+8]).rstrip(b'\0')
            if sc == 2:
                if sec == 0: s.add(nm)
                else: d.add(nm)
            i += 1 + b[o + 17]
        u[f.name] = s
    return u, d


def objhashes():
    h = {}
    for f in (SG / 'compile-layout' / 'obj').glob('*.obj'):
        h[f.name] = coffhash(f.read_bytes())
    return h


def prune(keep=3):
    """gate outputs are ~100 MB each: keep the newest few of this tool's own numbered tags (n9540 on)"""
    tag = lambda n: (lambda m: int(m[1]) if m and int(m[1]) >= 9540 else None)(re.match(r'(?:srcgate-)?n(\d+)[a-h]?(?:\.(?:exe|map))?$', n))
    ds = [p for p in SG.iterdir() if p.is_dir() and tag(p.name)]; fs = [p for p in (ROOT / 'out/one-build/run').iterdir() if p.is_file() and tag(p.name)]
    last = {l.split()[1] for l in (SG / 'last-clean.txt').read_text().splitlines()[-2:]}
    old = [t for t in sorted({tag(p.name) for p in ds + fs}, reverse=True)][keep:]
    for p in ds + fs:
        if tag(p.name) in old and p.name not in last and not any(x in p.name for x in last):
            shutil.rmtree(p, ignore_errors=True) if p.is_dir() else p.unlink()


def restore_aliases(live):
    """A reverted file may need the linker aliases the batch dropped with it: put them back (an alias nothing uses is harmless)."""
    la = 'client/app/util/LinkerAliases.cpp'; p = ROOT / 'rebuild/2008-06/layout' / la
    if not p.exists(): return
    t = p.read_bytes().decode('latin-1')
    back = [a for op in live if op['op'] == 'subst' and la in op['files'] for a, b in op['pairs'] if not b and a.startswith('#pragma comment(linker') and a.strip() not in t]
    if back: p.write_bytes((t.rstrip() + '\n' + ''.join(back)).replace('\r\n', '\n').replace('\n', '\r\n' if '\r\n' in t else '\n').encode('latin-1'))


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
    fast = '--objfast' in sys.argv
    before = objhashes() if fast else None
    u0, d0 = undefs()
    miss0 = set().union(*u0.values()) - d0
    units = {x for op in live for x in touched(op) if x.endswith('.cpp') and not x.startswith(('rebuild/', 'work/'))}; was = strong(units)
    for op in live:
        apply(op)
    if '--no-precompile' not in sys.argv:
        live = precompile(live, snap)
    u1, d1 = undefs({on(op['path']) for op in live if op['op'] == 'delete'})
    last = max((ROOT / 'out/one-build/run').glob('srcgate-n*.map'), key=lambda q: q.stat().st_mtime)      # library modules and imports define symbols too
    d1 |= {l.split()[1].encode('latin-1') for l in open(last, errors='ignore') if re.search(r'\s\w[\w-]*:[^\\/\s]+\.(obj|dll)$', l.rstrip()) and len(l.split()) > 3}
    d1 |= {m.encode() for m in re.findall(r'/alternatename:([^=\s"]+)=', (L / 'client/app/util/LinkerAliases.cpp').read_text(encoding='latin-1') if (L / 'client/app/util/LinkerAliases.cpp').exists() else '')}
    new = {n: s - d1 - miss0 for n, s in u1.items()}
    bad = {n for n, s in new.items() if any(not x.startswith(b'__imp__') for x in s)}      # a missing C import still fails at the link
    if bad:
        drop = [op for op in live if any(on(x) in bad for x in touched(op))]
        print('AUTO undef screen: %d objs with new unresolved symbols, e.g. %s' % (len(bad), sorted(next(iter(new[n] for n in bad)))[:2]), flush=True)
        if drop:
            live = revert(live, drop, snap)
            print('AUTO undef reverted %d ops: %s' % (len(drop), ', '.join(Path(touched(o)[0]).name for o in drop)[:300]), flush=True)
            run(sys.executable, str(LK / 'srcgate_compile.py'))
    if fast and live:
        run(sys.executable, str(LK / 'srcgate_compile.py'))
        after = objhashes()
        diff = sorted(k for k in set(before) | set(after) if before.get(k) != after.get(k))
        print('AUTO objfast: %d units differ' % len(diff), flush=True)
        if not diff:   # every object identical => link, bdiff, datascan, probe are unchanged; skip the gate
            (SG / 'last-clean.txt').open('a').write('clean %s-objfast\n' % tag)
            run(sys.executable, str(HERE / 'layout_commit_disk.py'), '%s (objects identical to srcgate clean, no gate needed)' % msg)
            if '--no-push' not in sys.argv:
                run('git', 'push', '-q', 'origin', 'refs/heads/layout/2008-06:refs/heads/layout/2008-06')
            print('AUTO done: %d/%d ops kept, objfast %s' % (len(live), len(ops), tag)); return
    compiled = '--no-precompile' not in sys.argv; now = strong(units)
    for r in range(rounds):
        t = tag if r == 0 else '%s%c' % (tag, 'abcdefgh'[r])
        ok, v, line = gate(t, compiled=compiled and r == 0)
        print(line, flush=True)
        if ok:
            (SG / 'last-clean.txt').open('a').write('clean %s\n' % t)
            if '--no-commit' not in sys.argv:
                run(sys.executable, str(HERE / 'layout_commit_disk.py'), '%s (srcgate %s clean, Play Solo pass)' % (msg, t))
                run('git', 'add', '-f', *[str(f.relative_to(ROOT)) for f in LISTS[:3]])
                run('git', 'commit', '-q', '-m', '%s: srcgate lists (%s clean)\n\nCo-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>' % (msg[:60], t))
                if '--no-push' not in sys.argv:
                    run('git', 'push', '-q', 'origin', 'refs/heads/layout/2008-06:refs/heads/layout/2008-06'); run('git', 'push', '-q', 'origin', 'HEAD')
            prune(); print('AUTO done: %d/%d ops kept, gate %s' % (len(live), len(ops), t)); return
        bad = blamed_objs(t, last)
        if v.get('unresolved', '0') != '0':
            bad |= unresolved_owners(t, last, live)
        drop = [op for op in live if any(on(x) in bad for x in touched(op))]
        if not drop:   # not attributable: bisect (revert the later half, keep the earlier half)
            drop = live[len(live) // 2:] if len(live) > 1 else list(live)
        drop = together(live, drop, was, now)
        live = revert(live, drop, snap); restore_aliases(live)
        print('AUTO reverted %d ops: %s' % (len(drop), ', '.join(Path(touched(o)[0]).name for o in drop)[:300]), flush=True)
    print('AUTO gave up after %d rounds; tree left with %d ops applied' % (rounds, len(live)))


if __name__ == '__main__':
    main()
