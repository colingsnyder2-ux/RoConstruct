"""helper_name.py RENAME_JSON OBJDIR OUTDIR : rename.py (ROC_RENAME_KEEP_HELPERS) objs keep the analog's toy-named helpers.
Each helper reached by a call/ptr reloc from the main function (or another helper) is looked up at the same reloc offset in the
original exe (REL32 target / DIR32 value); if its bytes equal the exe function there (masked relocs, same size) it is renamed to the
address's real name (func_ADDR when the registry has none) and its own relocs are bound the same way. An obj is written to OUTDIR
only if every toy function helper it reaches is proven. Writes OUTDIR/ADDR.obj + OUTDIR/rename.json (renamed entries only), prints counts."""
import sys, os, json, struct
from pathlib import Path
NC = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(NC)); sys.path.insert(0, str(NC.parents[1])); sys.path.insert(0, str(NC / 'link'))
sys.argv[1:4] = [os.path.abspath(x) for x in sys.argv[1:4]]; os.chdir(NC.parents[1])
import rename as R, extract_fn as E, objdefs, thr5_check
from roc import match, fingerprint
C = R.CLIENT
base, image = match._image(C)
FN = match._functions(C)
rd = lambda va: struct.unpack_from('<I', image, va - base)[0]

def exe_target(va, off, typ):
    return (va + off + 4 + struct.unpack_from('<i', image, va + off - base)[0]) & 0xffffffff if typ == R.REL32 else rd(va + off)

def name_of(va):
    return R.CHAIN.get('%08x' % va) or R.real_name(va) or 'func_%08x' % va

def prove(data, fname, va, funcs, toy, T, ren, seen):
    """bind relocs of fname@va; recurse into toy helpers. Returns None or failure reason."""
    syms, _ = R.symtab(data)
    byidx = {s[0]: s for s in syms}
    code, relocs = funcs[fname]
    for off, typ, idx, _fo in R.relocations(data, fname):
        if typ not in (R.REL32, R.DIR32): continue
        s = byidx[idx]
        tva = exe_target(va, off, typ)
        if s[1] in toy:                                  # toy helper: prove bytes at tva
            if s[1] in seen:
                if seen[s[1]] != tva: return 'helper %s two targets' % s[1][:30]
                continue
            seen[s[1]] = tva
            hc, hr = funcs[s[1]]
            if '%08x' % tva not in FN: return 'helper %s: %08x not a function' % (s[1][:40], tva)
            if FN['%08x' % tva]['size'] != len(hc): return 'helper %s size %d != exe %08x size %d' % (s[1][:40], len(hc), tva, FN['%08x' % tva]['size'])
            if T.same('%08x' % tva, hc, hr) is None: return 'helper %s bytes differ from %08x' % (s[1][:40], tva)
            ren[idx] = name_of(tva)
            why = prove(data, s[1], tva, funcs, toy, T, ren, seen)
            if why: return why
        elif s[2] <= 0 and typ == R.REL32 or s[2] <= 0 and s[1] in toy:   # undefined callee inside a helper: bind to real name
            if fname != MAIN[0]:
                nm = name_of(tva)
                if nm != s[1] and idx not in ren: ren[idx] = nm
    return None

def referenced(data):
    """symbol names targeted by relocs of sections that survive (not IMAGE_SCN_LNK_REMOVE)."""
    syms, (nsec, _, _, optsz, _) = R.symtab(data)
    nm = {s[0]: s[1] for s in syms}; out = set()
    for i in range(nsec):
        _, _, _, _, _, relptr, _, nrel, _, fl = struct.unpack_from('<8sIIIIIIHHI', data, 20 + optsz + 40 * i)
        if fl & 0x800: continue
        out |= {nm.get(struct.unpack_from('<I', data, relptr + 10 * k + 4)[0]) for k in range(nrel)}
    return out

MAIN = [None]
def main(rj, od, out):
    d = json.load(open(rj)); os.makedirs(out, exist_ok=True)
    R.REGISTRY = R.load_registry()
    if (NC / 'link/names.json').exists(): R.HEADER_NAMES.update(json.load(open(NC / 'link/names.json')))
    R.CHAIN.update({a: v['symbol'] for a, v in d.items() if v.get('status') == 'renamed' and not v['symbol'].startswith('func_')})
    thr5_check._D = thr5_check._D or objdefs.defined(os.path.join(E.H, 'canonical.rsp'))
    canon = set(thr5_check._D) | set(E.canon_map())
    T = fingerprint.Target(C)
    res, stats = {}, {'objs': 0, 'proven helpers': 0, 'written': 0, 'fixed': 0}
    for a, v in sorted(d.items()):
        if v.get('status') != 'renamed': continue
        p = os.path.join(od, a + '.obj')
        if not os.path.exists(p): continue
        data = open(p, 'rb').read(); s = v['symbol']
        defs = set(objdefs.syms(data))
        toy = {x for x in defs if x != s and x not in canon and '?$' not in x and not x.startswith(('__real@', '??_', '__xmm@'))}
        dst = os.path.join(out, a + '.obj')
        if not toy:
            open(dst, 'wb').write(data); res[a] = v; continue
        funcs = {n: (c, r) for n, c, r in match.coff_functions(data)}
        toy_f = {x for x in toy if x in funcs}
        stats['objs'] += 1; MAIN[0] = s; ren, seen = {}, {}
        if s not in funcs or '%s' % a not in FN: continue
        why = prove(data, s, int(a, 16), funcs, toy_f, T, ren, seen)
        if why: print(a, 'REJECT', why); continue
        stats['proven helpers'] += len(seen)
        dead = toy_f - set(seen)                          # toy functions nothing reaches: the original inlined them -> drop the defs
        if not seen and not dead: continue                # data-only toys, leave to swap_renamed
        nd = R.rename(data, ren) if ren else data
        if dead: nd = R.rebuild.strip_symbols(nd, keep=set(objdefs.syms(nd)) - dead)
        live = dead & referenced(nd)         # dropped def still referenced (local vtable/RTTI slot): not dead
        if live: print(a, 'REJECT toy helper live via data:', [x[:35] for x in live][:3]); continue
        stats['dead dropped'] = stats.get('dead dropped', 0) + len(dead)
        open(dst, 'wb').write(nd); res[a] = v; stats['written'] += 1
        left = [x for x in toy if x not in toy_f]
        print(a, 'OK', len(seen), 'proven', len(dead), 'dead; non-function defs left:', [x[:30] for x in left][:4])
    json.dump(res, open(os.path.join(out, 'rename.json'), 'w'), indent=1)
    print(stats)
if __name__ == '__main__': main(*sys.argv[1:4])
