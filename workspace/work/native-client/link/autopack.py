"""autopack.py [N]: R1 packaging round (no agent). For pool rows stuck on 'no native-flags' / 'no out-of-line definition',
cut the function's own definition out of its known source (rounds/src.json), wrap it as a hand-written Fn_ADDR.cpp
(source's #includes + flag variants) and let stg_pipeline prove it. Only EXACT survives; failed files are removed.
Never overwrites an existing Fn file."""
import sys, os, re, json, subprocess, shutil
H = os.path.dirname(os.path.abspath(__file__)); NC = os.path.join(H, '../../../rebuild/2008-06/native-classes')
S = json.load(open(os.path.join(H, 'rounds/state.json'))); SRC = json.load(open(os.path.join(H, 'rounds/src.json')))
reg = json.load(open(os.path.join(H, '../../2008-06/identity-registry.json')))
BASE = '/O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS'
VARIANTS = ['', ' /fp:fast', ' /D_AFXDLL']  # the three flag sets agents used for these rows (R3 batches 1-5)
def body(text, sym):
    """definition of Class::method from undname-style pieces of the mangled name: '?meth@Class@...'"""
    m = re.match(r'\?(\w+)@(\w+)@', sym)
    if not m: return None
    meth, cls = m[1], m[2]
    for d in re.finditer(r'^[^\n;{}]*\b%s::%s\s*\([^;{]*?\)[^;{]*\{' % (cls, meth), text, re.M):
        i, n = d.end(), 1
        while n and i < len(text): n += {'{': 1, '}': -1}.get(text[i], 0); i += 1
        if not n:
            ns, depth = [], 0  # namespaces open at the definition: (name, brace depth at open)
            for t in re.finditer(r'namespace\s+(\w+)\s*\{|[{}]', text[:d.start()]):
                if t[1]: ns.append((t[1], depth)); depth += 1
                elif t[0] == '{': depth += 1
                else:
                    depth -= 1
                    if ns and ns[-1][1] == depth: ns.pop()
            return ''.join('namespace %s {\n' % x for x, _ in ns) + text[d.start():i] + '\n' + '}' * len(ns)
    return None
def run(addrs):
    return subprocess.run([sys.executable, 'stg_pipeline.py', '--only', '--redo', '--out', 'rounds-r1', '--src', '../../../rebuild/2008-06/native-classes/Fn_ADDR.cpp', '--addrs'] + addrs, cwd=H, capture_output=True, text=True).stdout
BUSY = {l.split('	')[0] for f in os.listdir(os.path.join(H, 'rounds')) if f.startswith(('r3-batch', 'mis-batch')) for l in open(os.path.join(H, 'rounds', f))}  # rows an agent may be editing
todo = [a for a, v in S.items() if a not in BUSY and v['st'] == 'manual' and re.match(r'no (native-flags|out-of-line)', v['why']) and a in SRC and not os.path.exists(os.path.join(NC, 'Fn_%s.cpp' % a))]
todo = todo[:int(sys.argv[1])] if len(sys.argv) > 1 else todo
made = {}
for a in todo:
    t = open(SRC[a], errors='replace').read(); b = body(t, S[a]['sym'])
    if not b: continue
    inc = ''.join(l + '\n' for l in t.splitlines() if re.match(r'\s*#\s*(include|pragma once)|using namespace', l) and 'pragma once' not in l)
    made[a] = (inc, b, os.path.basename(SRC[a]))
ex = set()
for v in VARIANTS:
    left = [a for a in made if a not in ex]
    if not left: break
    left = [a for a in left if not os.path.exists(os.path.join(NC, 'Fn_%s.cpp' % a)) or 'autopack' in open(os.path.join(NC, 'Fn_%s.cpp' % a), errors='replace').read(300)]  # never clobber a file someone else wrote meanwhile
    for a in left:
        inc, b, src = made[a]
        open(os.path.join(NC, 'Fn_%s.cpp' % a), 'w').write('// native-flags: %s%s\n// %s hand-written: autopack (body of %s from %s)\n%s\n%s\n' % (BASE, v, a, S[a]['sym'][:60], src, inc, b))
    out = run(left)
    ex |= {l.split()[0] for l in out.splitlines() if ' EXACT ' in l}
for a in made:
    p = os.path.join(NC, 'Fn_%s.cpp' % a)
    if a not in ex and os.path.exists(p) and 'autopack' in open(p, errors='replace').read(300): os.remove(p)
print('autopack: tried %d (body found %d) exact %d -> rounds-r1-inserts.txt' % (len(todo), len(made), len(ex)))
