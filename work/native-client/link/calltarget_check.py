"""calltarget_check.py EXE MAP [ORIG_EXE] : wrong-call-target catcher (class: ContentProvider::find -> mined func_00465210 -> tail jmp -> find<RunService>).
For each function of our exe whose map name has an original address (registry name, or func_XXXXXXXX), pair the out-of-function E8/E9 sites of ours and the
original in order, resolve our target through up to 3 tail-jmp hops to map names and the original target to its registry name, flag MISMATCH when the
original name is not among our final node's names. Writes calltarget.tsv (our_fn, site, our_target, orig_target, hops) next to this script; prints a summary."""
import sys, re, json, bisect, collections, os, time
from pathlib import Path
import pefile, capstone
H = Path(__file__).resolve().parent; R = H.parents[2]
exe = Path(sys.argv[1]); mp = Path(sys.argv[2])
orig = Path(sys.argv[3]) if len(sys.argv) > 3 else R / 'clients/2008-06/Roblox.exe'
t0 = time.time()
reg = json.load(open(R / 'work/2008-06/identity-registry.json'))
by_name = {}; codes = []
for a, v in reg.items():
    if v.get('kind') == 'code': codes.append(int(a, 16))
    if v.get('name') and not v.get('placeholder'): by_name.setdefault(v['name'], set()).add(int(a, 16))
codes.sort()
def reg_name(va): v = reg.get('%08x' % va); return v and v.get('name')

# map: publics (va -> names), function starts
names = collections.defaultdict(list); starts = set(); objof = {}
for l in open(mp, errors='ignore'):
    m = re.match(r'\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(f?)\s*i?\s*(\S*)', l)
    if m:
        va = int(m[2], 16); names[va].append(m[1]); objof[va] = m[4]
        if m[3] == 'f': starts.add(va)
st = sorted(starts)
rev = collections.defaultdict(set)
for va_, ns_ in names.items():
    for n_ in ns_: rev[n_].add(va_)
def pe_img(p):
    pe = pefile.PE(str(p), fast_load=True); b = pe.get_memory_mapped_image(); return b, pe.OPTIONAL_HEADER.ImageBase
ob, obase = pe_img(exe); gb, gbase = pe_img(orig)
cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); cs.detail = False
def sites(img, base, lo, hi):
    """out-of-function E8/E9 targets, in order (va, kind, target)"""
    out = []
    o = lo - base; end = min(hi - base, len(img))
    for i in cs.disasm(bytes(img[o:end]), lo):
        if i.bytes[0] in (0xE8, 0xE9) and len(i.bytes) == 5:
            t = int.from_bytes(i.bytes[1:], 'little', signed=True) + i.address + 5
            if i.bytes[0] == 0xE8 or not (lo <= t < hi): out.append((i.address, 'call' if i.bytes[0] == 0xE8 else 'tail', t))
        elif i.mnemonic in ('int3',) : pass
    return out
def thunk(img, base, va):
    o = va - base
    if 0 <= o < len(img) - 5 and img[o] == 0xE9: return int.from_bytes(img[o + 1:o + 5], 'little', signed=True) + va + 5
    return None
def our_chain(va):
    chain = [va]
    for _ in range(3):
        t = thunk(ob, obase, chain[-1])
        if t is None: break
        chain.append(t)
    return chain
def orig_chain(va):
    chain = [va]
    for _ in range(3):
        t = thunk(gb, gbase, chain[-1])
        if t is None: break
        chain.append(t)
    return chain
def orig_addr(ns):
    for n in ns:
        if n in by_name: return min(by_name[n])
        m = re.search(r'func_([0-9a-f]{8})', n)
        if m: return int(m[1], 16)
    return None
rows = []; unknown = 0; shape = nofn = 0; checked = 0
for k, s in enumerate(st):
    oa = orig_addr(names[s])
    if oa is None: continue
    e = st[k + 1] if k + 1 < len(st) else s + 0x400
    j = bisect.bisect_right(codes, oa); oe = codes[j] if j < len(codes) else oa + 0x400
    e = min(e, s + 0x4000); oe = min(oe, oa + 0x4000)
    try: a = sites(ob, obase, s, e); b = sites(gb, gbase, oa, oe)
    except Exception: continue
    if len(a) != len(b): shape += 1; continue
    checked += 1
    for (sa, ka, ta), (sb, kb, tb) in zip(a, b):
        if ka != kb: continue
        oc = our_chain(ta); gc = orig_chain(tb)
        fin = set(names.get(oc[-1], [])) | (set(names.get(oc[0], [])) if len(oc) == 1 else set())
        gnames = {reg_name(x) for x in gc if reg_name(x)} | {'func_%08x' % x for x in gc}
        want = {reg_name(gc[-1]), reg_name(gc[0])} - {None}
        if not fin: continue   # import / unnamed target
        ok = bool(gnames & fin) or any(n in fin for n in want)
        ours = set()
        for n in fin:
            ours |= by_name.get(n, set())
            m_ = re.search(r'func_([0-9a-f]{8})', n)
            if m_: ours.add(int(m_[1], 16))
        if not ours:   # our target has no original identity: still wrong if our exe has the expected function (orig name / func_ADDR) and the site misses it
            exp = [va for n_ in want | {'func_%08x' % gc[0], 'func_%08x' % gc[-1]} for va in rev.get(n_, ()) if va not in oc]
            if exp and not set(exp) & {our_chain(v)[-1] for v in exp} & set(oc) and our_chain(exp[0])[-1] != oc[-1]:
                rows.append((names[s][0][:80], '%08x+%x' % (s, sa - s), sorted(fin, key=len)[0][:90], (reg_name(gc[0]) or 'func_%08x' % gc[0])[:90], len(oc) - 1, objof.get(s, ''), bytes(ob[oc[-1] - obase:oc[-1] - obase + 48]), bytes(gb[gc[0] - gbase:gc[0] - gbase + 48]), s))
            else: unknown += 1
            continue
        if ours & set(gc): ok = True
        if not ok:
            rows.append((names[s][0][:80], '%08x+%x' % (s, sa - s), (sorted(fin, key=len)[0])[:90], (reg_name(gc[0]) or 'func_%08x' % gc[0])[:90], len(oc) - 1, objof.get(s, ''), bytes(ob[oc[-1] - obase:oc[-1] - obase + 48]), bytes(gb[gc[0] - gbase:gc[0] - gbase + 48]), s))
cnt = collections.Counter(r[2] for r in rows)
rows.sort(key=lambda r: (-cnt[r[2]], r[0]))
with open(H / 'calltarget.tsv', 'w', encoding='utf-8') as f:
    f.write('our_fn\tsite\tour_target\torig_target\thops\tobj\n')
    for r in rows: f.write('\t'.join(map(str, r)) + '\n')
print('calltarget: %d functions paired, %d shape-differs, %d MISMATCH sites over %d wrong targets, %d unknown-identity targets skipped (%.0fs) -> calltarget.tsv' % (checked, shape, len(rows), len(cnt), unknown, time.time() - t0))
for t, n in cnt.most_common(10): print(n, t)

# --- alias awareness: /alternatename lines of canonical.rsp + obj .drectve aliases; nodes whose names bind to different original addresses ---
import objdefs
alias = {}
for l in open(H / 'canonical.rsp', errors='ignore'):
    m = re.match(r'\s*"?/alternatename:(.+?)=(.+?)"?\s*$', l)
    if m: alias[m[1]] = m[2]
    elif l.strip().strip('"').lower().endswith('.obj') and os.path.exists(l.strip().strip('"')):
        try:
            for n, raw in objdefs.sections(l.strip().strip('"')):
                if n == '.drectve':
                    for f_, t_ in re.findall(rb'/alternatename:([^= ]+)=([^ "\x00]+)', raw, re.I): alias.setdefault(f_.decode('latin1'), t_.decode('latin1'))
        except Exception: pass
def ident(n):
    s = set(by_name.get(n, ()))
    m_ = re.search(r'func_([0-9a-f]{8})', n)
    if m_: s.add(int(m_[1], 16))
    return s
crow = []
for va, ns in names.items():
    if len(ns) < 2: continue
    ids = collections.defaultdict(set)
    for n in ns:
        for a_ in ident(n) | (ident(alias[n]) if n in alias else set()): ids[a_].add(n)
    if len(ids) > 1:
        crow.append((va, ns, [(n, alias[n]) for n in ns if n in alias], sorted(ids)))
with open(H / 'calltarget-aliases.tsv', 'w', encoding='utf-8') as f:
    f.write('va\tnames\talias_bindings\torig_addrs\tobj\n')
    for va, ns, al, ids in sorted(crow): f.write('%08x\t%s\t%s\t%s\t%s\n' % (va, ' | '.join(n[:60] for n in ns), ' | '.join('%s=%s' % (a[:40], b[:40]) for a, b in al), ' '.join('%08x' % x for x in ids), objof.get(va, '')))
print('alias-conflict nodes (names bind to different original addresses): %d -> calltarget-aliases.tsv' % len(crow))

# --- triage: fold noise (target bodies identical bytes) / order-only (same target multiset per function) / real wrong target ---
byfn = collections.defaultdict(list)
for r in rows: byfn[r[8]].append(r)
real = []; cnt_ = collections.Counter()
for fn_va, rs in byfn.items():
    ours_ = collections.Counter(r[2] for r in rs); orig_ = collections.Counter(r[3] for r in rs)
    for r in rs:
        if r[6][:32] == r[7][:32]: cnt_['fold'] += 1; continue   # identical leading bytes: same body
        cnt_['real'] += 1; real.append(r)
# order-only: the function's full call-target multiset (all sites, not just mismatches) equal on both sides
cr = collections.Counter(r[2] for r in real)
real = [r for r in real if not (r[2] in {x[3] for x in real} and r[3] in {x[2] for x in real} and sum(1 for x in real if x[8] == r[8] and x[2] == r[3]) and sum(1 for x in real if x[8] == r[8] and x[3] == r[2]))] if False else real
mult = collections.Counter(); 
order_only = set()
for fn_va, rs in byfn.items():
    rr = [r for r in rs if r[6][:32] != r[7][:32]]
    if rr and collections.Counter(r[2] for r in rr) == collections.Counter(r[3] for r in rr): order_only.add(fn_va)
lib_ = re.compile(r'XTP|CXT|XT[A-Z]|png|G3D|^_|std@@|boost@@|Scintilla|ATL')
final = [r for r in real if r[8] not in order_only and not (lib_.search(r[2]) or lib_.search(r[3]) or lib_.search(r[0]))]
cnt_['order-only'] = sum(1 for r in real if r[8] in order_only); cnt_['real'] = len(final)
cr = collections.Counter(r[2] for r in final)
final.sort(key=lambda r: (-cr[r[2]], r[0]))
with open(H / 'calltarget-real.tsv', 'w', encoding='utf-8') as f:
    f.write(chr(9).join(['our_fn', 'site', 'our_target', 'orig_target', 'hops', 'obj']) + chr(10))
    for r in final[:20]: f.write(chr(9).join(map(str, r[:6])) + chr(10))
print('triage: fold %d, order-only %d, real %d (top 20 -> calltarget-real.tsv)' % (cnt_['fold'], cnt_['order-only'], cnt_['real']))
