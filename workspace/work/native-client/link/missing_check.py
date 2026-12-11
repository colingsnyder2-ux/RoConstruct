"""missing_check.py EXE MAP [OUT]: which original 2008-06 functions have no counterpart in our exe.
Present = registry name is in our map, or the original's normalized body equals one of our functions' bodies
(covers placeholder/unnamed originals and ICF folds). Everything else = missing. Writes OUT (default rounds/missing.tsv)."""
import sys, collections
exe, mp = sys.argv[1], sys.argv[2]; out = sys.argv[3] if len(sys.argv) > 3 else 'rounds/missing.tsv'
sys.argv = [sys.argv[0], exe, mp, r'(?!)']  # reuse bodydiff_check's loaders; the never-matching regex skips its diff pass
import bodydiff_check as B
mine = {n for v in B.names.values() for n in v}
def body(im, base, lo, hi):
    try: return tuple(B.norm(im, base, lo, min(hi, lo + 0x1500)))
    except Exception: return None
ours = {}; shp = {}  # shp: mnemonic-only shape = present but operands differ (near-match, not missing)
for k, s in enumerate(B.st):
    b = body(B.ob, B.obase, s, B.st[k + 1] if k + 1 < len(B.st) else s + 0x400)
    if b: ours.setdefault(b, s); shp.setdefault(tuple(x.split(' ')[0] for x in b), s)
def calls(im, base, lo, hi):  # raw direct call targets in order
    try: return [int(i.op_str, 16) for i in B.cs.disasm(bytes(im[lo - base:min(hi, lo + 0x1500) - base]), lo) if i.mnemonic == 'call' and i.op_str.startswith('0x')]
    except Exception: return []
import bisect
oend = lambda oa: (B.codes[bisect.bisect_right(B.codes, oa)] if bisect.bisect_right(B.codes, oa) < len(B.codes) else oa + 0x400)
send = lambda s: (B.st[bisect.bisect_right(B.st, s)] if bisect.bisect_right(B.st, s) < len(B.st) else s + 0x400)
pair = {}  # original fn -> our fn: by name, by exact body, then transitively through aligned call lists (a renamed/unnamed callee our referrer calls)
for s in B.st:
    oa = next((min(B.by[n]) for n in B.names[s] if n in B.by), None)
    if oa is not None: pair.setdefault(oa, s)
for k, oa in enumerate(B.codes):
    if oa not in pair:
        b = body(B.gb, B.gbase, oa, oend(oa))
        if b and len(b) >= 3 and b in ours: pair[oa] = ours[b]
CS = set(B.codes)
todo = list(pair.items())
while todo:
    oa, s = todo.pop()
    a = calls(B.ob, B.obase, s, send(s)); b = calls(B.gb, B.gbase, oa, oend(oa))
    if a and len(a) == len(b):
        for x, y in zip(b, a):
            if x not in pair and x in CS: pair[x] = y; todo.append((x, y))
cal = set(pair)
import json  # export original addr -> our linked name (first map name at the paired address) for rename.py ROC_RENAME_CHAIN
json.dump({'%08x' % oa: B.names[s][0] for oa, s in pair.items() if B.names.get(s)}, open('rounds/pair-map.json', 'w'))
import re  # analogs named after the original address (fn_00489910, handle_431260, sub_...) are present, not missing
adn = {int(h, 16) for n in mine for h in re.findall(r'(?<![0-9a-fA-F])(00[4-7][0-9a-f]{5}|[4-7][0-9a-f]{5})(?![0-9a-fA-F])', n)}
c = collections.Counter(); rows = []
for j, oa in enumerate(B.codes):
    v = B.reg['%08x' % oa] if '%08x' % oa in B.reg else B.reg.get('%x' % oa, {})
    n = v.get('name', ''); phd = oa in B.ph
    if not phd and n in mine: c['named-present'] += 1; continue
    b = body(B.gb, B.gbase, oa, B.codes[j + 1] if j + 1 < len(B.codes) else oa + 0x400)
    if b is None or len(b) < 3: c['tiny 1-2 instr (thunk/getter, unprovable)'] += 1; continue
    if b in ours: c['body-present'] += 1; continue
    if tuple(x.split(' ')[0] for x in b) in shp: c['shape-present (operands differ)'] += 1; continue
    if oa in cal: c['callee-present (paired via caller)'] += 1; continue
    if oa in adn: c['addr-named analog present'] += 1; continue
    # unaligned start = EH catch/unwind funclet or split tail: appears only when its parent links exact (never an agent row)
    kind = 'missing-funclet' if oa & 0xf else 'missing-static-init' if 0x7f0000 <= oa < 0x80e000 else 'missing-placeholder' if phd else 'missing-named'; c[kind] += 1
    rows.append('%08x\t%s\t%d\t%s' % (oa, kind, len(b), n))
open(out, 'w').write('\n'.join(rows) + '\n')
for k, n in c.most_common(): print('%-22s %d' % (k, n))
print('total', len(B.codes), '->', out)
