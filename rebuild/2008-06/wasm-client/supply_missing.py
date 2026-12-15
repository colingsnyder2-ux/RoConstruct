"""Add native-classes units that define symbols the browser link is missing or takes from libAppEngineFallback.a.

Other lanes move functions between native-classes units (extract_fn.py, nativededup). The browser link lists
(sources.json / native_link_extras.json) do not follow, so the moved symbol either becomes a "missing function"
import or, worse, is silently supplied by the 2007 fallback archive with the old Primitive/Body layouts.

Steps: relink-free. Reads the last link response file and link.log (the link runs with -Wl,--trace) to see which
fallback members got pulled, collects (a) undefined symbols of linked objects with no linked definer and
(b) symbols the pulled fallback members supply, then for each finds a definer:
  1. an already compiled, unlinked datamodel-probe .o (strong T/D definition), else
  2. a native-classes .cpp mentioning `Class::member(` that compiles (--native-profile first, then plain).
Found units are appended to native_link_extras.json. Rerun build_browser_client.py afterwards.
Usage: python supply_missing.py [--dry-run]
"""
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
PROBE = ROOT / 'work/wasm-client/datamodel-probe'
NATIVE = ROOT / 'rebuild/2008-06/native-classes'
RSP = ROOT / 'work/wasm-client/browser-build/link-browser-client.rsp'
EXTRAS = HERE / 'native_link_extras.json'
NM = 'C:/msys64/mingw64/bin/llvm-nm.exe'
FILT = 'C:/msys64/mingw64/bin/llvm-cxxfilt.exe'
FAKE = re.compile(r'hand-written stub|\bSTOPGAP\b|\bstub\b', re.I)
EXCLUDED = re.compile(r'^(AutoRecover_|NetRecover_|StaticInit|_tmp_|X\d+_|OneBuildDataZero_)')


def nm(paths, *flags):
    with tempfile.NamedTemporaryFile('w', suffix='.rsp', delete=False) as f:
        f.write('\n'.join(Path(p).as_posix() for p in paths))
    try:
        out = subprocess.run([NM, *flags, '@' + f.name], capture_output=True, text=True).stdout
    finally:
        Path(f.name).unlink()
    return out.splitlines()


def defined(paths):
    return {l.split()[-1] for l in nm(paths, '--defined-only') if len(l.split()) == 3 and l.split()[1] in 'TDRVWB'}


def strong(path):
    return {l.split()[-1] for l in nm([path], '--defined-only') if len(l.split()) == 3 and l.split()[1] in 'TDRB'}


def pulled_fallback_symbols(linked_def, linked_und):
    # build_browser_client.py links with -Wl,--trace, so link.log names every archive member it pulled.
    log = (RSP.parent / 'link.log').read_text(encoding='utf-8', errors='replace')
    members = sorted(set(re.findall(r'libAppEngineFallback\.a\((.*?)\)', log)))
    if not members:
        return set(), []
    with tempfile.TemporaryDirectory() as tmp:
        subprocess.run(['C:/msys64/mingw64/bin/llvm-ar.exe', 'x', str(PROBE / 'libAppEngineFallback.a'), *members],
                       cwd=tmp, check=False)
        supplied = defined([Path(tmp) / m for m in members if (Path(tmp) / m).is_file()])
    return (supplied & linked_und) - linked_def, members


def main(dry):
    rsp_lines = RSP.read_text(encoding='utf-8').splitlines()
    linked = [Path(a) for a in rsp_lines if a.endswith('.o')]
    # Archives other than the 2007 fallback (libRbxOgre.a, Ogre, gl4es) count as real definers.
    archives = [Path(a) for a in rsp_lines if a.endswith('.a') and 'libAppEngineFallback' not in a]
    linked_def = defined(linked + archives)
    linked_und = {l.split()[-1] for l in nm(linked, '-u') if l.strip() and not l.endswith(':')}
    missing = {s for s in linked_und - linked_def if s.startswith('_Z') and not s.startswith(('_ZNSt', '_ZSt', '_ZNKSt', '_ZTISt', '_ZTVSt', '_ZThn'))}
    fallback, members = pulled_fallback_symbols(linked_def, linked_und)
    print('fallback members pulled:', ' '.join(members) or 'none')
    need = sorted((missing | fallback) - {s for s in linked_def})
    print(len(need), 'symbols without a linked native definer')
    linked_names = {p.name for p in linked}
    candidates = [o for o in PROBE.glob('*.o') if o.name not in linked_names and not EXCLUDED.match(o.stem)
                  and (NATIVE / (o.stem + '.cpp')).is_file()
                  and not FAKE.search((NATIVE / (o.stem + '.cpp')).read_text(encoding='utf-8', errors='replace')[:600])]
    found, unresolved = {}, []
    by_obj = {}
    for o in candidates:
        data = o.read_bytes()
        hits = [s for s in need if s.encode() in data]
        if hits:
            by_obj[o] = hits
    for o, hits in by_obj.items():
        for s in strong(o) & set(hits):
            found.setdefault(s, o.stem + '.cpp')
    demangled = dict(zip(need, subprocess.run([FILT], input='\n'.join(need), capture_output=True,
                                              text=True).stdout.splitlines()))
    # Definition lines only (`Class::member(` on a line that does not end in ';'), then one parallel compile batch
    # (--native-profile first, plain for the units whose symbol is still not strongly defined).
    sources = {p: p.read_text(encoding='utf-8', errors='replace') for p in NATIVE.glob('*.cpp')
               if not EXCLUDED.match(p.stem) and (p.stem + '.o') not in linked_names}
    # No fake code: skip units whose header calls them a stub or stopgap.
    sources = {p: text for p, text in sources.items() if not FAKE.search(text[:600])}
    want = {}
    for s in need:
        if s in found:
            continue
        m = re.match(r'(?:.*\s)?((?:[\w~]+::)*[\w~]+::[\w~]+)\(', demangled.get(s, ''))
        if not m:
            unresolved.append(demangled.get(s, s))
            continue
        qual = m.group(1).split('::')
        defline = re.compile(r'^[^;/]*' + re.escape('::'.join(qual[-2:])) + r'\s*\([^;]*$', re.M)
        want[s] = [p for p, text in sources.items() if defline.search(text)]
    batch = sorted({p.name for ps in want.values() for p in ps})
    print(len(want), 'symbols to source;', len(batch), 'candidate units')
    for extra in (['--native-profile'], []):
        todo = [n for n in batch if not any(found.get(s) == n for s in want)]
        todo = [n for n in todo if any(n in [p.name for p in want[s]] for s in want if s not in found)]
        if dry or not todo:
            break
        subprocess.run([sys.executable, str(HERE / 'probe_datamodel_parallel.py'), '--jobs', '16', *extra, *todo],
                       capture_output=True, text=True, cwd=ROOT)
        for s, ps in want.items():
            if s in found:
                continue
            for p in ps:
                obj = PROBE / (p.stem + '.o')
                if obj.is_file() and s in strong(obj):
                    found[s] = p.name
                    break
    unresolved += [demangled.get(s, s) for s in want if s not in found]
    units = sorted(set(found.values()))
    print('supplier units:', ' '.join(units) or 'none')
    if unresolved:
        print('no native definer for:', *unresolved, sep='\n  ')
    if units and not dry:
        d = json.loads(EXTRAS.read_text(encoding='utf-8'))
        d['units'] += [u for u in units if u not in d['units']]
        EXTRAS.write_text(json.dumps(d, indent=2) + '\n', encoding='utf-8')
        print('added', len(units), 'units to', EXTRAS.name)


if __name__ == '__main__':
    main('--dry-run' in sys.argv)
