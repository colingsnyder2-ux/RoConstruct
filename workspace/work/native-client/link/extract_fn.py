"""extract_fn.py ADDR [ADDR ...] [--src FILE.cpp] [--out PREFIX]  (run from link/)
Per-function unit extractor: for each ADDR find the native source defining the function (registry name -> stage5-census source, else a
scan of native-classes only), write native-classes/Fn_<ADDR>.cpp (that function + the file's preprocessor lines, native-flags minus
/D_AFXDLL), nc_build it (exact 100.00 required), run thr5_check (0 non-COMDAT defs, nothing canonical lacks) and print the inserts line
(PREDECESSOR_BASENAME=obj, right before canonical's first definer). Failures print ADDR FAIL <one-line reason>.
Plain member/free functions only; template instantiations report 'template instantiation: manual'.
--out PREFIX appends the inserts lines to PREFIX-inserts.txt."""
import sys, os, re, json, subprocess
from pathlib import Path
H = Path(__file__).resolve().parent; R = H.parents[2]; NC = R / 'rebuild/2008-06/native-classes'
sys.path.insert(0, str(H)); import objdefs, thr5_check
UND = next(p for p in (R / 'tools/vc2008rtm/Program Files/Microsoft Visual Studio 9.0/VC/bin/undname.exe', R / 'tools/msvc800sp1/VC/bin/undname.exe') if p.exists())
reg = json.load(open(R / 'work/2008-06/identity-registry.json'))
census = json.load(open(os.environ['ROC_SRCMAP'])) if os.environ.get('ROC_SRCMAP') else {}  # rounds.py: addr -> source (layout objs)
for l in open(H / 'stage5-census.tsv', encoding='utf-8'):
    c = l.rstrip('\n').split('\t')
    if len(c) > 3 and re.fullmatch(r'[0-9a-f]{8}', c[0]) and c[3] == 'exact': census[c[0]] = c[2]

def plain(sym):
    t = subprocess.run([str(UND), sym], capture_output=True, text=True).stdout
    m = re.search(r'is :- "(.*?)"', t); return m and m[1]

def balanced(t, i, o, c):
    d = 0
    for k in range(i, len(t)):
        if t[k] == o: d += 1
        elif t[k] == c:
            d -= 1
            if d == 0: return k
    return -1

V = 0
_HD = {}
def hdrs(names):
    """headers (relative to native-headers) defining class NAME, shortest path first; cached scan"""
    base = R / 'rebuild/2008-06/native-headers'
    if not _HD:
        for f in base.rglob('*.h'):
            try: tx = f.read_text(encoding='utf-8', errors='replace')
            except OSError: continue
            for m in re.finditer(r'\b(?:class|struct)\s+(?:__declspec\(\w+\)\s+)?(\w+)\b[^;{]*\{', tx):
                _HD.setdefault(m[1], []).append(f.relative_to(base).as_posix())
    return sorted({min(_HD[n], key=lambda x: (len(x), x)) for n in names if n in _HD})

def tmpl(addr, sym, pl, src):
    """template mode: explicit instantiation of exactly this member, built from the undecorated name."""
    q = re.sub(r'\b\b(?:class|struct|union|enum)\s+', '', re.sub(r'^(?:public|private|protected):\s*(?:static\s+|virtual\s+)?', '', pl))
    q = q.replace('&char * ', '')  # undname spells a char-array non-type template argument &char * NAME
    q = re.sub(r'\s*__(?:thiscall|cdecl|stdcall)\s*', ' ', q).strip()
    d = 0; i = None
    for k, ch in enumerate(q):
        d += ch == '<'; d -= ch == '>'
        if ch == '(' and d == 0: i = k; break
    head, tail = q[:i], q[i:]
    d = 0; sp = -1
    for k, ch in enumerate(head):
        d += ch == '<'; d -= ch == '>'
        if ch == ' ' and d == 0: sp = k
    ret, name = (head[:sp].strip() + ' ', head[sp + 1:]) if sp >= 0 else ('', head)
    s_ = src or census.get(addr)
    f = NC / s_ if s_ else None
    if not f or not f.is_file(): raise ValueError('no source for flags/includes')
    t = f.read_text(encoding='utf-8-sig', errors='replace')
    fm = re.search(r'^// native-flags: .*$', t, re.M)
    flags = fm[0] if fm else '// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS'  # runner default profile minus /D_AFXDLL
    pp = [ln for ln in t.split(chr(10)) if re.match(r'#\s*(include|undef|define|pragma)\b|using\s+namespace\b', ln)]
    pp = list(dict.fromkeys(pp))
    if V == 0:   # minimal: std/boost basics + headers that define the RBX/G3D classes named in the signature
        names = set(re.findall(r'(?:RBX|G3D|Ogre)::(?:\w+::)*(\w+)', pl))
        pp = ['#include <vector>', '#include <string>', '#include <memory>', '#include <map>', '#include <set>', '#include <algorithm>',
              '#include <boost/shared_ptr.hpp>', '#include <boost/any.hpp>'] + ['#include "%s"' % h for h in hdrs(names)]
    elif V == 1:  # source includes minus MFC/ATL-bound ones
        pp = [l for l in pp if not re.search(r'LuaHtml|afx|CLua|Dialog|Browser|Wnd|MainFrame|atl', l, re.I)]
    out = NC / ('Fn_%s.cpp' % addr)
    out.write_text((flags if V == 3 else flags.replace(' /D_AFXDLL', '')) + chr(10) + '// %s %s as its own unit (template mode, extract_fn.py; includes from %s), no afx prelude.' % (addr, pl, f.name) + chr(10)
                   + chr(10).join(pp) + chr(10) + chr(10) + 'template %s%s%s;' % (ret, name, tail) + chr(10), encoding='utf-8', newline='')
    return out, sym

def gen(addr, src=None):
    """-> (path, symbol) or raises ValueError(reason)"""
    r = reg.get(addr) or {}
    _hw = NC / ('Fn_%s.cpp' % addr)  # R3 subagents: a Fn file whose 2nd line says 'hand-written' (needs file-local helpers/own flags) is built as is
    if _hw.exists() and ('generated by extract_fn' not in (_hw.read_text(encoding='utf-8', errors='replace').splitlines() + ['', ''])[1] or any('// PARKED:' in l for l in _hw.read_text(encoding='utf-8', errors='replace').splitlines()[:3])):  # parked = someone edited it; any file extract_fn did not generate is someone's work: build as is, never regenerate
        ov = re.search(r'^// roc-sym: (\S+)', _hw.read_text(encoding='utf-8', errors='replace'), re.M)  # registry label wrong/placeholder (??_E vs ??_G, func_ADDR): the file names the real symbol; bytes are still checked at addr
        if ov: return _hw, ov[1]
        if r.get('name') and not r.get('placeholder'): return _hw, r['name']
    if not r or r.get('placeholder'): raise ValueError('no registry name')
    sym = r['name']; pl = plain(sym)
    if not pl or '`' in pl: raise ValueError('undname unusable: %s' % (pl or '?')[:40])
    _nm = re.split(r'__(?:thiscall|cdecl|stdcall|fastcall) ', pl.split('(')[0])[-1]  # callee name only: a template return type is not a template member
    if '<' in _nm and '::' in _nm: return tmpl(addr, sym, pl, src)
    m = re.search(r'([\w:]+?(?:<[^()]*>)?(?:::[~\w]+)?)\((.*)\)(?:\s*const)?\s*(?:volatile)?$', pl)
    if not m: raise ValueError('cannot parse undname')
    qn, args = m[1], m[2]
    if '<' in _nm and '::' in _nm.split('<')[0] or '<' in qn: raise ValueError('template instantiation: manual')
    parts = qn.split('::'); meth = parts[-1]; cls = parts[-2] if len(parts) > 1 else None
    nargs = 0 if args.strip() in ('', 'void') else 1 + sum(1 for _i, _c in enumerate(args) if _c == ',' and args[:_i].count('<') == args[:_i].count('>'))  # top-level commas only (template args have commas)
    s = src or census.get(addr)
    cands = [NC / s] if s else [p for p in NC.glob('*.cpp') if addr in p.read_text(encoding='utf-8', errors='replace')]
    if not cands: raise ValueError('no source found')
    for f in cands:
        t = f.read_text(encoding='utf-8-sig', errors='replace')
        pat = re.compile((r'(?<![\w:])(?:%s::)?%s\s*\(' % (re.escape(cls), re.escape(meth))) if cls else (r'(?<![\w:])%s\s*\(' % re.escape(meth)))
        for mm in pat.finditer(t):
            o = mm.end() - 1; c = balanced(t, o, '(', ')')
            if c < 0: continue
            after = t[c + 1:c + 400]
            hm = re.match(r'\s*(?:const)?\s*(:[^{;]*)?\{', after)
            if not hm: continue
            argtxt = t[o + 1:c]; n = 0 if argtxt.strip() in ('', 'void') else 1 + len(re.findall(r',(?![^<(]*[>)])', argtxt))
            if n != nargs: continue
            b = c + 1 + hm.end() - 1; e = balanced(t, b, '{', '}')
            ls = t.rfind('\n', 0, mm.start()) + 1
            # include contiguous preceding comment / template lines
            while True:
                pv = t.rfind('\n', 0, ls - 1) + 1
                if pv < ls and re.match(r'\s*(//|template\s*<)', t[pv:ls]): ls = pv
                else: break
            body = t[ls:e + 1]
            # enclosing namespaces
            ns = []; stack = []; i = 0; pre = t[:ls]
            for tok in re.finditer(r'namespace\s+(\w+)\s*\{|\{|\}|//[^\n]*|"(?:\\.|[^"\\])*"', pre):
                g = tok.group(0)
                if g.startswith('namespace'): stack.append(tok[1])
                elif g == '{': stack.append(None)
                elif g == '}':
                    if stack: stack.pop()
            ns = [x for x in stack if x]
            if None in stack: raise ValueError('function inside a non-namespace block')
            lines = t.split('\n'); flags = lines[0] if lines[0].startswith('// native-flags:') else None
            if not flags:
                fm = re.search(r'^// native-flags: .*$', t, re.M); flags = fm and fm[0]
            if not flags: raise ValueError('no native-flags')
            if V != 3: flags = flags.replace(' /D_AFXDLL', '')  # V3: MFC/XTP sources keep it (R3 batch1: 6 units needed it); thr5_check still guards extra defs
            pp = []; depth = 0
            for ln in t.split('\n'):
                if depth == 0 and re.match(r'#\s*(include|undef|define|pragma)\b|using\s+namespace\b', ln) and ln not in pp: pp.append(ln)
                depth += ln.count('{') - ln.count('}')
            out = NC / ('Fn_%s.cpp' % addr)
            txt = '%s\n// %s %s as its own unit (generated by extract_fn.py from %s), no afx prelude; body identical to the source unit.\n%s\n\n%s%s\n%s\n' % (
                flags, addr, pl, f.name, '\n'.join(pp), ''.join('namespace %s\n{\n' % x for x in ns), body, '}\n' * len(ns))
            out.write_text(txt, encoding='utf-8', newline='')
            return out, sym
    raise ValueError('no out-of-line definition in %s (inline header or template member: manual)' % ', '.join(c.name for c in cands[:2]))

_CM = []
def canon_unres():
    """text of the canonical link log (its unresolved-symbol lines): a new COMDAT named there would be picked up by the link"""
    if not _CU: _CU.append(open(R / 'out/one-build/link' / (open(H / 'canonical.gate').read().split()[1] + '.link.log'), errors='ignore').read())
    return _CU[0]
_CU = []
def canon_map():
    """names in the canonical link's map (libs, CRT and imports included)"""
    if not _CM:
        n = open(H / 'canonical.gate').read().split()[1]
        _CM.append({l.split()[1] for l in open(R / 'out/one-build/run' / (n + '.map'), errors='ignore') if l.startswith(' 000') and len(l.split()) > 1})
        for f in H.glob('rounds-*-objs.txt'):  # pending whole-obj adds (class units) land in the same gate
            for p in open(f).read().split():
                if os.path.exists(p): _CM[0].update(objdefs.syms(p))
    return _CM[0]
def first_definer(sym):
    rsp = [l.strip() for l in open(H / 'canonical.rsp')]
    for i, l in enumerate(rsp):
        p = l.strip('"')
        if p.lower().endswith('.obj') and os.path.exists(p) and sym in objdefs.syms(p): return i, p, os.path.basename(next(rsp[j] for j in range(i - 1, -1, -1) if rsp[j].strip('"').lower().endswith('.obj')).strip('"'))  # predecessor = previous OBJ line (an /alternatename line gave a garbage key)
    return None

def main(argv):
    out = argv[argv.index('--out') + 1] if '--out' in argv else None
    src = argv[argv.index('--src') + 1] if '--src' in argv else None
    addrs = [a for a in argv if re.fullmatch(r'[0-9a-f]{8}', a)]
    global V
    res = {}
    todo = list(addrs)
    for V in (0, 1, 2, 3):
      built = []
      for a in todo:
          try: built.append((a,) + gen(a, src))
          except ValueError as e: res[a] = 'FAIL ' + str(e)
      for k in range(0, len(built), 8):
          grp = built[k:k + 8]
          o = subprocess.run([sys.executable, str(H / 'nc_build.py')] + ['%s:%s:%s' % (p, a, s) for a, p, s in grp], capture_output=True, text=True, cwd=str(R)).stdout
          for a, p, s in grp:
              m = re.search(r'^%s ok (.*?) %s:(\w+):([\d.]+)' % (re.escape(p.stem), a), o, re.M)
              if not m: res[a] = 'FAIL compile (see nc_build)'; continue
              if m[2] != 'exact': res[a] = 'FAIL %s %s' % (m[2], m[3]); continue
              nc, notc = thr5_check.check(m[1])
              if nc: res[a] = 'FAIL %d non-COMDAT defs: %s' % (len(nc), nc[0][:50]); continue
              if notc and all(u == s or '??' + s[1:s.index('@@', 2) + 2] in u for u in notc):  # missing function: only its own symbol (+ its own function-local statics/guards, which the original fn had too) is new -> add the obj (no winner to insert before)
                  nu = [u for u in objdefs.syms(m[1], True) if u not in thr5_check._D and u not in canon_map()]  # every callee must already link, else stable unresolved grows
                  res[a] = 'ADD %s' % m[1] if not nu else 'FAIL add-obj needs unlinked %d: %s' % (len(nu), nu[0][:60]); continue
              # notc are all COMDAT here (nc empty): an inline helper the fn fully inlined still emits its COMDAT, as the original's
              # inline did; nothing in canonical references it (not in canonical's unresolved link log) -> /OPT:REF discards it (bd2: 0043e140, 00431160)
              if notc and any(u in canon_unres() for u in notc): res[a] = 'FAIL %d defs canonical lacks: %s' % (len(notc), notc[0][:50]); continue
              nu = [u for u in objdefs.syms(m[1], True) if u not in thr5_check._D and u not in canon_map()]  # same link precheck as ADD: extern stand-ins for unit statics compile exact but never resolve (playsolo116)
              if nu: res[a] = 'FAIL needs unlinked %d: %s' % (len(nu), nu[0][:60]); continue
              fd = first_definer(s)
              res[a] = 'OK %s=%s' % (fd[2], m[1]) if fd else 'FAIL no canonical definer'
      todo = [a for a in todo if res[a] == 'FAIL compile (see nc_build)' or V == 2 and not res[a].startswith('OK ')]  # V3 retries every miss with /D_AFXDLL kept
    for a in addrs: print(a, res[a])
    if out:
        with open(H / (out + '-inserts.txt'), 'a') as f:
            for a in addrs:
                if res[a].startswith('OK '): f.write(res[a][3:] + '\n')

if __name__ == '__main__': main(sys.argv[1:])
