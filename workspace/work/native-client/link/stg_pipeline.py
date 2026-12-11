"""stg_pipeline.py [--map MAP] [--census] [--limit N] [--addrs A B ... (only those; add --all for the full candidate sweep too)] [--out stg2]   (run from link/; rerunnable)
Bulk stopgap -> exact per-function natives. Candidates: map first-definers whose obj comes from a stopgap/draft/AutoRecover source
(stopgap-list.txt + filename patterns), with a registry original address; --census adds stage5-census 'different' rows; --addrs adds explicit
ORIGINAL addresses. Per candidate: extract_fn.py ADDR (nc_build exact 100.00 + thr5_check), then a call-target check (our call relocs vs original
call sites by registry name: ours must be a superset-in-order match, placeholders func_/sub_ count as unverified). Exact + calls OK -> PREFIX-inserts.txt
(skips lines already present). Everything else -> PREFIX-manual.tsv (addr, symbol, reason). Already-done addresses are remembered in PREFIX-done.json."""
import sys as _s
if len(_s.argv) < 2 or _s.argv[1] in ('-h', '--help'): print(__doc__); _s.exit(0)
import sys, os, re, json, struct, subprocess, collections
H = os.path.dirname(os.path.abspath(__file__)); R = os.path.dirname(os.path.dirname(os.path.dirname(H)))
sys.path.insert(0, R); sys.path.insert(0, H)
from roc import match
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
a = sys.argv[1:]
def opt(n, d=None):
    return a[a.index(n) + 1] if n in a else d
MAP = opt('--map', os.path.join(R, 'out/one-build/run/%s.map' % open(os.path.join(H, 'canonical.gate')).read().split()[1])); OUT = opt('--out', 'stg2'); LIMIT = int(opt('--limit', '100000'))
reg = json.load(open(os.path.join(R, 'work/2008-06/identity-registry.json')))
n2a = collections.defaultdict(list)
for k, v in reg.items():
    if isinstance(v, dict) and v.get('name') and not v.get('placeholder'): n2a[v['name']].append(k)
def norm(n): return re.sub(r'[UV](?=[A-Za-z_][A-Za-z0-9_]*@)', 'X', n)
n2n = collections.defaultdict(list)
for _n, _a in n2a.items(): n2n[norm(_n)].extend(_a)
NCD = os.path.join(R, 'rebuild/2008-06/native-classes')
sg = {l.strip()[:-4] + '.obj' for l in open(os.path.join(H, 'stopgap-list.txt')) if l.strip()}
sg |= {f[:-4] + '.obj' for f in os.listdir(NCD) if re.match(r'(AutoRecover|Stopgap|L4_.*Stopgap)', f) and f.endswith('.cpp')}
done_p = os.path.join(H, OUT + '-done.json'); done = json.load(open(done_p)) if os.path.exists(done_p) else {}
cand = collections.OrderedDict()
for l in ([] if ('--only' in a or '--addrs' in a and '--all' not in a) else open(MAP, errors='replace')):  # --only: just --addrs (rounds.py)
    m = re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+f\s+(\S.*)$', l)
    if m and not m[1].startswith(('__', '??__E', '??__F')) and not re.search(r'@ATL@|ATL@@|\?Atl|\?Afx|@std@@|@boost@@|@_STL', m[1]) and m[3].strip().split()[-1] in sg:
        ad = n2a.get(m[1], []) or n2n.get(norm(m[1]), []) or ([x.group(1)] if (x := re.search(r'(?:fn_|Local_|sub_)([0-9a-f]{8})', m[1])) and x.group(1) in reg else [])
        if len(ad) == 1: cand.setdefault(ad[0], m[1])
        elif ad == []: cand.setdefault('NOADDR:' + m[1], m[1])
if '--census' in a:
    for l in open(os.path.join(H, 'stage5-census.tsv'), encoding='utf-8'):
        c = l.rstrip('\n').split('\t')
        if len(c) > 4 and re.fullmatch(r'[0-9a-f]{8}', c[0]) and c[3] == 'different': cand.setdefault(c[0], c[1])
if '--addrs' in a:
    for x in a[a.index('--addrs') + 1:]:  # --src TEMPLATE (ADDR substituted) must come before --addrs
        if re.fullmatch(r'[0-9a-f]{8}', x): cand.setdefault(x, (reg.get(x) or {}).get('name', '?'))
md = Cs(CS_ARCH_X86, CS_MODE_32)
def our_calls(obj, addr, sym):
    d = open(obj, 'rb').read(); symoff, nsym = struct.unpack_from('<II', d, 8); nsec = struct.unpack_from('<H', d, 2)[0]; opt_ = struct.unpack_from('<H', d, 16)[0]; st = symoff + nsym * 18
    def nm(i):
        o = symoff + i * 18; n = d[o:o + 8]
        if n[:4] == b'\0\0\0\0':
            so = struct.unpack('<I', n[4:])[0]; return d[st + so:d.index(b'\0', st + so)].decode()
        return n.rstrip(b'\0').decode()
    secs = []
    for i in range(nsec):
        rp, rl, nr = struct.unpack_from('<IIH', d, 20 + opt_ + i * 40 + 20)[0:3] if False else (struct.unpack_from('<I', d, 20 + opt_ + i * 40 + 24)[0], 0, struct.unpack_from('<H', d, 20 + opt_ + i * 40 + 32)[0]); secs.append((rp, nr))
    i = 0
    while i < nsym:
        o = symoff + i * 18; val, sec, typ, sc, na = struct.unpack_from('<IhHBB', d, o + 8)
        if sec > 0 and nm(i) == sym:
            rp, nr = secs[sec - 1]; out = []
            for k in range(nr):
                va, si, ty = struct.unpack_from('<IIH', d, rp + k * 10)
                if ty == 20: out.append(nm(si))
            return out
        i += 1 + na
    return None
def orig_calls(addr):
    t, tr, _ = match.target('2008-06', addr)
    a0 = int(addr, 16)  # tail-call jmps leaving the function are REL32 relocs in the obj too
    global OADDR; ins = [i for i in md.disasm(t, a0) if i.op_str.startswith('0x') and i.mnemonic in ('call', 'jmp') and not a0 <= int(i.op_str, 16) < a0 + len(t)]  # in-function calls (SEH funclets) carry no reloc
    OADDR = ['%08x' % int(i.op_str, 16) for i in ins]
    return [(reg.get(x) or {}).get('name', '?') for x in OADDR]
_EX = []
def folded(x, oa):
    """/OPT:ICF in the original folds identical bodies under one registry name: accept our callee x when its linked body
    (latest canonical exe, --map) normalizes equal to the original at oa."""
    if not _EX:
        import pefile
        va = {}
        for l in open(MAP, errors='replace'):
            m = re.match(r'\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s', l)
            if m: va.setdefault(m[1], int(m[2], 16))
        pe = pefile.PE(MAP[:-4] + '.exe', fast_load=True); _EX.extend([va, pe.get_memory_mapped_image(), pe.OPTIONAL_HEADER.ImageBase])
    va, im, base = _EX
    if x not in va: return False
    t, _, _ = match.target('2008-06', oa)
    def nm(b, a): return [(i.mnemonic, re.sub(r'0x[0-9a-f]{5,8}', 'A', i.op_str)) for i in md.disasm(b, a)]
    o = nm(t, int(oa, 16)); ours = nm(bytes(im[va[x] - base:va[x] - base + len(t)]), va[x])
    return len(o) > 0 and ours[:len(o)] == o
def calls_ok(obj, addr, sym):
    ours = [n for n in (our_calls(obj, addr, sym) or []) if not n.startswith(('__ehhandler', '??_7')) and n != sym]  # self-recursion: orig side drops in-function targets too
    orig = orig_calls(addr)
    if ours is None: return False, 'no-sym'
    if len(ours) != len(orig): return False, 'call-count %d vs %d' % (len(ours), len(orig))
    mism = [(x[:50], y[:50], x, OADDR[k]) for k, (x, y) in enumerate(zip(ours, orig)) if x != y and not set(n2a.get(x, [])) & {OADDR[k] for k, yy in enumerate(orig) if yy == y} and not y.startswith(('func_', 'sub_')) and y != '?']
    # folded callee: the registry has one name per address, ours may name another identical-code alias -> accept when our name maps to the same address
    mism = [m for m in mism if not folded(m[2], m[3])]
    if mism: return False, 'call-mismatch %s' % (mism[0][:2],)
    return True, 'ok(%d unverified)' % sum(1 for y in orig if y.startswith(('func_', 'sub_')) or y == '?')
ins_p = os.path.join(H, OUT + '-inserts.txt'); have = set(open(ins_p).read().split('\n')) if os.path.exists(ins_p) else set()
man = []; nex = 0; n = 0
for addr, sym in cand.items():
    if n >= LIMIT: break
    if addr in done and '--redo' not in a: continue  # --redo: retry (R3 subagents)
    n += 1
    if addr.startswith('NOADDR:'): man.append((addr[7:], sym[:90], 'no-original-address-in-registry (needs identity)')); continue
    r = subprocess.run([sys.executable, os.path.join(H, 'extract_fn.py'), addr] + (['--src', opt('--src').replace('ADDR', addr)] if '--src' in a else []), capture_output=True, text=True, cwd=H)
    line = [x for x in r.stdout.splitlines() if x.startswith(addr)]
    line = line[-1] if line else addr + ' FAIL no-output'
    add = ' ADD ' in line  # missing function: whole new obj (extract_fn: its own symbol is the only def canonical lacks)
    if ' OK ' not in line and not add:
        man.append((addr, sym[:90], line.split(' FAIL ', 1)[-1][:120])); done[addr] = 'manual'; continue
    ins = line.split(' ADD ' if add else ' OK ', 1)[1].strip(); obj = ins.rsplit('=', 1)[-1]
    _f = os.path.join(H, '../../../rebuild/2008-06/native-classes/Fn_%s.cpp' % addr); _ov = re.search(r'^// roc-sym: (\S+)', open(_f, errors='replace').read(), re.M) if os.path.exists(_f) else None
    if _ov: sym = _ov[1]  # hand-written file names the real symbol (registry label wrong)
    try: ok, why = calls_ok(obj, addr, sym)
    except Exception as e: ok, why = False, 'call-check error %r' % e  # one bad candidate must not kill the chunk
    if not ok: man.append((addr, sym[:90], 'exact but ' + why)); done[addr] = 'manual'; continue
    if add: open(os.path.join(H, OUT + '-objs.txt'), 'a').write(ins + '\n')
    elif ins not in have: open(ins_p, 'a').write(ins + '\n'); have.add(ins)
    done[addr] = 'exact'; nex += 1; print(addr, 'EXACT', why, flush=True)
json.dump(done, open(done_p, 'w'))
with open(os.path.join(H, OUT + '-manual.tsv'), 'a') as f:
    for m in man: f.write('\t'.join(m) + '\n')
print('candidates tried %d  exact %d  manual %d' % (n, nex, len(man)))
