"""stg_pipeline.py [--map MAP] [--census] [--limit N] [--addrs A B ...] [--out stg2]   (run from link/; rerunnable)
Bulk stopgap -> exact per-function natives. Candidates: map first-definers whose obj comes from a stopgap/draft/AutoRecover source
(stopgap-list.txt + filename patterns), with a registry original address; --census adds stage5-census 'different' rows; --addrs adds explicit
ORIGINAL addresses. Per candidate: extract_fn.py ADDR (nc_build exact 100.00 + thr5_check), then a call-target check (our call relocs vs original
call sites by registry name: ours must be a superset-in-order match, placeholders func_/sub_ count as unverified). Exact + calls OK -> PREFIX-inserts.txt
(skips lines already present). Everything else -> PREFIX-manual.tsv (addr, symbol, reason). Already-done addresses are remembered in PREFIX-done.json."""
import sys, os, re, json, struct, subprocess, collections
H = os.path.dirname(os.path.abspath(__file__)); R = os.path.dirname(os.path.dirname(os.path.dirname(H)))
sys.path.insert(0, R); sys.path.insert(0, H)
from roc import match
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
a = sys.argv[1:]
def opt(n, d=None):
    return a[a.index(n) + 1] if n in a else d
MAP = opt('--map', os.path.join(R, 'out/one-build/run/playsolo90.map')); OUT = opt('--out', 'stg2'); LIMIT = int(opt('--limit', '100000'))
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
for l in ([] if '--only' in a else open(MAP, errors='replace')):  # --only: just --addrs (rounds.py)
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
    return [(reg.get('%08x' % int(i.op_str, 16)) or {}).get('name', '?') for i in md.disasm(t, int(addr, 16)) if i.mnemonic == 'call' and i.op_str.startswith('0x')]
def calls_ok(obj, addr, sym):
    ours = [n for n in (our_calls(obj, addr, sym) or []) if not n.startswith(('__ehhandler', '??_7'))]
    orig = orig_calls(addr)
    if ours is None: return False, 'no-sym'
    if len(ours) != len(orig): return False, 'call-count %d vs %d' % (len(ours), len(orig))
    bad = [(x[:40], y[:40]) for x, y in zip(ours, orig) if x != y and not re.match(r'(func_|sub_|\?)?', y) is None and not y.startswith(('func_', 'sub_', '?'))]
    mism = [(x[:50], y[:50]) for x, y in zip(ours, orig) if x != y and not y.startswith(('func_', 'sub_')) and y != '?']
    if mism: return False, 'call-mismatch %s' % mism[0]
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
    if ' OK ' not in line:
        man.append((addr, sym[:90], line.split(' FAIL ', 1)[-1][:120])); done[addr] = 'manual'; continue
    ins = line.split(' OK ', 1)[1].strip(); obj = ins.split('=', 1)[1]
    try: ok, why = calls_ok(obj, addr, sym)
    except Exception as e: ok, why = False, 'call-check error %r' % e  # one bad candidate must not kill the chunk
    if not ok: man.append((addr, sym[:90], 'exact but ' + why)); done[addr] = 'manual'; continue
    if ins not in have: open(ins_p, 'a').write(ins + '\n'); have.add(ins)
    done[addr] = 'exact'; nex += 1; print(addr, 'EXACT', why, flush=True)
json.dump(done, open(done_p, 'w'))
with open(os.path.join(H, OUT + '-manual.tsv'), 'a') as f:
    for m in man: f.write('\t'.join(m) + '\n')
print('candidates tried %d  exact %d  manual %d' % (n, nex, len(man)))
