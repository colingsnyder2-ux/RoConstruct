#!/usr/bin/env python3
"""T5 diagnostics: make every Emscripten invoke_* wrapper in the linked engine
JS null-safe and logged. A null table entry then prints
  [invoke-null] invoke_viiiffffffff index=13243
and the call is skipped instead of trapping, so bring-up can continue and the
log names every missing indirect target. This patches the *deployed* JS only
(the source build is untouched); remove once the null entries are explained.
Usage: python t5_patch_invoke.py <engine.js>
"""
import re, sys
from pathlib import Path

p = Path(sys.argv[1])
s = p.read_text(encoding='utf-8', errors='ignore')
pat = re.compile(
    r'function (invoke_\w+)\(index((?:,\w+)*)\) \{\n'
    r'  var sp = stackSave\(\);\n'
    r'  try \{\n'
    r'    (return )?getWasmTableEntry\(index\)\(([^)]*)\);')
n = 0
def repl(m):
    global n
    n += 1
    name, extra, ret, args = m.group(1), m.group(2), m.group(3) or '', m.group(4)
    return (f'function {name}(index{extra}) {{\n'
            f'  var sp = stackSave();\n'
            f'  try {{\n'
            f'    var __fn = getWasmTableEntry(index);\n'
            f"    if (!__fn) {{ console.log('[invoke-null] {name} index=' + index); return; }}\n"
            f'    {ret}__fn({args});')
s2 = pat.sub(repl, s)
p.write_text(s2, encoding='utf-8')
print(f'patched {n} invoke wrappers in {p}')
