"""Compile every .cpp of the exported layout tree as a tree (exported include roots first), report by error code.

usage: python compile_layout.py [--limit N] [--filter SUBSTR] [--workers N] [--no-native-headers-first]
Objects are cached by the isolated runner (work/2008-06/native-object-cache). Report: gates/compile-layout/report.json
Not a link, not a gate. Flags come from evidence.json (build.flags), else the runner default profile.
"""
import argparse, json, os, re, sys
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import layout_pipeline as lp
from layout_export import EXPORT, ROOT

OUT = lp.HERE / 'gates/compile-layout'
DEFAULT = '/O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS'
STAGE = None
# Last-resort vendor include dirs (searched after every real one, so they only resolve headers nothing else provides):
# XTP sources include their own folders flat, Ogre client-import sources the OgreMain headers, RakNet its Source dir.
FALLBACK_INCLUDES = ([str(p) for p in sorted((ROOT / 'tools/libs/xtp-11.2.2/Source').iterdir()) if p.is_dir()]
                     + [str(ROOT / 'tools/libs/ogre-1.4.5/ogrenew/OgreMain/include'),
                        str(ROOT / 'tools/libs/xtp-11.2.2/Source'),
                        str(ROOT / 'tools/libs/g3d-6.09/source/include'), str(ROOT / 'tools/libs/g3d-6.09/source/GLG3Dcpp'),
                        str(ROOT / 'tools/libs/mfc-9.0-rtm/atlmfc/src/mfc')])
ERR = re.compile(r'(?:fatal )?error (C\d+|LNK\d+|D\d+)\s*:\s*(.*)')


SHADOWED = []
STALE = []
OVERLAY_DIRS = set()
MISPLACED = []


def defined(p):
    """Names a header defines (class/struct/enum/union), formatting-independent."""
    return set(re.findall(r'^\s*(?:class|struct|enum|union)\s+(\w+)[^;]*?(?:\{|:)', p.read_text(encoding='latin-1'), re.M))


def strict_superset(big, small):
    a, b = defined(big), defined(small)
    return b <= a and len(a) > len(b)


def token_key(p):
    import hashlib
    global _MEMO_DIRTY
    st = os.stat(p)
    mk = ('tok', str(p), st.st_mtime_ns, st.st_size)
    if mk in _MEMO:
        return _MEMO[mk]
    t = p.read_text(encoding='latin-1')
    t = re.sub(r'/\*.*?\*/', '', t, flags=re.S)
    t = re.sub(r'//[^\r\n]*', '', t)
    _MEMO[mk] = hashlib.sha1(re.sub(r'\s+', '', t).encode()).hexdigest()
    _MEMO_DIRTY = True
    return _MEMO[mk]


def build_stage():
    """One copy per header path: native-headers overlaid with the layout's include roots (layout wins).
    MSVC searches every open parent's directory first, so two trees on /I produce double definitions."""
    import shutil, filecmp
    stage = ROOT / 'work/layout-stage/overlay'   # holds ONLY layout headers that differ from native-headers; native-headers itself stays the include root, so shared headers are one physical file
    src = ROOT / 'rebuild/2008-06/native-headers'
    pairs = []
    own = set((ROOT / 'work/native-client/link/srcgate-headers.txt').read_text().casefold().split())
    overlay = {m.casefold() for v in json.loads((EXPORT / 'evidence.json').read_text(encoding='utf-8')).values()
               for m in re.findall(r'/I\{headers\}/([^\s/]+)', ((v.get('build') or {}).get('flags') or ''))}
    by_name = {}
    for f in src.rglob('*'):
        if f.is_file():
            by_name.setdefault(f.name.casefold(), set()).add(f.relative_to(src).as_posix().casefold())
    native_tokens = {}
    for f in src.rglob('*'):
        if f.is_file() and f.suffix in ('.h', '.hpp', '.inl'):
            native_tokens.setdefault(token_key(f), set()).add(f.relative_to(src).as_posix().casefold())
    for root in sorted({Path(*p.parts[:p.parts.index('include') + 1]) for p in EXPORT.rglob('*') if p.is_file() and 'include' in p.parts[:-1]}):
        for f in root.rglob('*'):
            if not f.is_file():
                continue
            if f.relative_to(EXPORT).as_posix().casefold() in own:          # the layout's 2008 header replaces the older shared one
                pairs.append((f, stage / f.relative_to(root)))
                continue
            twin = src / f.relative_to(root)
            lib = 'libraries' in f.relative_to(EXPORT).parts     # a library's own header is always the root one
            if twin.is_file() and strict_superset(twin, f):
                SHADOWED.append(f.relative_to(EXPORT).as_posix())   # export variant is a subset of the native header: keep native
                continue
            rel = f.relative_to(root).as_posix().casefold()
            twins = native_tokens.get(token_key(f), set()) if f.suffix in ('.h', '.hpp', '.inl') else set()
            if not lib and not twin.is_file() and f.suffix in ('.h', '.hpp', '.inl') and by_name.get(f.name.casefold()):   # native has it only under another path (a profile folder)
                MISPLACED.append(f.relative_to(EXPORT).as_posix() + ' = profile-overlay header ' + sorted(by_name[f.name.casefold()])[0])
                continue          # only reached by units through their own /I{headers}/<profile> flag: not a root header
            if not lib and twins and rel not in twins and not twin.is_file():   # same text lives in native-headers under another path: placing it here would shadow a different header (GLG3D/VAR.h vs G3D/VAR.h)
                MISPLACED.append(f.relative_to(EXPORT).as_posix() + ' = native ' + sorted(twins)[0])
                continue
            if twin.is_file() and f.suffix in ('.h', '.hpp', '.inl'):
                if token_key(twin) != token_key(f):
                    STALE.append(f.relative_to(EXPORT).as_posix())     # layout copy is generated from native-headers: a difference means the export is older than the native header
                continue                       # the native header at that path wins (current truth), never a second physical copy
            pairs.append((f, stage / f.relative_to(root)))
    have = {d for _, d in pairs}      # a header at the shared root finds its neighbours there first: give it a place beside the layout's own headers
    pairs += [(f, stage / f.name) for f in sorted(src.glob('*.h')) if stage / f.name not in have]
    keep = {d for _, d in pairs}
    for f in [p for p in stage.rglob('*') if p.is_file() and p not in keep]:
        f.unlink()           # stage mirrors native-headers + layout: drop files no longer wanted (a stale copy would shadow)
    for f, d in pairs:
        if not d.exists() or not filecmp.cmp(f, d, shallow=False):
            d.parent.mkdir(parents=True, exist_ok=True)
            for _ in range(10):      # a running compile (ours or another session's) may hold the file
                try:
                    shutil.copyfile(f, d)
                    break
                except PermissionError:
                    __import__('time').sleep(1)
            else:
                print('stage file locked, left as is:', d, flush=True)
    return stage


def flags_by_file(sources):
    ev = json.loads((EXPORT / 'evidence.json').read_text(encoding='utf-8'))
    ev = {k.replace('\\', '/').casefold(): v for k, v in ev.items()}
    out = {}
    for s in sources:
        rel = ('rebuild/2008-06/layout/' + s.relative_to(EXPORT).as_posix()).casefold()
        out[s] = ((ev.get(rel) or {}).get('build') or {}).get('flags') or DEFAULT
    return out


def first_error(text):
    for line in text.splitlines():
        m = ERR.search(line)
        if m:
            return m.group(1), line.strip()[:300]
    return 'UNKNOWN', (text.strip().splitlines() or ['empty log'])[-1][:300]


_MEMO = {}   # (path, mtime_ns, size) -> sha1; persisted in stat-memo.json so a no-change run does not re-read every header
_MEMO_FILE = OUT / 'stat-memo.json'
_MEMO_DIRTY = False


def _load_memo():
    global _MEMO
    try:
        _MEMO = {tuple(json.loads(k)): v for k, v in json.loads(_MEMO_FILE.read_text()).items()}
    except Exception:
        _MEMO = {}


def _save_memo():
    if _MEMO_DIRTY:
        tmp = _MEMO_FILE.with_suffix('.%d.tmp' % os.getpid())
        tmp.write_text(json.dumps({json.dumps(k): v for k, v in _MEMO.items()}))
        os.replace(tmp, _MEMO_FILE)


def stamp(p):
    global _MEMO_DIRTY
    try:
        st = os.stat(p)
    except OSError:
        return 'missing'
    k = (str(p), st.st_mtime_ns, st.st_size)
    if k not in _MEMO:
        import hashlib
        _MEMO[k] = hashlib.sha1(Path(p).read_bytes()).hexdigest()
        _MEMO_DIRTY = True
    return _MEMO[k]


def same(p, st):
    if isinstance(st, list):      # legacy [mtime_ns, size] entry
        x = os.stat(p)
        return [x.st_mtime_ns, x.st_size] == st
    return stamp(p) == st



_TABLE = []          # interned (path, stamp) pairs shared by every cache entry
_TIDX = {}
_VALID = {}          # id -> bool, one stat per unique dependency per run


def intern_deps(deps):
    ids = []
    for p, st in deps.items():
        k = (p, json.dumps(st))
        i = _TIDX.get(k)
        if i is None:
            i = _TIDX[k] = len(_TABLE)
            _TABLE.append([p, st])
        ids.append(i)
    return ids


def deps_valid(hit):
    ids = hit.get('deps_ids')
    if ids is None:
        return all(os.path.exists(p) and same(p, st) for p, st in hit['deps'].items())
    for i in ids:
        v = _VALID.get(i)
        if v is None:
            p, st = _TABLE[i]
            v = _VALID[i] = os.path.exists(p) and same(p, st)
        if not v:
            return False
    return True


def load_cache(path):
    """cache.json: {'t': [[path, stamp], ...], 'e': {key: entry with deps_ids}}; old format (deps dicts) still read."""
    global _TABLE, _TIDX
    if not path.exists():
        return {}
    data = json.loads(path.read_text())
    if 't' not in data:
        return data
    _TABLE = data['t']
    _TIDX = {(p, json.dumps(st)): i for i, (p, st) in enumerate(_TABLE)}
    return data['e']


def save_cache(path, cache):
    e = {}
    for k, v in cache.items():
        v = {x: y for x, y in v.items() if x not in ('cached', 'deps_ids')}
        v['deps_ids'] = intern_deps(v.pop('deps')) if 'deps' in v else cache[k].get('deps_ids', [])
        e[k] = v
    tmp = path.with_suffix('.tmp')
    tmp.write_text(json.dumps({'t': _TABLE, 'e': e}))
    os.replace(tmp, path)


PIN_FILE = Path(__file__).resolve().parent / 'snapshot-pin.txt'


def pinned_ref():
    """the one-build's layout snapshot is pinned to a commit while a newer chain is not yet gated (unresolved ~ 0, featladder 9/9):
    snapshot-pin.txt holds one sha/ref; remove the file (or empty it) to follow refs/heads/layout/2008-06 again."""
    try:
        t = PIN_FILE.read_text().split('#')[0].strip()
    except OSError:
        t = ''
    return t or 'refs/heads/layout/2008-06'


def _registry_tag():
    """hash of the identity-registry override files: layout units were once compiled against registry names that a later unfold changed
    (362 names), so every unit recompiles once whenever these files change."""
    import hashlib
    h = hashlib.sha1()
    for n in ('registry-overrides.json', 'registry-overrides-manual.json'):
        f = HERE_NC / n
        h.update(f.read_bytes() if f.exists() else b'-')
    return h.hexdigest()[:10]


HERE_NC = Path(__file__).resolve().parents[1]
REGISTRY_TAG = _registry_tag()
TOOL_REV = 8        # bump when the compile setup changes meaning (include dirs, overlay rules, flag fallbacks): cached FAILURES from older revs are retried
OVERLAY_MEMBERS = {}
HERE_DIR = Path(__file__).parent
OVERLAID = {}        # layout rel path -> live source rel path (native source changed since the committed export)


def make_overlay(snap):
    """Committed layout snapshot + live native-classes sources that changed since that commit, re-exported to their layout
    path with the exporter's own include rewriting. Only single-source .cpp entries (evidence 'source'); merged units keep the
    committed text. Compiled from a separate dir at the same depth as layout/, so relative includes behave as in the export."""
    import subprocess, layout_export
    ov = ROOT / 'rebuild/2008-06/layout-overlay'
    copy = subprocess.run(['robocopy', str(snap), str(ov), '/MIR', '/NFL', '/NDL', '/NJH', '/NJS', '/NP', '/MT:16'], capture_output=True)
    if copy.returncode >= 8:
        raise RuntimeError('robocopy failed: %d' % copy.returncode)
    ev = json.loads((snap / 'evidence.json').read_text(encoding='utf-8'))
    OVERLAID.clear()
    for key, v in ev.items():
        live_rel = v.get('source')
        if not live_rel or not key.endswith('.cpp'):
            continue
        rel = key.split('/layout/', 1)[-1]
        mine, live = snap / rel, ROOT / live_rel
        if not mine.exists() or not live.exists():
            continue
        dest = ov / rel
        text = live.read_bytes().decode('latin-1')
        text, _ = layout_export.rewrite(text, live, dest)
        if token_key_text(text) != token_key(mine):
            dest.write_bytes(text.encode('latin-1'))
            OVERLAID[rel] = live_rel
    # vendor re-definitions (CRT atexit, zlib inflate) must not shadow the vendor libs (layout objects come first in the link)
    import split_vendor_from_misc as _sv
    vrel = _sv.REL.split('/layout/', 1)[-1]
    if (ov / vrel).exists() and _sv.apply(ov / vrel):
        OVERLAID.setdefault(vrel, 'work/native-client/layout/split_vendor_from_misc.py')
    # SignalDesc stand-ins must match measured 0x34 bytes and 4-byte alignment; empty and 0x40 placeholders are unsafe/wrong-size.
    import fix_signaldesc_standins as _fs
    for rel in _fs.apply(ov):
        OVERLAID.setdefault(rel.replace(chr(92), '/'), 'work/native-client/layout/fix_signaldesc_standins.py')
    return ov


def token_key_text(t):
    import hashlib
    t = re.sub(r'/\*.*?\*/', '', t, flags=re.S)
    t = re.sub(r'//[^\r\n]*', '', t)
    return hashlib.sha1(re.sub(r'\s+', '', t).encode()).hexdigest()


PCH_ON = True
PCH_LINES = ['#include <afx.h>', '#include <XTToolkitPro.h>', '#include <string>', '#include <vector>', '#include <map>', '#include <algorithm>',
             '#include <boost/shared_ptr.hpp>', '#include <boost/bind.hpp>', '#include <boost/function.hpp>', '#include <boost/any.hpp>',
             '#include <boost/thread/tss.hpp>', '#include <boost/thread/once.hpp>', '#include <boost/signals/slot.hpp>']
PCH_NAME = 'pch_layout.h'
_PCHS = {}
_PCH_LOCK = __import__('threading').Lock()


def ensure_pch(runner, tc, pargs, objdir, cache):
    """One precompiled header per distinct flag list (forced include, no source edits). Returns (pch path, its deps) or None."""
    import hashlib
    key = hashlib.sha1(' '.join(pargs).encode()).hexdigest()[:12]
    with _PCH_LOCK:
        if key in _PCHS:
            return _PCHS[key]
        d = OUT / 'pch'
        d.mkdir(parents=True, exist_ok=True)
        (d / PCH_NAME).write_text('\n'.join(PCH_LINES) + '\n')
        (d / 'anchor.cpp').write_text('int pch_anchor;\n')
        pf = d / (key + '.pch')
        ck = 'pch:' + key
        hit = cache.get(ck)
        if hit and pf.exists() and deps_valid(hit):
            _PCHS[key] = (pf, hit.get('deps') or {_TABLE[i][0]: _TABLE[i][1] for i in hit['deps_ids']})
            return _PCHS[key]
        code, log = runner.rebuild.run(tc, 'cl', pargs + ['/I' + str(d), '/FI' + PCH_NAME, '/Yc' + PCH_NAME, '/Fp' + str(pf), '/showIncludes',
                                                          '/Fo' + str(d / (key + '.obj')), str(d / 'anchor.cpp')], d)
        if code != 0:
            _PCHS[key] = None
            return None
        deps = {}
        for line in log.splitlines():
            m = re.match(r'\s*Note: including file:\s*(.*?)\s*$', line)
            if m and os.path.exists(m[1]):
                deps[m[1]] = stamp(m[1])
        deps[str(d / PCH_NAME)] = stamp(d / PCH_NAME)
        cache[ck] = {'deps': deps}
        _PCHS[key] = (pf, deps)
        return _PCHS[key]


def run_cl(runner, tc, args, objdir):
    for attempt in range(8):     # 'Cannot open compiler generated file ... Permission denied' = another process held the object/pdb
        try:
            code, log = runner.rebuild.run(tc, 'cl', args, objdir)
        except OSError as e:     # WinError 1450 'Insufficient system resources': too many processes machine-wide; back off and retry
            code, log = 1, 'OSError %r' % (e,)
            __import__('time').sleep(10)
            continue
        if code == 0 or not ('Permission denied' in log or 'C2770' in log or not re.search(r'error C[2-4]\d\d\d', log)):   # C2770 on boost::functionN explicit instantiations is nondeterministic in cl 15.00.21022 (same source, same flags, passes ~half the runs); a failure without a source error is cl.exe starved of memory or handles
            break
    return code, log


RBXGS_LAST = True        # native-headers ahead of tools/rbxgs donor include dirs; a unit that then fails to compile falls back to the pinned order


def rbxgs_last(args):
    """move every /I<...rbxgs...> after the other include dirs: the donor 2007 headers (BodyMover::part is a raw PartInstance*) then only
    supply headers native-headers lacks, instead of redefining native classes with another sizeof."""
    moved = [a for a in args if a.startswith('/I') and 'rbxgs' in a.replace(chr(92), '/').casefold()]
    if not moved:
        return args, False
    return [a for a in args if a not in moved] + moved, True


def _with_order(runner, tc, src, flags, objdir, cache):
    if RBXGS_LAST and 'rbxgs' in flags.replace(chr(92), '/').casefold():
        r = _compile_one(runner, tc, src, flags + ' /D__RBXGS_LAST__', objdir, cache)
        if r['ok']:
            return dict(r, rbxgs_last=True)
        r = _compile_one(runner, tc, src, flags + ' /D__RBXGS_FIRST__', objdir, cache)   # genuinely needs the donor headers first
        return dict(r, rbxgs_last=False)
    return _compile_one(runner, tc, src, flags, objdir, cache)


def compile_one(runner, tc, src, flags, objdir, cache):
    """A unit with no evidence flags used to be built with DEFAULT. Its source usually pins `// native-flags:` (profile include dirs such as
    engine-world / part-embedded, /fp:fast, /DNOMINMAX ...): compiling with DEFAULT can succeed and still produce different layouts (World is
    0xb8 instead of 0x114). So the pinned flags go first; DEFAULT is only the fallback when the pinned build fails."""
    if flags.startswith(DEFAULT):
        m = re.search(r'^// native-flags: (.*)$', src.read_text(encoding='utf-8-sig', errors='replace').replace(chr(13), ''), re.M)
        if m and m[1].strip() != DEFAULT:
            r2 = _with_order(runner, tc, src, m[1].strip() + flags[len(DEFAULT):], objdir, cache)
            if r2['ok']:
                return dict(r2, pinned_flags=True)
            r = _with_order(runner, tc, src, flags, objdir, cache)
            return dict(r, pinned_flags_failed=True) if r['ok'] else r
    return _with_order(runner, tc, src, flags, objdir, cache)


def ensure_md(flags):
    """cl defaults to /MT (libcmt: a second CRT heap/atexit/errno next to the exe's msvcrt90) when a pinned `// native-flags:` line names no CRT
    switch, and a pinned /MT does the same. The original exe is /MD: add /MD (and /D_AFXDLL, which /MD needs for afx.h) wherever it is missing."""
    t = flags.split()
    up = [x.upper() for x in t]
    if '/MD' in up or '/MDD' in up:
        return flags
    t = ['/MD' if x.upper() in ('/MT', '/MTD') else x for x in t]
    if '/MD' not in [x.upper() for x in t]:
        t.append('/MD')
    if '/D_AFXDLL' not in t:
        t.append('/D_AFXDLL')
    return ' '.join(t)


def _compile_one(runner, tc, src, flags, objdir, cache):
    flags = ensure_md(flags) + ' /D__REGISTRY_TAG_' + REGISTRY_TAG + '__'     # cache key follows the registry override files
    inc = '|'.join(f for f in runner.compiler_flags(src, flags) if f.startswith('/I'))     # cache key follows the resolved include dirs
    inc += '|'.join(sorted(f.relative_to(STAGE).as_posix() for f in Path(STAGE).rglob('*') if f.is_file()))     # and which headers the layout supplies itself
    flags += ' /D__ROC_NO_DONOR__ /D__INC_' + __import__('hashlib').md5(inc.encode()).hexdigest()[:10] + '__'
    """Direct cl.exe; cache entry stays valid while the source, flags and every included file are unchanged.
    With a PCH the files that fail are compiled again without it, so the result never depends on the PCH."""
    try:
        key = src.relative_to(EXPORT).as_posix()
    except ValueError:                       # committed-snapshot fallback of an overlaid file, or a live member source
        try:
            key = src.relative_to(ROOT / 'rebuild/2008-06/layout-snapshot').as_posix()
        except ValueError:
            key = 'member/' + src.relative_to(ROOT).as_posix()
    hit = cache.get(key)
    if hit and key in OVERLAID and str(src) not in ([_TABLE[i][0] for i in hit['deps_ids']] if hit.get('deps_ids') is not None else hit['deps']):
        hit = None      # entry was built from the committed snapshot copy (overlay compile failed once): never serve it for the overlay text
    if hit and hit['flags'] == flags and deps_valid(hit):
        if hit['ok'] and os.path.exists(hit['object']):
            return dict(hit, cached=True)
        if not hit['ok'] and hit.get('rev') == TOOL_REV and hit.get('code') not in ('UNKNOWN', 'C2770') and 'Permission denied' not in hit.get('error', ''):
            return dict(hit, cached=True)       # deterministic failure under the same tool revision and inputs
    obj = objdir / (re.sub(r'[^\w.]', '_', key) + '.obj')
    hdr = str(runner.BASE / 'native-headers')
    tmp = obj.with_name(obj.name + '.' + str(os.getpid()) + '.' + str(__import__('threading').get_ident()) + '.tmp')   # the link session may hold obj open: build beside it, then swap
    base = list(runner.compiler_flags(src, flags)) + ['/I' + d for d in FALLBACK_INCLUDES]
    at = next((i for i, f in enumerate(base) if f.startswith('/I') and Path(f[2:]) == Path(hdr)), 0)     # after the unit's own variants, before the shared headers
    base.insert(at, '/I' + str(STAGE))
    base = [f for f in base if not (f.startswith('/I') and re.search(r'(?i)tools[\\/](rbxgs|openrbx)', f))]
    switched = False
    if '/D__RBXGS_LAST__' in flags:
        base, switched = rbxgs_last(base)
    tail = ['/showIncludes', '/Fo' + str(tmp), '/Fd' + str(tmp) + '.pdb', str(src)]
    pch_deps, used_pch = {}, False
    code, log = 1, ''
    if PCH_ON and '/FIafx.h' in base:
        pargs = [f for f in base if f != '/FIafx.h']
        pch = ensure_pch(runner, tc, pargs, objdir, cache)
        if pch:
            code, log = run_cl(runner, tc, pargs + ['/I' + str(OUT / 'pch'), '/FI' + PCH_NAME, '/Yu' + PCH_NAME, '/Fp' + str(pch[0])] + tail, objdir)
            used_pch = code == 0
            pch_deps = pch[1] if used_pch else {}
    if not used_pch:
        code, log = run_cl(runner, tc, base + tail, objdir)
    placed = False
    if code == 0 and tmp.exists():
        for _ in range(20):
            try:
                os.replace(tmp, obj)
                placed = True
                break
            except OSError:
                __import__('time').sleep(0.5)
    for x in (tmp, Path(str(tmp) + '.pdb')):
        if x.exists():
            try:
                x.unlink()
            except OSError:
                pass
    deps = dict(pch_deps)
    for line in log.splitlines():
        m = re.match(r'\s*Note: including file:\s*(.*?)\s*$', line)
        if m and os.path.exists(m[1]):
            deps[m[1]] = stamp(m[1])
    deps[str(src)] = stamp(src)
    r = {'flags': flags, 'deps': deps, 'ok': code == 0 and placed, 'object': str(obj), 'pch': used_pch, 'rev': TOOL_REV}
    if not r['ok']:
        r['code'], r['error'] = first_error(log)
        r['log'] = '\n'.join(l for l in log.splitlines() if ERR.search(l))[:6000]
    return r


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--limit', type=int)
    ap.add_argument('--filter')
    ap.add_argument('--workers', type=int, default=6)
    ap.add_argument('--show', action='store_true', help='recompile filtered files, print error lines')
    ap.add_argument('--keep-snapshot', action='store_true', help='reuse work/layout-snapshot as is')
    ap.add_argument('--cold', action='store_true', help='ignore the cache (and do not save it): timing runs')
    ap.add_argument('--no-pch', action='store_true')
    ap.add_argument('--ref', default=pinned_ref(), help='ref the snapshot is extracted from (layout/snapshot-pin.txt pins it to a commit; empty/absent = the branch head)')
    ap.add_argument('--from-tree', action='store_true', help='snapshot the working tree instead of the branch')
    ap.add_argument('--rbxgs-first', action='store_true', help='keep the pinned order: donor tools/rbxgs include dirs ahead of native-headers')
    ap.add_argument('--no-overlay', action='store_true', help='compile the committed snapshot only')
    ap.add_argument('--live', action='store_true', help='compile the live layout tree instead of a snapshot of it')
    a = ap.parse_args()
    global EXPORT, PCH_ON
    PCH_ON = not a.no_pch
    global RBXGS_LAST
    RBXGS_LAST = not a.rbxgs_first
    if not a.live:       # the layout tree is rebuilt by other sessions; compile a stable copy
        import shutil, subprocess
        snap = ROOT / 'rebuild/2008-06/layout-snapshot'   # same depth as layout/: the wrappers' relative ../../../../native-classes includes resolve
        if a.keep_snapshot:
            EXPORT = snap
        elif a.from_tree:
          subprocess.run(['robocopy', str(EXPORT), str(snap), '/MIR', '/NFL', '/NDL', '/NJH', '/NJS', '/NP', '/MT:16'], capture_output=True)
          EXPORT = snap
        else:       # committed branch: the working tree is rewritten by layout chains and holds temporary ABSORB_* candidates
          import tarfile, io
          sha = subprocess.run(['git', 'rev-parse', a.ref], cwd=ROOT, capture_output=True, text=True).stdout.strip()
          stamp_f = snap.with_name(snap.name + '.sha')
          ncpp = sum(1 for _ in snap.rglob('*.cpp')) if snap.exists() else -1
          # sha AND file count: another session mirroring the working tree into the snapshot (--from-tree / robocopy) leaves the sha stamp intact
          if snap.exists() and stamp_f.exists() and stamp_f.read_text().strip() == '%s %d' % (sha, ncpp):
              EXPORT = snap                # snapshot already is this commit
              sha = None
          if sha:
            tmpd = ROOT / 'work/layout-branch-extract'
            if tmpd.exists():
                shutil.rmtree(tmpd, ignore_errors=True)
            tmpd.mkdir(parents=True)
            arc = subprocess.run(['git', 'archive', a.ref, 'rebuild/2008-06/layout'], cwd=ROOT, capture_output=True)
            if arc.returncode:
                sys.exit('git archive failed: ' + arc.stderr.decode()[-300:])
            tarfile.open(fileobj=io.BytesIO(arc.stdout)).extractall(tmpd)
            subprocess.run(['robocopy', str(tmpd / 'rebuild/2008-06/layout'), str(snap), '/MIR', '/NFL', '/NDL', '/NJH', '/NJS', '/NP', '/MT:16'], capture_output=True)
            shutil.rmtree(tmpd, ignore_errors=True)
            stamp_f.write_text('%s %d' % (sha, sum(1 for _ in snap.rglob('*.cpp'))))
          EXPORT = snap
    if not a.live and not a.no_overlay and (EXPORT / 'evidence.json').exists():
        EXPORT = make_overlay(EXPORT)
    sys.path.insert(0, str(ROOT / 'rebuild/2008-06/tests'))
    import native_check_runner as runner
    from concurrent.futures import ThreadPoolExecutor
    tc = runner.selected_toolchain({})
    sources = sorted(p for p in EXPORT.rglob('*.cpp') if not p.name.startswith('ABSORB_'))
    if a.filter:
        fs = [f.casefold() for f in a.filter.split('|') if f]   # 12-07: 'a|b|c' = any of several units (layoutbatch.sh: one parallel call)
        sources = [p for p in sources if any(f in p.as_posix().casefold() for f in fs)]
    if a.limit:
        sources = sources[:a.limit]
    roots = sorted({str(Path(*p.parts[:p.parts.index('include') + 1]))
                    for p in EXPORT.rglob('*') if p.is_file() and 'include' in p.parts[:-1]})
    OUT.mkdir(parents=True, exist_ok=True)
    stage = build_stage()
    global STAGE
    STAGE = stage
    extra = ' /D__LAYOUT_OVERLAY__'   # cache-key marker: native-headers is the root, only differing layout headers overlay
    fl = flags_by_file(sources)
    objdir = OUT / 'obj'
    objdir.mkdir(exist_ok=True)
    cpath = OUT / 'cache.json'
    _load_memo()
    cache = load_cache(cpath)
    if a.show or a.cold:
        cache = {}
    with ThreadPoolExecutor(a.workers) as pool:
        res = []
        for n, r in enumerate(pool.map(lambda s: compile_one(runner, tc, s, fl[s] + extra, objdir, cache), sources)):
            res.append(r)
            cache[sources[n].relative_to(EXPORT).as_posix()] = {x: y for x, y in r.items() if x != 'cached'}
            if n % 100 == 99 and not a.cold:      # incremental save: a killed run keeps its results
                save_cache(cpath, cache)
    snapdir = ROOT / 'rebuild/2008-06/layout-snapshot'
    for n, (s, r) in enumerate(zip(sources, res)):          # an overlaid file that fails keeps its committed text (and says so)
        rel = s.relative_to(EXPORT).as_posix()
        if not r['ok'] and rel in OVERLAID and (snapdir / rel).exists():
            r2 = compile_one(runner, tc, snapdir / rel, fl[s] + extra, objdir, {})
            r2['overlay_failed'] = True
            r2['overlay_error'] = r.get('error', '')
            # the fallback object (committed text, i.e. WITHOUT the native fix) still goes into the link so nothing disappears, but the unit
            # is reported as FAILED: a native-source fix that silently never compiles was the costliest failure class here.
            r2['fallback_ok'] = r2['ok']
            r2['ok'] = False
            print('OVERLAY FALLBACK', rel, '|', (r.get('error') or r.get('code') or '')[:160].replace(chr(10), ' '), flush=True)
            res[n] = r2
            cache.pop(rel, None)         # do not cache the snapshot fallback under the overlay key: it would mask the overlay text on every later run
    if a.show:
        for s, r in zip(sources, res):
            print(s.name, r['ok']); print(r.get('log', ''))
        return
    # Merged layout units (evidence 'sources') cannot be re-exported here: a member source that changed since the export map was made
    # is compiled on its own, and its object goes first in the manifest so its definitions win over the stale merged copy.
    OVERLAY_MEMBERS.clear()
    if not a.live and not a.no_overlay and not a.filter and not a.limit:
        import hashlib
        mp = HERE_DIR / 'source-layout-map.json'
        rowmap = json.loads(mp.read_text(encoding='utf-8')) if mp.exists() else {}
        evm = json.loads((EXPORT / 'evidence.json').read_text(encoding='utf-8'))
        jobs = []
        for key, v in evm.items():
            for m in (v.get('sources') or []):
                row = rowmap.get(m); live = ROOT / m
                if row and live.exists() and hashlib.sha256(live.read_bytes()).hexdigest() != row.get('sha256') and \
                        (ROOT / m) not in [j[0] for j in jobs]:
                    flags = ((v.get('build') or {}).get('flags')) or DEFAULT
                    jobs.append((live, flags + extra, key.split('/layout/', 1)[-1]))
        with ThreadPoolExecutor(a.workers) as pool:
            outs = list(pool.map(lambda j: compile_one(runner, tc, j[0], j[1], objdir, cache), jobs))
        for (live, _, parent), r in zip(jobs, outs):
            cache['member/' + live.relative_to(ROOT).as_posix()] = {x: y for x, y in r.items() if x != 'cached'}
            OVERLAY_MEMBERS[live.relative_to(ROOT).as_posix()] = {'merged_into': parent, 'ok': r['ok'], 'object': r.get('object') if r['ok'] else None,
                                                                   'error': None if r['ok'] else r.get('error')}
    rows = {s.relative_to(EXPORT).as_posix(): r for s, r in zip(sources, res)}
    cache.update({k: {x: y for x, y in r.items() if x != 'cached'} for k, r in rows.items()})
    if not a.cold:
        save_cache(cpath, cache)
    _save_memo()
    by_code = defaultdict(list)
    msgs = Counter()
    for rel, r in rows.items():
        if not r['ok']:
            by_code[r['code']].append(rel)
            msgs[re.sub(r"'[^']*'", "'X'", r['error'].split(': ', 1)[-1])[:140]] += 1
    if not a.filter and not a.limit:       # a full run knows which PCHs are live; the rest (old flag groups) are ~100 MB each and rebuilt on demand
        used = {Path(v[0]).stem for v in _PCHS.values() if v}
        for f in (OUT / 'pch').glob('*'):
            if f.suffix in ('.pch', '.obj') and f.stem not in used and f.stem != 'anchor':
                try:
                    f.unlink()
                except OSError:
                    pass
    rep = {'pinned_flags': {'used': sum(1 for r in rows.values() if r.get('pinned_flags')), 'failed_fell_back_to_default': sorted(k for k, r in rows.items() if r.get('pinned_flags_failed'))},
           'rbxgs_last': {'native_first': sum(1 for r in rows.values() if r.get('rbxgs_last') is True), 'donor_first_needed': sorted(k for k, r in rows.items() if r.get('rbxgs_last') is False)},
           'overlay_members': OVERLAY_MEMBERS, 'overlaid': sorted(OVERLAID), 'overlay_failed': sorted(k for k, r in rows.items() if r.get('overlay_failed')), 'overlay_failed_detail': {k: (r.get('overlay_error') or '')[:200] for k, r in rows.items() if r.get('overlay_failed')}, 'shadowed_export_headers': SHADOWED, 'headers_at_other_path_than_native': MISPLACED, 'export_headers_older_than_native': STALE, 'total': len(rows), 'ok': sum(r['ok'] for r in rows.values()),
           'by_code': {c: {'count': len(v), 'files': v[:15]} for c, v in sorted(by_code.items(), key=lambda kv: -len(kv[1]))},
           'top_messages': msgs.most_common(60),
           'files': {k: {x: y for x, y in r.items() if x != 'deps'} for k, r in rows.items()}}
    (OUT / ('report-cold.json' if a.cold else 'report-partial.json' if (a.filter or a.limit) else 'report.json')).write_text(json.dumps(rep, indent=1))
    print('ok %d / %d (cached %d)' % (rep['ok'], rep['total'], sum(bool(r.get('cached')) for r in rows.values())))
    for c, v in rep['by_code'].items():
        print(' ', c, v['count'])
    for m, c in rep['top_messages'][:20]:
        print('  %4d %s' % (c, m))


if __name__ == '__main__':
    main()
