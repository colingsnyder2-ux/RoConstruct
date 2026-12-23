"""tidy.py [--dry] [REL ...]: one consistent look for the client .cpp files. Joins `} namespace X {` seams left by merges, drops the
repeated explicit-instantiation note, then runs clang-format (Allman, tabs, 120 columns, includes never sorted). Files with #line are
left alone (their asserts embed __LINE__). The code with all whitespace, comments and joined seams removed must stay the same."""
import re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
L = Path(__file__).resolve().parents[3] / 'rebuild/2008-06/layout'; CF = r'C:\Program Files\LLVM\bin\clang-format.exe'
STYLE = ('{BasedOnStyle: Microsoft, Standard: c++03, UseTab: ForIndentation, IndentWidth: 4, TabWidth: 4, ColumnLimit: 120, SortIncludes: Never, NamespaceIndentation: All, '
         'PointerAlignment: Left, DerivePointerAlignment: false, ReflowComments: false, BreakStringLiterals: false, FixNamespaceComments: false, MaxEmptyLinesToKeep: 1, '
         'AllowShortFunctionsOnASingleLine: Inline, AllowShortIfStatementsOnASingleLine: Never, AllowShortLoopsOnASingleLine: false, AllowShortEnumsOnASingleLine: true, '
         'AccessModifierOffset: -4, BreakConstructorInitializers: BeforeColon, AlwaysBreakTemplateDeclarations: Yes, SpaceAfterTemplateKeyword: false, '
         'KeepEmptyLinesAtTheStartOfBlocks: false, SortUsingDeclarations: false, InsertBraces: false, RemoveBracesLLVM: false, PackConstructorInitializers: CurrentLine, '
         'AlignAfterOpenBracket: DontAlign, ContinuationIndentWidth: 4, SeparateDefinitionBlocks: Always, IndentExternBlock: NoIndent, IndentPPDirectives: None}')
TOK = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
NOTE = re.compile(r'(?m)^[ \t]*// Explicit instantiations: they give this file[^\n]*\n(?:[ \t]*//[^\n]*\n)*|^// Names or fields marked "// INFERRED:"[^\n]*\n')


def mask(t):   # same length, comments and strings blanked (braces inside them do not count)
    return TOK.sub(lambda m: re.sub(r'[^\n]', ' ', m[0]), t)


def seams(t):
    """close + reopen of the same namespace, with only blank space between -> one block"""
    n = 0
    while True:
        k = mask(t); st = []; hit = None
        for m in re.finditer(r'namespace\s+(\w+)\s*\{|\{|\}', k):
            if m[0] != '}': st.append((m[1], m.start())); continue
            if not st: return t, n
            name, _ = st.pop()
            if not name: continue
            a = re.compile(r'\s*namespace\s+%s\s*\{' % name).match(k, m.end())
            if a and not t[m.end():a.end()].count('//') and '/*' not in t[m.end():a.end()] and all(x[0] for x in st): hit = (m.start(), a.end()); break
        if not hit: return t, n
        a = t.rfind('\n', 0, hit[0]) + 1
        t = t[:a if not t[a:hit[0]].strip() else hit[0]].rstrip() + '\n' + t[hit[1]:]; n += 1


def bare(t, seam=True):
    t = TOK.sub(lambda m: '' if m[0].startswith(('//', '/*')) else m[0], t)
    return re.sub(r'\s+', '', t)


def one(p):
    b = p.read_bytes().decode('latin-1'); t = b.replace('\r\n', '\n')
    if re.search(r'(?m)^\s*#\s*line\b', t) or p.name == 'LinkerAliases.cpp' or 'raknet30' in p.parts or re.search(r'\bSTR\(|#\s*define\s+\w+\([^)]*\)\s+#\w', t): return p, None, ''
    s, n = seams(NOTE.sub('', t))
    if len(bare(t)) - len(bare(s)) < 0 or (n == 0 and bare(t) != bare(s)): return p, None, 'seam check'
    r = subprocess.run([CF, '--style=' + STYLE, '--assume-filename=x.cpp'], input=s.encode('latin-1'), capture_output=True)
    f = r.stdout.decode('latin-1').replace('\r\n', '\n')
    if r.returncode or bare(f) != bare(s): return p, None, 'format check'
    return p, ((f.replace('\n', '\r\n') if '\r\n' in b else f) if f != t else None), ''


if __name__ == '__main__':
    a = [x for x in sys.argv[1:] if x != '--dry']; ps = [L / x for x in a] or [p for p in sorted((L / 'client').rglob('*.cpp')) if not p.name.startswith('ABSORB_')]; n = 0
    with ThreadPoolExecutor(12) as ex:
        for p, f, why in ex.map(one, ps):
            if why: print('skipped', p.relative_to(L).as_posix(), why)
            if f is None: continue
            n += 1
            if '--dry' not in sys.argv: p.write_bytes(f.encode('latin-1'))
    print(n, 'files changed of', len(ps))
