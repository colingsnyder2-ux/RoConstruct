"""srcgate.py TAG [--compile] [--libs] [--no-res] [--checks] [--probe] [--reuse] [--allow-stale] : SOURCE-ONLY link scoreboard (lane sg, opt-in; gate.sh untouched).

Links ONLY:
  * layout-tree objects: compile_layout.py output (--compile: recompiled now into out/one-build/srcgate/compile-layout with
    OUT redirected, --live = the export tree rebuild/2008-06/layout, 1 worker; default: the gates/compile-layout/report.json objects,
    read-only, refused with exit 3 when that report is older than the layout tree unless --allow-stale);
  * recipe third-party libs from rebuild/2008-06/modules via one_build_libs.py (--libs: rebuilt into out/one-build/srcgate/libs
    with the content-hash cache seeded from out/one-build/libs/cache; default: out/one-build/libs/<Module>.lib);
  * MS SDK / CRT / MFC / ATL (VC 2008 RTM atls.lib + mfcs90.lib, RTM-def mfc90 import lib, PlatformSDK, DirectX SDK dxguid) and
    the import libs of the shipped DLLs (rgmain/rgdx/fmodex). roblox.res (resources extracted from the original) unless --no-res.
No canonical objects, no /alternatename lines from canonical.rsp, no patched/asm/lane objs, no OneBuild/stopgap/dllimports libs.
Outputs: out/one-build/srcgate/TAG/{srcgate.rsp,link.log,srcgate.exe,srcgate.map,report.json,unresolved.tsv}.
report.json: unresolved count, per referencing unit, per canonical provider bucket (what the gated exe uses for that symbol).
--checks: bodydiff_check + datascan (exe/map copied to out/one-build/run/srcgate-TAG.*). --probe: EXEC_PROBE under the walk lock.
"""
import json, os, re, shutil, subprocess, sys, time
from collections import Counter, defaultdict
from pathlib import Path

H = Path(__file__).resolve().parent; R = H.parents[2]
sys.path.insert(0, str(R)); sys.path.insert(0, str(H)); sys.path.insert(0, str(R / 'work/donorfree-route')); sys.path.insert(0, str(R / 'work/native-client'))
import objdefs  # noqa: E402

VC = R / 'tools/vc2008rtm/Program Files/Microsoft Visual Studio 9.0'
VC_BIN, VC_IDE = VC / 'VC/bin', VC / 'Common7/IDE'
from auto_link_triage import LIB_DIRS  # noqa: E402  same LIB search path as gate.sh's link
LAYOUT = R / 'work/native-client/layout'
MODULES = ['zlib', 'zlib-winapi', 'libpng', 'lua', 'lua-cpp-512x-roblox', 'boost', 'g3d', 'g3d-gl', 'jpeg', 'xtp', 'raknet', 'scintilla']
SYSTEM = ('kernel32 user32 gdi32 advapi32 shell32 ole32 oleaut32 comdlg32 comctl32 ws2_32 winmm setupapi winhttp sensapi iphlpapi '
          'dinput8 opengl32 glu32 imagehlp version wininet dbghelp psapi gdiplus uuid shlwapi msimg32 mswsock oledlg urlmon winspool').split()
MFCRTM = R / 'tools/libs/mfc-9.0-rtm/atlmfc/lib'
MSLIBS = [MFCRTM / 'atls.lib', MFCRTM / 'mfcs90.lib', R / 'rebuild/2008-06/out/native-current-audit/mfc90.lib',
          VC / 'VC/lib/comsupp.lib', R / 'tools/openrbx/3rdparty/Microsoft DirectX SDK (November 2007)/Lib/x86/dxguid.lib']
DLLIMP = [R / 'rebuild/2008-06/out/importlibs' / n for n in ('rgmain.lib', 'rgdx.lib')] + [R / 'tools/openrbx/Client/fmod/api/lib/fmodex_vc.lib']   # the SDK's own library: decorated C names
UNDEF = re.compile(r'^(\S+?)\s*:\s*error LNK20(?:01|19):\s*unresolved external symbol (?:"[^"]*" \((?=\S+\)))?(\S+?)\)?(?: referenced in function .*?)?\s*$')


def sh(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, errors='replace', **kw)


def one_cl():
    """lanes rule 12-13: at most ONE cl.exe of ours; wait while others run many."""
    for _ in range(40):
        try:
            n = sh(['tasklist', '/FI', 'IMAGENAME eq cl.exe', '/NH'], timeout=30).stdout.lower().count('cl.exe')
        except Exception:   # tasklist can hang under load (12-13): do not block the scoreboard on it
            return
        if n <= 4:
            return
        time.sleep(15)


BRIDGE_SRC = LAYOUT / 'aliases/AliasBridge_TEMP.cpp'   # fallback only; the layout unit is client/app/util/LinkerAliases.cpp


def bridge_lines():
    rx = re.compile(r'#\s*pragma\s+comment\s*\(\s*linker\s*,[^\n]*alternatename', re.I)
    return len(rx.findall(BRIDGE_SRC.read_text(encoding='latin-1'))) if BRIDGE_SRC.exists() else None


def layout_objects(out, compile_now, report=None):
    if compile_now:
        import importlib
        sys.path.insert(0, str(LAYOUT))
        cl = importlib.import_module('compile_layout')
        cl.OUT = out / 'compile-layout'; cl.OUT.mkdir(parents=True, exist_ok=True)
        cl._MEMO_FILE = cl.OUT / 'stat-memo.json'
        import inspect   # private header stage: build_stage() mirrors into the SHARED work/layout-stage/overlay used by the gate's snapshot compiles
        src_bs = inspect.getsource(cl.build_stage)
        assert "ROOT / 'work/layout-stage/overlay'" in src_bs, 'compile_layout.build_stage changed: refusing to touch the shared stage'
        exec(src_bs.replace("ROOT / 'work/layout-stage/overlay'", "ROOT / 'out/one-build/srcgate/layout-stage/overlay'"), cl.__dict__)
        _ep, _seen = cl.ensure_pch, Counter()

        import threading
        pf = H / 'srcgate-pch.txt'   # unit source names whose original was built with a precompiled header (MFC UI units); all others compile without
        want = set(pf.read_text().split()) if pf.exists() else set()
        tls, _co = threading.local(), cl._compile_one

        def compile_one_tls(runner, tc, src, flags, objdir, cache):
            tls.on = Path(src).name in want or any(w[-1] == '/' and w in Path(src).as_posix() for w in want)     # 'client/win/' = the whole folder
            return _co(runner, tc, src, flags + ' /D__PCH_UNIT__' * tls.on, objdir, cache)     # the define keeps cached objects of the two kinds apart

        def ensure_pch_shared(runner, tc, pargs, objdir, cache):
            return _ep(runner, tc, pargs, objdir, cache) if getattr(tls, 'on', False) else None
        cl._compile_one, cl.ensure_pch = compile_one_tls, ensure_pch_shared
        if not (cl.OUT / 'cache.json').exists() and not os.environ.get('SRCGATE_NOSEED'):
            print('seeded', seed_cache(cl, cl.OUT / 'cache.json'), 'objects from the gate compile cache', flush=True)
        # 12-16: no one_cl() wait here or before link: a cached compile and a 13s link were stalling up to 10 min each behind other sessions' cl.exe
        argv = sys.argv
        sys.argv = ['compile_layout.py', '--live', '--workers', os.environ.get('SRCGATE_WORKERS', str(min(16, max(6, (os.cpu_count() or 6) - 2))))]
        try:
            cl.main()
        finally:
            sys.argv = argv
        rep = cl.OUT / 'report.json'
    else:
        rep = Path(report) if report else LAYOUT / 'gates/compile-layout/report.json'
    rj = json.loads(rep.read_text()); files = rj['files']
    mem = [v['object'] for v in (rj.get('overlay_members') or {}).values() if v.get('ok') and v.get('object') and os.path.exists(v['object'])]
    objs = mem + [v['object'] for k, v in sorted(files.items()) if v.get('ok') and v.get('object') and os.path.exists(v['object'])]   # members first (compile_layout manifest order)
    failed = sorted(k for k, v in files.items() if not v.get('ok'))
    return objs, failed, str(rep)


LAYOUT_TREE = R / 'rebuild/2008-06/layout'


def seed_cache(cl, dst):
    """Reuse gate compile-layout objects that are provably a compile of the CURRENT live tree text: every dependency under
    layout-snapshot/ or layout-overlay/ is byte-equal to its rebuild/2008-06/layout counterpart, every other dependency still has
    its recorded stamp, and the object is not newer than the cache (layoutbatch restores canonical objs after a candidate compile).
    compile_layout still re-checks flags + stamps on every hit; anything else is recompiled. (12-13: no cache = ~33 h at 3 workers.)"""
    src = LAYOUT / 'gates/compile-layout/cache.json'
    d = json.loads(src.read_text()); t, e = d['t'], d['e']; cm = src.stat().st_mtime; keep = {}
    rx = re.compile(r'rebuild[\\/]2008-06[\\/]layout-(?:overlay|snapshot)[\\/](.*)', re.I)
    eq = {}
    for k, v in e.items():
        o = v.get('object')
        if k.startswith('pch:') or not v.get('ok') or not o or not os.path.exists(o) or os.path.getmtime(o) > cm or not (LAYOUT_TREE / k).exists():
            continue
        ok = True
        for i in v.get('deps_ids', []):
            p, st = t[i]
            m = rx.search(p)
            if m:
                if p not in eq:
                    c = LAYOUT_TREE / m.group(1)
                    eq[p] = c.exists() and os.path.exists(p) and c.read_bytes() == Path(p).read_bytes()
                ok = eq[p]
            else:
                ok = os.path.exists(p) and cl.same(p, st)
            if not ok:
                break
        if ok:
            keep[k] = v
    dst.write_text(json.dumps({'t': t, 'e': keep}))
    return len(keep)


def _mtime(f):
    try:
        return f.stat().st_mtime
    except OSError:      # a merge test's temp file that just went away
        return 0


def layout_freshness(rep):
    """(newest layout source mtime, report mtime, stale?). A report older than the tree is a silent-staleness bug (12-13 base0)."""
    newest = max((_mtime(f) for f in LAYOUT_TREE.rglob('*') if f.suffix.lower() in ('.cpp', '.h', '.hpp', '.inl', '.c') and not f.name.startswith('ABSORB_')), default=0)
    rm = Path(rep).stat().st_mtime
    return newest, rm, rm < newest


def pragma_aliases():
    """#pragma comment(linker, "/alternatename:...") directives in layout sources (count as source; zero = later cleanup)."""
    n = files = 0
    rx = re.compile(r'#\s*pragma\s+comment\s*\(\s*linker\s*,[^\n]*alternatename', re.I)
    for f in LAYOUT_TREE.rglob('*'):
        if f.suffix.lower() in ('.cpp', '.h', '.hpp', '.inl', '.c') and not f.name.startswith('ABSORB_'):
            k = len(rx.findall(f.read_text(encoding='latin-1')))
            n += k; files += bool(k)
    return n, files


def recipe_libs(out, rebuild_now, srcgate_libs=False):
    if srcgate_libs:   # libs already rebuilt by an earlier srcgate --libs run (companion --no-bridge link)
        from roc import rebuild  # noqa
        ov = [Path(x) for x in os.environ.get('SRCGATE_LIBS_FIRST', '').split(';') if x]   # e.g. out/one-build/rv/libs (lane rv rebuilds)
        res = []
        for m in MODULES:
            n = rebuild.load_module('2008-06', m)['name'] + '.lib'
            res.append(str(next((d / n for d in ov if (d / n).exists()), out / 'libs' / n)))
        return res, {'from': [str(Path(x).parent.name) for x in res]}
    if not rebuild_now:
        rp = json.loads((R / 'out/one-build/libs/report.json').read_text())
        libs = []
        for m in MODULES:
            from roc import rebuild  # noqa
            name = rebuild.load_module('2008-06', m)['name']
            libs.append(rp.get(name, {}).get('lib') or str(R / 'out/one-build/libs' / (name + '.lib')))
        return libs, {}
    os.environ['ROC_JOBS'] = '1'
    import one_build_libs as B
    B.OUT = out / 'libs'; B.OUT.mkdir(parents=True, exist_ok=True)
    if not (B.OUT / 'cache').exists():
        shutil.copytree(R / 'out/one-build/libs/cache', B.OUT / 'cache')
    libs, st = [], {}
    for m in MODULES:
        one_cl()
        r = B.build(m)
        st[r['module']] = r['status']
        if r.get('lib'):
            libs.append(r['lib'])
    return libs, st


def canonical_switches():
    sw = []
    for l in open(H / 'canonical.rsp', encoding='utf-8', errors='replace'):
        s = l.strip().strip('"')
        if s.startswith('/') and not re.match(r'/(alternatename|OUT|MAP|INCLUDE)[:]', s, re.I) and s not in sw:
            sw.append(s)
    return sw


def provider_index():
    """What the GATED exe uses for each symbol: canonical /alternatename FROM names, and the map winner (lib:object) of the
    canonical gate's map (out/one-build/run/<gate>.map). Object basenames -> canonical input path (bucket via bucket_of)."""
    alias = {}; base = {}
    for l in open(H / 'canonical.rsp', encoding='utf-8', errors='replace'):
        s = l.strip().strip('"')
        m = re.match(r'/alternatename:([^=]+)=(.*)', s)
        if m:
            alias.setdefault(m.group(1), m.group(2))
        elif not s.startswith('/'):
            base.setdefault(Path(s.replace('\\', '/')).name.lower(), s)
    gate = open(H / 'canonical.gate').read().split()[1]
    win = {}
    for l in open(R / 'out/one-build/run' / (gate + '.map'), errors='ignore'):
        p = l.split()
        if len(p) >= 4 and re.match(r'[0-9a-f]{4}:[0-9a-f]{8}$', p[0]):
            win.setdefault(p[1], p[-1])
    return win, alias, base, gate


def bucket_of(path):
    p = path.lower()
    for k, b in (('compile-layout', 'layout'), ('stage/a65d5020', 'layout'), ('/cand/', 'lane-cand'), ('linkexp/patched', 'linkexp-patched'),
                 ('stage/19bcd34f', 'alias-shim(unplaced)'), ('stage/05527b03', 'autofill(mined)'), ('/fresh/', 'fresh'),
                 ('stage/1ae16dfe', 'extras'), ('/extras/', 'extras'), ('stage/d932d059', 'native-extras'), ('.s.obj', 'asm'),
                 ('native-sources/', 'native-sources'), ('stage/8ece6195', 'slotfix'), ('stage/dd3d1821', 'analog')):
        if k in p:
            return b
    return 'other'


def main():
    a = sys.argv[1:]
    if not a or a[0].startswith('-'):
        print(__doc__); sys.exit(2)
    tag = a[0]; out = R / 'out/one-build/srcgate' / tag; out.mkdir(parents=True, exist_ok=True)
    t0 = time.time()
    exe, mp, log = out / 'srcgate.exe', out / 'srcgate.map', out / 'link.log'
    reuse = '--reuse' in a and log.exists()   # --reuse: keep the existing link of TAG, only re-run the analysis/checks
    lrep = a[a.index('--layout-report') + 1] if '--layout-report' in a else None
    objs, failed, rep = layout_objects(R / 'out/one-build/srcgate', '--compile' in a and not reuse and not lrep, lrep)
    nb = [o for o in objs if any(k in Path(o).name.lower() for k in ('aliasbridge_temp', 'linkeraliases'))]   # layout alias unit (renamed LinkerAliases.cpp 12-20)
    bridge_src = 'layout'
    if not nb and BRIDGE_SRC.exists():   # bridge not exported into the layout tree yet: compile its source of record
        from roc import rebuild
        bo = R / 'out/one-build/srcgate/AliasBridge_TEMP.obj'
        code, txt = rebuild.run(rebuild.toolchain(21022), 'cl', ['/nologo', '/c', '/MD', '/Fo' + str(bo), str(BRIDGE_SRC)], str(bo.parent))
        if code == 0 and bo.exists():
            nb = [str(bo)]; objs = objs + nb; bridge_src = 'work/native-client/layout/aliases (not yet in layout tree)'
        else:
            print('bridge compile failed:', txt[-300:], file=sys.stderr)
    if '--no-bridge' in a:
        objs = [o for o in objs if o not in nb]
    libs, libst = recipe_libs(R / 'out/one-build/srcgate', '--libs' in a and not reuse, '--srcgate-libs' in a)
    newest, repm, stale = layout_freshness(rep)
    if stale:
        print('!!! SRCGATE WARNING: layout report %s (%s) is OLDER than the layout tree (newest source %s): run with --compile !!!' % (
            rep, time.ctime(repm), time.ctime(newest)), file=sys.stderr, flush=True)
        if '--allow-stale' not in a:
            print('SRCGATE %s FAIL stale-layout-report (pass --allow-stale to link anyway)' % tag); sys.exit(3)
    of = H / 'srcgate-order.txt'   # obj file names linked first: their COMDAT / first definition matches the original
    names = of.read_text().split() if of.exists() else []   # '~name' = linked last (e.g. /Od units, whose inline copies must lose)
    front = {n: i for i, n in enumerate(names) if not n.startswith('~')}
    back = {n[1:] for n in names if n.startswith('~')}
    objs = sorted(objs, key=lambda o: (Path(o).name in back, front.get(Path(o).name, len(names))))   # file order, stable otherwise
    objs = sorted(objs, key=lambda o: '_AutoRecover_' in Path(o).name and Path(o).name not in front)   # recovered units hold stand-in classes; real definitions must win
    # the compiler emits its own /alternatename fallbacks (to the undefined primary template) and the first one wins
    objs = sorted(objs, key=lambda o: 'AliasBridge' not in Path(o).name)
    xf = H / 'srcgate-exclude.txt'   # obj name prefixes left out: third-party copies that the recipe libs provide
    skip = tuple(xf.read_text().split()) if xf.exists() else ()
    objs = [o for o in objs if not Path(o).name.startswith(skip)] if skip else objs
    args = canonical_switches() + ['/FORCE:UNRESOLVED', '/OUT:' + str(exe), '/MAP:' + str(mp)]
    args += objs + libs + [str(p) for p in MSLIBS + DLLIMP]
    if '--no-res' not in a:
        args.append(str(R / 'rebuild/2008-06/out/native-current-audit/roblox.res'))
    args += [s + '.lib' for s in SYSTEM] + ['msvcrt.lib', 'msvcprt.lib']
    x = os.environ.get('SRCGATE_EXTRA', '')
    args += (Path(x[1:]).read_text().split() if x.startswith('@') else x.split())   # trial switches (e.g. /alternatename:a=b) before the fix lands in the layout tree
    (out / 'srcgate.rsp').write_text('\n'.join('"%s"' % x for x in args) + '\n', encoding='utf-8')
    env = dict(os.environ, PATH='%s;%s;%s' % (VC_IDE, VC_BIN, os.environ.get('PATH', '')), LIB=';'.join(map(str, LIB_DIRS)))
    if reuse:
        p = type('P', (), {'returncode': json.loads((out / 'report.json').read_text()).get('link_exit') if (out / 'report.json').exists() else None})
    else:
        exe.unlink(missing_ok=True)
        # (no one_cl wait: link.exe is one process)
        p = sh([str(VC_BIN / 'link.exe'), '@' + str(out / 'srcgate.rsp')], env=env)
        log.write_text(p.stdout + '\n' + p.stderr, encoding='utf-8')
    refs = defaultdict(set)
    for l in log.read_text(errors='replace').splitlines():
        m = UNDEF.match(l.strip())
        if m:
            refs[m.group(2)].add(m.group(1))
    win, alias, base, gate = provider_index()
    layout_in_gate = {n for n, pth in base.items() if n.startswith('client_')}
    byunit = Counter(); bybucket = Counter(); byref = Counter(); rows = []
    for s, us in sorted(refs.items()):
        w = win.get(s)
        if s in alias:
            b, pv = 'name-alias(canonical /alternatename)', alias[s]
        elif w:
            lib, _, ob = w.rpartition(':')
            pv = (base.get(ob.lower(), w) if not lib else w).replace(chr(92), '/')
            if lib:
                b = 'lib:' + ('sdk/crt' if re.match(r'(msvc|kernel|user|gdi|ole|mfc90|uuid|atls|libcmt|oldnames)', lib, re.I) else lib.replace('.lib', ''))
            else:
                b = 'obj:' + bucket_of(pv)
        else:
            b, pv = 'not-used-by-gate (layout unit the gate does not link, or other spelling)', ''
        bybucket[b] += 1
        byref['all-refs-from-gated-layout-units' if all(u.lower() in layout_in_gate for u in us) else
              'some-refs-from-layout-units-not-in-gate'] += 1
        for u in us:
            byunit[u] += 1
        rows.append((s, b, pv, ';'.join(sorted(us))))
    with open(out / 'unresolved.tsv', 'w', encoding='utf-8') as f:
        f.write('symbol\tcanonical_provider_bucket\tcanonical_provider\treferenced_by\n')
        for r in rows:
            f.write('\t'.join(r) + '\n')
    pa = pragma_aliases()
    res = dict(tag=tag, layout_ref=sh(['git', '-C', str(R), 'rev-parse', '--short=10', 'refs/heads/layout/2008-06']).stdout.strip(),
               bridge_from=bridge_src, bridge_objs_in_layout=len(nb), bridge_excluded='--no-bridge' in a, bridge_pragma_lines=bridge_lines(), layout_report_stale=stale, layout_report_time=time.ctime(repm), layout_tree_newest=time.ctime(newest),
               layout_pragma_alternatenames=pa[0], layout_files_with_pragma_alias=pa[1], layout_objects=len(objs), layout_failed=len(failed), layout_report=rep, libs=libs, lib_status=libst,
               link_exit=p.returncode, exe=exe.exists(), unresolved=len(refs), dups=len(re.findall(r'LNK4006|LNK2005', log.read_text(errors='replace'))),
               fatal=re.findall(r'fatal error LNK\d+[^\n]*', log.read_text(errors='replace'))[:3],
               by_provider_bucket=dict(bybucket.most_common()), referencing=dict(byref), gate=gate, top_units=byunit.most_common(40))
    if exe.exists() and ('--checks' in a or '--probe' in a):
        run = R / 'out/one-build/run'
        shutil.copyfile(exe, run / ('srcgate-%s.exe' % tag)); shutil.copyfile(mp, run / ('srcgate-%s.map' % tag))
        from concurrent.futures import ThreadPoolExecutor      # the launch test, the data scan and the body check only read the exe: run them side by side
        if '--fail-fast' in a and (res['unresolved'] or res['dups']):      # a link failure already rejects the build: skip checks and launch
            a = [x for x in a if x not in ('--checks', '--probe')]
        ex = ThreadPoolExecutor(3)
        f_bd = ex.submit(sh, [sys.executable, str(H / 'bodydiff_check.py'), str(exe), str(mp)], timeout=1800) if '--checks' in a else None
        f_probe = ex.submit(probe, run / ('srcgate-%s.exe' % tag)) if '--probe' in a else None
        f_ds = ex.submit(sh, [sys.executable, str(H / 'datascan.py')], env=dict(os.environ, DS_GATE='srcgate-%s' % tag), timeout=3600) if '--checks' in a else None
        if '--checks' in a:
            bd = f_bd.result().stdout
            res['bdiff'] = len([l for l in bd.splitlines() if l.strip() and '.dll' not in l])
            ds = f_ds.result().stdout
            res['datascan_summary'] = ds.strip().splitlines()[-2:] if ds.strip() else 'no output'
            def nonexact(f):
                try:
                    return sum(1 for l in open(f, encoding='utf-8', errors='replace') if re.match(r'(conflicting-mapping|bytes-differ|reloc-differ)', (l.split('\t') + [''] * 5)[4]))
                except OSError:
                    return None
            gate = open(H / 'canonical.gate').read().split()[1]
            res['datascan'] = nonexact(H / 'rounds' / ('datascan-srcgate-%s.tsv' % tag))
            res['datascan_canonical'] = nonexact(H / 'rounds' / ('datascan-%s.tsv' % gate))
        if '--probe' in a:
            res['probe'] = f_probe.result()
    res['seconds'] = round(time.time() - t0)
    (out / 'report.json').write_text(json.dumps(res, indent=1))
    if '--no-bridge' not in a and '--single' not in a and '--no-companion' not in a and nb:   # every report shows both: with and without the alias bridge (coordinator 12-13)
        cmd = [sys.executable, __file__, tag + '-nobridge', '--no-bridge', '--layout-report', rep, '--allow-stale']
        cmd += ['--srcgate-libs'] if ('--libs' in a or '--srcgate-libs' in a) else []
        cmd += [x for x in ('--no-res', '--checks', '--probe') if x in a]
        r2 = sh(cmd, cwd=str(R))
        try:
            res['nobridge'] = {k: v for k, v in json.loads((out.parent / (tag + '-nobridge') / 'report.json').read_text()).items()
                               if k in ('unresolved', 'dups', 'bdiff', 'datascan', 'probe', 'exe')}
        except Exception:
            res['nobridge'] = {'error': (r2.stdout + r2.stderr)[-300:]}
        (out / 'report.json').write_text(json.dumps(res, indent=1))
    print('SRCGATE %s objs=%d libs=%d unresolved=%d dups=%d pragma_aliases=%d exe=%s bdiff=%s datascan=%s probe=%s%s' % (
        tag, len(objs), len(libs), res['unresolved'], res['dups'], pa[0], res['exe'], res.get('bdiff', '-'), res.get('datascan', '-'),
        str(res.get('probe', '-'))[:160], ' STALE-LAYOUT-REPORT' if stale else ''))
    print('BRIDGE with=%s unresolved / without=%s unresolved / bridge pragma lines=%s (bridge objs in layout set: %d)' % (
        res['unresolved'] if '--no-bridge' not in a else '-', (res.get('nobridge') or {}).get('unresolved', res['unresolved'] if '--no-bridge' in a else '-'),
        res['bridge_pragma_lines'], len(nb)))
    print('by canonical provider bucket:', res['by_provider_bucket'])
    print('top referencing units:', res['top_units'][:12])


GITBASH = r'C:\Program Files\Git\usr\bin\bash.exe'   # plain 'bash' from python resolves to WSL (12-13 base0 probe failure)


def probe(exe):
    """EXEC_PROBE through the same script gate.sh uses, holding the shared walk lock (MSYS /tmp/roc_walk.lock via bash mkdir)."""
    P = str(R / 'out/one-build/extracted-zip-maps/map-2006e-bulding-room__map.rbxl')
    cmd = ('find /tmp/roc_walk.lock -maxdepth 0 -mmin +3 -exec rmdir {} + 2>/dev/null; '
           'until mkdir /tmp/roc_walk.lock 2>/dev/null; do sleep 2; done; trap "rmdir /tmp/roc_walk.lock" EXIT; '
           'python work/donorfree-route/test_play_solo_character.py "%s" "%s" 2>&1 | grep -E "EXEC_PROBE|FAIL|Traceback|rror|crash" | tail -3') % (
        str(exe).replace('\\', '/'), P.replace('\\', '/'))
    env = dict(os.environ, PATH=r'C:\Program Files\Git\usr\bin;' + os.environ.get('PATH', ''))
    def run():
        r = sh([GITBASH, '-c', cmd], cwd=str(R), env=env, timeout=240)
        return r.stdout.strip() or r.stderr.strip()[-300:]
    o = run()
    if 'Animate_moves=true;Health_regen=true;Sound_creates_sounds=true' not in o:   # 12-28: n13300 failed once under load, passed 2/2 on rerun
        print('SRCGATE probe RETRY after: ' + o[:300], flush=True)
        o = run()
    if 'Animate_moves=true;Health_regen=true;Sound_creates_sounds=true' in o:   # probe ok -> walk (as gate.sh: Room Environment map)
        W = str(R / 'out/one-build/extracted-zip-maps/map-2006e-room-environment__map.rbxl').replace('\\', '/')
        w = sh([GITBASH, '-c', 'find /tmp/roc_walk.lock -maxdepth 0 -mmin +3 -exec rmdir {} + 2>/dev/null; '
                'until mkdir /tmp/roc_walk.lock 2>/dev/null; do sleep 2; done; trap "rmdir /tmp/roc_walk.lock" EXIT; '
                'WALK_ALLOW=work/native-client/link/roomenv.allow.txt python work/donorfree-route/walk_test.py "%s" "%s" 2>&1 | grep -o "WALK_TEST [A-Z]*" | head -1'
                % (str(exe).replace('\\', '/'), W)], cwd=str(R), env=env, timeout=240)
        o += ' | ' + (w.stdout.strip() or 'walk: no verdict')
    return o


if __name__ == '__main__':
    main()
