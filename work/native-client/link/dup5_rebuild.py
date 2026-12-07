"""dup5_rebuild.py: regenerate the 17 canonical.rsp dup5_*.obj (layout units that stop defining symbols natively-owned elsewhere)
from the CURRENT pinned layout snapshot (rebuild/2008-06/layout-snapshot), reproducibly:
  1. dup5_apply.apply(): dup5-layout.patch change-groups (+ FIXUPS) applied to snapshot copies in rounds/dup5-layout/<REL>
  2. each is compiled with compile_layout's own include/flag setup (pinned evidence flags, stage overlay) into out/one-build/native-sources/cand/dup5/
     (own OUT/objdir, no PCH; never touches gates/compile-layout/obj or layout-overlay), baseline (unpatched snapshot) too
  3. rounds-dup5-swaps.txt: canonical.rsp dup5 obj path = new obj ; coffsyms-style report: removed vs baseline, new vs old dup5 obj
usage: python dup5_rebuild.py"""
import re, struct, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
H = Path(__file__).resolve().parent; R = H.parents[2]
sys.path.insert(0, str(H)); sys.path.insert(0, str(R / 'work/native-client/layout')); sys.path.insert(0, str(R / 'rebuild/2008-06/tests'))
import dup5_apply
import compile_layout as cl
import native_check_runner as runner

CAND = R / 'out/one-build/native-sources/cand/dup5'; SRC = H / 'rounds/dup5-layout'; BASE = H / 'rounds/dup5-layout-base'
SNAP = cl.ROOT / 'rebuild/2008-06/layout-snapshot'


# The 12-07 layout dedup pin (3cc7d373a9) cut FilteredSelectionMethods' findFirst instantiations from the layout text because the OLD dup5 Commands obj
# held an identical copy (and the layout obj was dropped from canonical.rsp as redundant). The regenerated Commands obj no longer carries them
# (the unpatched snapshot Commands.cpp never did), so the canonical layout obj that does is linked again.
EXTRA_OBJS = ''.join(str(R / 'work/native-client/layout/gates/compile-layout/obj' / o).replace('/', chr(92)) + '\n' for o in (
    'client_app_v8datamodel_FilteredSelectionMethods.cpp.obj',      # findFirst x2
    'client_app_unclassified_AutoRecover_00449440.cpp.obj'))        # @fn_00449440@8 + cache, was in the old dup5 Streaming obj


def syms(p):
    b = Path(p).read_bytes(); big = b[:4] == b'\x00\x00\xff\xff'
    if big: symoff, nsym = struct.unpack('<II', b[48:56]); sz = 20
    else: symoff, nsym = struct.unpack('<II', b[8:16]); sz = 18
    strt = symoff + nsym * sz; out = set(); i = 0
    while i < nsym:
        e = b[symoff + i * sz:symoff + (i + 1) * sz]
        n = b[strt + struct.unpack('<I', e[4:8])[0]:].split(b'\0', 1)[0] if e[:4] == b'\0\0\0\0' else e[:8].rstrip(b'\0')
        if sz == 18: sec = struct.unpack('<h', e[12:14])[0]; cls = e[16]; aux = e[17]
        else: sec = struct.unpack('<i', e[12:16])[0]; cls = e[18]; aux = e[19]
        if cls == 2 and sec > 0: out.add(n.decode('latin-1'))
        i += 1 + aux
    return out


def absinc(p):
    """scratch copy sits at another depth than layout-snapshot: point relative includes at the same files"""
    t = p.read_bytes().decode('latin-1'); rel = p.relative_to(SRC if SRC in p.parents else BASE).parent
    def f(m):
        tgt = (SNAP / rel / m[1]).resolve()
        return '#include "%s"' % tgt.as_posix() if tgt.exists() else m[0]
    p.write_bytes(re.sub(r'#include "(\.\./[^"]+)"', f, t).encode('latin-1'))


def build(files, objdir, tag):
    ev = {k.replace('\\', '/').casefold(): v for k, v in __import__('json').loads((SNAP / 'evidence.json').read_text(encoding='utf-8')).items()}
    tc = runner.selected_toolchain({})
    cl.OUT = objdir; cl.PCH_ON = False; cl.EXPORT = SNAP; cl.STAGE = R / 'work/layout-stage/overlay'
    objdir.mkdir(parents=True, exist_ok=True)

    def one(rel):
        flags = (((ev.get(('rebuild/2008-06/layout/' + rel).casefold()) or {}).get('build') or {}).get('flags')) or cl.DEFAULT
        r = cl.compile_one(runner, tc, files[rel], flags + ' /D__LAYOUT_OVERLAY__', objdir, {})
        return rel, r
    with ThreadPoolExecutor(6) as pool:
        return dict(pool.map(one, files))


def overlay_text(rel):
    """what compile_layout.make_overlay would compile for this unit: the live native-classes source re-exported to its layout path when
    it differs from the snapshot text (computed in memory; layout-overlay/ is never touched), else the snapshot file"""
    import layout_export
    snap_t = (SNAP / rel).read_bytes().decode('latin-1')
    ev = __import__('json').loads((SNAP / 'evidence.json').read_text(encoding='utf-8'))
    key = next((k for k in ev if k.replace(chr(92), '/').endswith('/layout/' + rel)), None)
    live_rel = ev[key].get('source') if key else None
    if not live_rel or not (R / live_rel).exists():
        return snap_t
    live = R / live_rel
    text, _ = layout_export.rewrite(live.read_bytes().decode('latin-1'), live, R / 'rebuild/2008-06/layout-overlay' / rel)
    return text if cl.token_key_text(text) != cl.token_key(SNAP / rel) else snap_t


def main():
    res = dup5_apply.apply(SRC, overlay_text)
    for rel in res: absinc(SRC / rel)
    # baseline = unpatched overlay text (same scratch depth/include rewriting)
    for rel in res:
        (BASE / rel).parent.mkdir(parents=True, exist_ok=True); (BASE / rel).write_bytes(overlay_text(rel).encode('latin-1')); absinc(BASE / rel)
    new = build({r: SRC / r for r in res}, CAND / 'work-new', 'new'); base = build({r: BASE / r for r in res}, CAND / 'work-base', 'base')
    rsp = {}
    for l in open(H / 'canonical.rsp', errors='replace'):
        l = l.strip().strip('"')
        if '\\dup5_' in l or '/dup5_' in l: rsp[Path(l).name] = l
    swaps = []; bad = 0
    for rel in sorted(res):
        name = 'dup5_' + rel.replace('/', '_')[:-4] + '.obj'
        r = new[rel]
        if not r['ok']:
            print('FAIL', rel, r.get('error', '')[:200]); bad += 1; continue
        out = CAND / name; out.write_bytes(Path(r['object']).read_bytes())
        old = Path(rsp[name]); sn, sb, so = syms(out), (syms(base[rel]['object']) if base[rel]['ok'] else set()), syms(old)
        removed = sb - sn; over = removed & so
        print('%-52s removed %3d  newOnly(vs base) %d | vs old dup5: only-old %d only-new %d | removed-but-old-has %d' % (name, len(removed), len(sn - sb), len(so - sn), len(sn - so), len(over)))
        if over: print('   weak-only OVER (COMDAT/literals/RTTI that went with removed code), n=%d' % len(over))
        if sn - so: print('   only-new vs old', sorted(sn - so)[:4]); bad += 1
        if base[rel]['ok'] and sn - sb: print('   NEW vs base', sorted(sn - sb)[:5]); bad += 1
        if not base[rel]['ok']: print('   (unpatched snapshot does not compile: no baseline; removal check vs old obj only)')
        swaps.append('%s=%s' % (old, out.relative_to(R).as_posix()))
    (H / 'rounds-dup5-swaps.txt').write_text('\n'.join(swaps) + '\n'); (H / 'rounds-dup5-objs.txt').write_text(EXTRA_OBJS)
    print('wrote rounds-dup5-swaps.txt (%d), problems %d' % (len(swaps), bad))


if __name__ == '__main__':
    main()
