"""bodydiff_check.py EXE MAP [REGEX]: pair functions (map name -> original addr), compare normalized disassembly (abs addrs/call targets masked) ; print differing functions with first diff + similarity."""
import sys, re, json, bisect, collections, difflib
from pathlib import Path
import pefile, capstone
H = Path(__file__).resolve().parent; R = H.parents[2]
exe, mp = sys.argv[1], sys.argv[2]; rx = re.compile(sys.argv[3]) if len(sys.argv) > 3 else None
reg = json.load(open(R / 'work/2008-06/identity-registry.json'))
by = {}; codes = []; ph = set()
for a, v in reg.items():
    if v.get('kind') == 'code': codes.append(int(a, 16)); ph.update([int(a, 16)] if v.get('placeholder') else [])
    if v.get('name') and not v.get('placeholder') and v.get('kind') == 'code': by.setdefault(v['name'], []).append(int(a, 16))  # all: duplicate statics (2 zlib copies) pair with the best-matching one
codes.sort()
import os
if os.environ.get('VTPAIR'):  # opt-in (triage only, keeps the gate metric comparable): vtable-slot pairs from vtpair.py
    for n, oa in json.load(open(H / 'rounds/vtpair.json')).items(): by.setdefault(n, [oa])
names = collections.defaultdict(list); st = set(); objof = {}; cat = []
for l in open(mp, errors='ignore'):
    m = re.match(r'\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(f?)\s*i?\s*(\S*)', l)
    if m:
        va = int(m[2], 16); names[va].append(m[1]); objof[va] = m[4]
        if m[3] == 'f' and not m[1].startswith('__catch$'): st.add(va)  # catch blocks sit inside the parent's COMDAT
        if m[1].startswith('__catch$'): cat.append(va)
st = sorted(st); cat.sort()
def img(p):
    pe = pefile.PE(str(p), fast_load=True); return pe.get_memory_mapped_image(), pe.OPTIONAL_HEADER.ImageBase
ob, obase = img(exe); gb, gbase = img(R / 'clients/2008-06/Roblox.exe')
cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def norm(im, base, lo, hi):
    """normalized instrs; in-function absolute refs become L+off; bytes from the first in-function data ref (jump/index tables) on
    are compared as data: dwords pointing inside the function as L+off, everything else as raw bytes (strict, no masking)."""
    code = bytes(im[lo - base:hi - base]); ins = []
    for i in cs.disasm(code, lo):
        if i.mnemonic == 'int3': break
        ins.append(i)
    tabs = [int(x, 16) for i in ins for m in re.findall(r'\[[^]]*\]', i.op_str) for x in re.findall(r'0x[0-9a-f]{6,8}\b', m)]  # memory operands only (jump/index tables)
    ds = min([t for t in tabs if lo < t < hi] + [hi])
    out = []; starts = {i.address for i in ins}  # in-range immediates are labels only on an instruction start (EH 'mov eax, L'); 12-07: a colour constant inside the range read as L5f; 12-13: mov [mem], imm stores a value, never a label (0x808080 == ??__EextendedColors start)
    for i in ins:
        if i.address >= ds: break
        if (i.mnemonic[0] == 'j' or i.mnemonic in ('call', 'loop', 'loope', 'loopne')) and i.op_str.startswith('0x'):
            t = int(i.op_str, 16); s = i.mnemonic + (' L%x' % (t - lo) if lo <= t < hi else ' EXT')
        else:  # memory operands (tables): any in-range address is a label; bare immediates only on an instruction start
            lab = lambda m, mem: 'L%x' % (int(m[0], 16) - lo) if (lo <= int(m[0], 16) < hi if mem else int(m[0], 16) in starts and not (i.mnemonic == 'mov' and '[' in i.op_str.split(',')[0])) else 'ADDR'
            s = i.mnemonic + ' ' + ''.join(re.sub(r'0x[0-9a-f]{6,8}\b', lambda m, mem=q.startswith('['): lab(m, mem), q) for q in re.split(r'(\[[^]]*\])', i.op_str))
        out.append(s)
    if ds < hi:  # data tail to the function end, trailing int3 padding dropped
        tail = code[ds - lo:].rstrip(b'\xcc')
        for k in range(0, len(tail), 4):
            v = int.from_bytes(tail[k:k + 4], 'little'); out.append('dd L%x' % (v - lo) if k + 4 <= len(tail) and lo <= v < hi else 'db ' + tail[k:k + 4].hex())
    return out
rows = []
_mp = H / 'rounds/missing.tsv'  # missing_check.py output: original functions our exe lacks
_have = {n for v in names.values() for n in v}  # the list can be older than our exe: a function we now have by name is compared itself, not missing
MISS = {int(f[0], 16) for f in (l.rstrip('\n').split('\t') for l in open(_mp) if l.strip()) if f[-1] not in _have} if _mp.exists() else set()
for k, s in enumerate(st):
    if rx and not rx.search(names[s][0]): continue
    cand = next((by[n] for n in names[s] + [p + m[1] for n in names[s] for m in [re.match(r'\?(\w+)@@[YZ]', n)] if m for p in ('_', '')] if n in by), None)  # LuaCpp: C++-mangled free fn vs registry C name
    if cand is None: continue
    e = min(st[k + 1] if k + 1 < len(st) else s + 0x400, s + 0x1500)
    try: a = norm(ob, obase, s, e)
    except Exception: continue
    co = {c - s for c in cat[bisect.bisect_right(cat, s):bisect.bisect_left(cat, e)]}  # our catch blocks + in-function refs (catch continuations)
    co |= {int(x, 16) for t in a for x in re.findall(r'\bL([0-9a-f]+)\b', t)}
    best = None
    for oa in cand:
        j = bisect.bisect_right(codes, oa)
        while j < len(codes) and codes[j] in ph and codes[j] - oa in co: j += 1  # registry placeholder there = split inside our function: compare further, never less
        oe = min(codes[j] if j < len(codes) else oa + 0x400, oa + 0x1500)
        if bytes(gb[oa - gbase:oa - gbase + 2]) == bytes([0xff, 0x25]): oe = oa + 6  # import thunk jmp [IAT]: one 6-byte function (an unnamed neighbour thunk is not part of it)
        try: b = norm(gb, gbase, oa, oe)
        except Exception: continue
        if b == a: best = (oa, oe, b); break
        if len(cand) == 1 or best is None or difflib.SequenceMatcher(None, a, b).ratio() > difflib.SequenceMatcher(None, a, best[2]).ratio(): best = (oa, oe, b)
    if best is None: continue
    oa, oe, b = best
    if a != b:
        r = difflib.SequenceMatcher(None, a, b).ratio()
        d = next(((x, y) for x, y in zip(a, b) if x != y), ('len', '%d/%d' % (len(a), len(b))))
        rows.append((round(r, 2), names[s][0][:70], '%08x' % oa, objof.get(s, ''), d[0][:40], d[1][:40]))
        if os.environ.get('SHOWDIFF'): sys.stderr.write('\n'.join(difflib.unified_diff(b, a, 'orig', 'ours', n=2, lineterm='')) + '\n')  # SHOWDIFF=1 with REGEX: full normalized diff
    elif MISS:  # same masked body, but a call/jmp the original makes into a function our exe lacks -> ours calls something else
        tg = lambda im, base, lo, hi: [int(i.op_str, 16) for i in cs.disasm(bytes(im[lo - base:hi - base]), lo) if i.mnemonic in ('call', 'jmp') and i.op_str.startswith('0x') and not lo <= int(i.op_str, 16) < hi]
        mt = [t for t in tg(gb, gbase, oa, oe) if t in MISS]
        if mt: rows.append((0.99, names[s][0][:70], '%08x' % oa, objof.get(s, ''), 'calls-missing', '%08x %s' % (mt[0], reg.get('%08x' % mt[0], {}).get('name', '')[:30])))
rows.sort()
for r in rows: print('\t'.join(map(str, r)))
print(len(rows), 'differ', file=sys.stderr)
