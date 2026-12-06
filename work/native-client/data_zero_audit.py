"""Data-zero audit: unresolved names that are only ever used as DATA (never called) are globals the link zeroed to address 0, so code that reads
or writes them crashes or silently drops state (`fstp dword ptr [0]`, bool flags at 0).

  python work/native-client/data_zero_audit.py [--emit]  -> out/one-build/link/data-zero.json; --emit writes
  work/native-client/one-build-extras/OneBuildDataZero.cpp (zero-initialised definitions under the exact wanted names) and
  out/one-build/native-extras/... via the layout-compile extras step is NOT touched: the cpp is compiled by compile_native_sources.py
  (listed in one-build-native-sources.txt as OneBuildDataZero.cpp from native-classes) when --emit-native is given.
A name is data-only when every relocation to it (in the objects lld.log names as referencing it) is IMAGE_REL_I386_DIR32/DIR32NB, or a REL32 from a
non-code section; any REL32 from a code section means it is called (a missing function, not a global). Types come from the MSVC mangling
(`@@3<type>A` statics: bool/char/int/uint/float/double/pointers); address-named placeholders (_dat_/_g_) and unknown types get a 64-byte zeroed block."""
import collections, hashlib, json, re, struct, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(HERE))
import startup_reach as sr  # noqa: E402
import ob_util  # noqa: E402

OUT = ROOT / 'out/one-build'
LINK = OUT / 'link'
BS = chr(92)
SIMPLE = {'_N': 'bool', 'D': 'char', 'C': 'signed char', 'E': 'unsigned char', 'F': 'short', 'G': 'unsigned short', 'H': 'int', 'I': 'unsigned int',
          'J': 'long', 'K': 'unsigned long', 'M': 'float', 'N': 'double', '_J': '__int64', '_K': 'unsigned __int64'}


def obj_path(ref):
    ref = ref.split(':(')[0]
    m = re.match(r'.*?([^/' + BS + BS + r']+\.lib)\(([^)]+)\)', ref)
    if m:
        for d in ('unplaced', 'analog'):
            p = OUT / d / m.group(2)
            if p.is_file():
                return p
        return None
    p = Path(ref)
    return p if p.is_file() else None


def c_type(name):
    """MSVC `?ident@scope@@3<type><A|B>` data symbols -> (type, scope, ident, forward declarations). Scalars, char/void/scalar pointers, class pointers."""
    m = re.match(r'^\?(\w+)@((?:\w+@)*)@3(.+?)([ABCD])$', name)
    if not m:
        return None
    ident, scope, ty, q = m.group(1), '::'.join([x for x in m.group(2).split('@') if x][::-1]), m.group(3), m.group(4)
    const = q == 'B'
    if ty in SIMPLE:
        return SIMPLE[ty], scope, ident, [], const
    mp = re.match(r'^P([AB])(_?[A-Z])$', ty)
    if mp and mp.group(2) in SIMPLE or (mp and mp.group(2) == 'X'):
        base = 'void' if mp.group(2) == 'X' else SIMPLE[mp.group(2)]
        return ('const ' if mp.group(1) == 'B' else '') + base + '*', scope, ident, [], const
    mc = re.match(r'^P([AB])([VU])(\w+)@((?:\w+@)*)@$', ty)
    if mc:
        sc = [x for x in mc.group(4).split('@') if x][::-1]
        full = '::'.join(sc + [mc.group(3)])
        kw = 'class' if mc.group(2) == 'V' else 'struct'
        fwd = ' '.join('namespace %s {' % x for x in sc) + ' %s %s; ' % (kw, mc.group(3)) + '}' * len(sc)
        return ('const ' if mc.group(1) == 'B' else '') + full + '*', scope, ident, [fwd], const
    return None


def main():
    un = json.loads((LINK / 'unresolved.json').read_text())['unresolved']
    text = (LINK / 'lld.log').read_text(errors='replace')
    refs = collections.defaultdict(set)
    for s, o in re.findall(r'undefined symbol: (\S+)\n>>> referenced by (\S+)', text):
        refs[s].add(o.split(':(')[0])
    objcache = {}
    by_obj = collections.defaultdict(set)
    for s in un:
        for o in refs.get(s, ()):
            by_obj[o].add(s)
    called, datause = set(), set()
    for o, names in by_obj.items():
        p = obj_path(o)
        if p is None:
            continue
        raw = sr.read_retry(p)
        ob = sr.Obj(str(p), raw)
        for k, (nm, flags, relptr, nrel) in enumerate(ob.secs):
            code = bool(flags & 0x20)
            for j in range(nrel):
                symi, typ = struct.unpack_from('<IH', raw, relptr + 10 * j + 4)
                n = ob.syms[symi][0] if symi < len(ob.syms) else ''
                if n in names:
                    if typ in (20,) and code:
                        called.add(n)
                    elif typ in (6, 7, 11, 12, 10):   # DIR32, DIR32NB, SECREL, SECTION, ...
                        datause.add(n)
    data_only = sorted(n for n in datause if n not in called and not n.startswith(('__imp', '___imp')))
    rows = []
    for n in data_only:
        t = c_type(n)
        kind = 'typed static' if t else ('address placeholder' if re.match(r'^_?(?:dat|g)_[0-9a-f]{8}$', n) else ('C name' if not n.startswith('?') else 'other C++ data'))
        rows.append({'symbol': n, 'kind': kind, 'type': t[0] if t else None})
    (LINK / 'data-zero.json').write_text(json.dumps({'data_only_unresolved': len(rows), 'by_kind': dict(collections.Counter(r['kind'] for r in rows)), 'rows': rows}, indent=1))
    print('unresolved used only as data (forced to address 0): %d %s' % (len(rows), dict(collections.Counter(r['kind'] for r in rows))))




def emit(rows, fname='OneBuildDataZero.cpp'):
    """Emit exact-name definitions. Use pinned initial bytes only for typed/evidenced globals; leave unknown address globals zeroed. Never emit vtables/RTTI."""
    import math
    import pefile
    NL = chr(10)
    _df = HERE / 'one-build-extras/datazero-deny-symbols.json'   # exact placeholder symbols (mangled/C, incl. _g_/_vtbl_) that must not be emitted (real definition aliased instead)
    sdeny = set(json.loads(_df.read_text())) if _df.is_file() else set()
    rows = [r for r in rows if r['symbol'] not in sdeny]
    for r_ in rows:   # stored rows keep the kind of the audit that first saw them: reclassify with the current type decoder
        if r_['kind'] == 'other C++ data' and c_type(r_['symbol']):
            r_['kind'] = 'typed static'
    reg = __import__('ob_util').load_registry()
    addr = {r['name']: a for a, r in reg.items() if not r.get('placeholder') and r.get('name')}
    pe = pefile.PE(str(ROOT / 'clients/2008-06/Roblox.exe'), fast_load=True)
    base, img = pe.OPTIONAL_HEADER.ImageBase, pe.get_memory_mapped_image()
    size = {'bool': 1, 'char': 1, 'signed char': 1, 'unsigned char': 1, 'short': 2, 'unsigned short': 2, 'int': 4, 'unsigned int': 4, 'long': 4,
            'unsigned long': 4, 'float': 4, 'double': 8, '__int64': 8, 'unsigned __int64': 8, 'void*': 4}
    fmt = {1: '<B', 2: '<H', 4: '<I', 8: '<Q'}
    lines = ['// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast',
             '// GENERATED by data_zero_audit.py --emit: globals the link left undefined (used only as data, so every access went to address 0).',
             '// Typed scalar statics and explicitly evidenced address globals use pinned initial values; unknown address globals remain STOPGAP zeroed blocks.', '']
    seen_ids = set()
    typed_idents = set()
    collided = []
    fwd_decls = []
    emitted, ns_blocks, c_names, blobs = 0, collections.defaultdict(list), [], []
    cname = re.compile(r'^_[A-Za-z]\w*$')
    mapnames = set()
    try:   # public names of the last link (decides which function pointers can be initialised by symbol)
        on_ = False
        for l_ in open(LINK / 'onebuild.map', errors='replace'):
            if 'Publics by Value' in l_:
                on_ = True
                continue
            q_ = l_.split()
            if on_ and len(q_) >= 4 and ':' in q_[0] and q_[3] != '<absolute>':
                mapnames.add(q_[1])
    except OSError:
        pass
    code = [(base + sec.VirtualAddress, base + sec.VirtualAddress + sec.Misc_VirtualSize) for sec in pe.sections if sec.Characteristics & 0x20000000]
    codeish = 0

    def is_code(n):
        """function by decoration (@fn_/func_ placeholders, ?..@@Q/R/S/T/U/V/Y/Z) or by address (name suffix or registry) inside .text"""
        if re.match(r'^[@_]?(?:fn|func|sub)_', n) or (n.startswith('?') and re.search(r'@@[QRSTUVYZ]', n)):
            return True
        m = re.search(r'(?:fn|func|sub|g|dat)_([0-9a-f]{8})', n)
        ad = int(m.group(1), 16) if m else (int(addr[n], 16) if n in addr else None)
        return ad is not None and any(lo <= ad < hi for lo, hi in code)

    mf_defined = set()   # names already DEFINED by a manual-first object (typed definitions): never shadow them with a zero stopgap
    try:
        import startup_reach as _sr
        mfo = json.loads((HERE / 'manual-first.json').read_text()).get('objects', {})
        for nm_ in mfo:
            for d_ in ('extras', 'native-extras', 'native-sources'):
                for cand in (nm_, 'optin_' + nm_):
                    p_ = OUT / d_ / cand
                    if p_.is_file():
                        mf_defined |= set(_sr.Obj(str(p_), _sr.read_retry(p_)).def_sect)
                        break
    except Exception:  # noqa: BLE001
        pass
    for r in rows:
        n, k = r['symbol'], r['kind']
        if n in mf_defined:
            continue
        if k in ('typed static', 'C name', 'address placeholder') and is_code(n):
            codeish += 1   # a function taken by address: zero data here would be called as code (PropMaxHealthT crash class)
            continue
        if k == 'typed static':
            t, ns, ident, fwds, isconst = c_type(n)
            fwd_decls.extend(fwds)
            sz = size.get(t, 4) if '*' not in t else 4
            val = 0
            a = addr.get(n)
            ma = re.match(r'^(?:g|dat)_([0-9a-f]{8})$', ident)
            if not a and ma:
                a = ma.group(1)   # address-named global: initial image from that address
            if a:
                off = int(a, 16) - base
                try:
                    val = struct.unpack(fmt[sz], img[off:off + sz])[0]
                except (struct.error, KeyError):
                    val = 0
            if t in ('float', 'double'):
                f = struct.unpack('<f' if sz == 4 else '<d', struct.pack(fmt[sz], val))[0]
                lit = repr(f) if math.isfinite(f) else '0'
                if sz == 4:
                    lit += 'f'
            elif t.endswith('*'):
                lit = '0'
                if t.rstrip('*').strip() in ('char', 'const char') and re.match(r'^s[A-Z]\w+$', ident):
                    lit = '"%s"' % ident[1:]
                    inferred = True
            else:
                lit = str(val)
            if isconst:
                decl = 'extern const %s %s; const %s %s = %s;' % (t, ident, t, ident, lit)
            else:
                decl = '%s %s = %s;' % (t, ident, lit)
            if (ns, ident) in seen_ids:   # same C++ name, different type = a different mangling in the original: only one can be defined from one TU
                collided.append(r)   # goes to the next OneBuildDataZeroN.cpp
                continue
            seen_ids.add((ns, ident))
            typed_idents.add(ident)
            if t.endswith('*') and lit.startswith('"'):
                decl += '   // INFERRED: Name constant string = identifier without the s prefix'
            ns_blocks[ns].append(decl)
            emitted += 1
        elif k in ('address placeholder', 'C name') and re.match(r'^_(?:dat|g)_([0-9a-f]{8})$', n):
            a = re.match(r'^_(?:dat|g)_([0-9a-f]{8})$', n).group(1)
            ga = int(a, 16) - base
            if n == '_g_009326f8':
                pin = ROOT / 'clients/2008-06/Roblox.exe'
                raw = img[ga:ga + 4] if 0 <= ga <= len(img) - 4 else b''
                if (hashlib.sha256(pin.read_bytes()).hexdigest() != '2fbbfdf8577b5b28ea198c14747613ba8fd83d094363b2b23fe2f9e587343764'
                        or a != '009326f8' or raw != b'\x00\x00\x80\x3f'):
                    raise RuntimeError('refusing inferred g_009326f8 provider: pinned image/address/value changed')
                blobs.append('extern "C" float g_009326f8 = 1.0f;   // INFERRED: pinned VA 0x009326f8 contains float 1.0f')
            else:
                wv = struct.unpack_from('<I', img, ga)[0] if 0 <= ga < len(img) - 4 else 0
                tgt = '%08x' % wv
                rn = reg.get(tgt, {}).get('name') or ''
                if any(lo <= wv < hi for lo, hi in code) and (('_fn_' + tgt) in mapnames or (rn and not rn.startswith('func_') and rn in mapnames)):
                    # Original initial word is a function address: use its compiler symbol, not zero or copied target bytes.
                    blobs.append('extern "C" void fn_%s(void); void (*%s)(void) = fn_%s;   // INFERRED: original initial word = function at %s' % (tgt, n[1:], tgt, tgt))
                else:
                    blobs.append('__declspec(align(16)) char %s[16];   // STOPGAP: untyped zeroed storage, replace with a typed definition' % n[1:])
            emitted += 1
        elif k == 'C name' and cname.match(n) and not n.startswith(('_fn_', '_dat_', '_g_', '_func_')):
            c_names.append(n[1:])
            emitted += 1
    deny = set(json.loads((HERE / 'one-build-extras/datazero-deny.json').read_text())) if (HERE / 'one-build-extras/datazero-deny.json').is_file() else set()
    c_names = [c for c in c_names if c not in deny]
    lines.extend(dict.fromkeys(fwd_decls))
    _of = HERE / 'one-build-extras/datazero-overlays.json'   # pinned value overlays {symbol: replacement line, null = drop}; source of truth, extracted from the hand-pinned cpp
    ovl = json.loads(_of.read_text()) if _of.is_file() else {}
    _key = re.compile(r'(\w+)(?:\[\d*\])?(?: = |;|\)\(void\) = )')
    def _ov(l_):
        m_ = _key.search(l_)
        return ovl.get(m_.group(1), l_) if m_ else l_
    blobs = [x for x in map(_ov, blobs) if x is not None]
    for ns_ in ns_blocks:
        ns_blocks[ns_] = [x for x in map(_ov, ns_blocks[ns_]) if x is not None]
    for ns, decls in ns_blocks.items():
        parts = [p for p in ns.split('::') if p]
        lines.append(' '.join('namespace %s {' % p for p in parts))
        lines.append(NL.join(decls))
        lines.append('}' * len(parts))
    typed_ids = typed_idents
    c_names = [c for c in c_names if c not in typed_ids and not c.startswith(('Interlocked', '_Interlocked'))]
    def _bid(b_):
        m_ = re.search(r'void \(\*(\w+)\)', b_) or re.search(r'char (\w+)\[', b_)
        return m_.group(1) if m_ else b_
    blobs = [b for b in blobs if _bid(b) not in typed_ids]
    lines.append('extern "C" {')
    for c in sorted(set(c_names)):
        lines.append('__declspec(align(16)) char %s[64];' % c)
    lines.extend(blobs)
    lines.append('}')
    dst = (Path(sys.argv[sys.argv.index('--out') + 1]) if '--out' in sys.argv else HERE / 'one-build-extras') / fname
    dst.write_text(NL.join(lines) + NL)
    print('emitted %d definitions -> %s (skipped %d code symbols, %d name collisions)' % (emitted, dst, codeish, len(collided)))
    return collided


def selfcheck(max_iter=6):
    """Compile the generated files; a C name that turns out to be a declared function (CoUninitialize, WaitForSingleObject...) goes to
    one-build-extras/datazero-deny.json and the files are regenerated."""
    import subprocess
    deny_f = HERE / 'one-build-extras/datazero-deny.json'
    for _ in range(max_iter):
        deny = set(json.loads(deny_f.read_text())) if deny_f.is_file() else set()
        bad = set()
        for n in ('OneBuildDataZero.cpp', 'OneBuildDataZero2.cpp', 'OneBuildDataZero3.cpp'):
            src = HERE / 'one-build-extras' / n
            if not src.is_file():
                continue
            code = ('import sys,pathlib;sys.path.insert(0,r"%s");sys.path.insert(0,r"%s");import native_check_runner as r;tc=r.selected_toolchain({});'
                    'p=pathlib.Path(sys.argv[1]);c,l=r.rebuild.run(tc,"cl",r.compiler_flags(p)+["/Fo"+str(p.with_suffix(".chk.obj")),str(p)],p.parent);print(l)'
                    % (ROOT / 'rebuild/2008-06/tests', HERE))
            out = subprocess.run([sys.executable, '-c', code, str(src)], capture_output=True, text=True, errors='replace').stdout
            src.with_suffix('.chk.obj').unlink(missing_ok=True)
            bad |= set(re.findall(r"error C\d+: '(\w+)' : (?:redefinition|differs)", out))
        if not (bad - deny):
            return
        deny_f.write_text(json.dumps(sorted(deny | bad)))
        rows = json.loads((HERE / 'one-build-extras/data-zero-rows.json').read_text())
        rest = emit(list(rows.values()))
        for i in (2, 3, 4):
            if not rest:
                break
            rest = emit(rest, 'OneBuildDataZero%d.cpp' % i)
        selfcheck()


if __name__ == '__main__':
    main()
    if '--emit' in sys.argv:
        # grow-only: once a global is defined here it stops being unresolved, so each audit lists only the remainder; keep every row ever seen
        store = HERE / 'one-build-extras/data-zero-rows.json'
        old = json.loads(store.read_text()) if store.is_file() else {}
        for r in json.loads((LINK / 'data-zero.json').read_text())['rows']:
            old.setdefault(r['symbol'], r)
        store.write_text(json.dumps(old, indent=0))
        rest = emit(list(old.values()))
        for i in (2, 3, 4):
            if not rest:
                break
            rest = emit(rest, 'OneBuildDataZero%d.cpp' % i)
        selfcheck()
