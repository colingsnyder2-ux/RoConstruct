"""missing_roots.py EXE MAP: for each missing function (rounds/missing.tsv, from missing_check.py) find its original referrers
(code: call/jmp/imm/disp operands; data: dwords in non-code sections, e.g. vtables, descriptor tables) and classify:
  ref-present : a referrer exists in our exe -> that referrer differs (inlined/other call); fix the REFERRER, not the leaf
  ref-missing : every referrer is itself missing -> recover the chain top-down (roots first)
  data-only   : only data refs (vtable/table) -> the table's owner (class/unit) is what's absent
  unreferenced: no ref found (indirect/computed) -> leaf work, lowest priority
Writes rounds/missing-roots.tsv. A recovered leaf is only linked when its referrer is (/OPT:REF), so work order = this file."""
import sys, re, bisect, collections
exe, mp = sys.argv[1], sys.argv[2]
sys.argv = [sys.argv[0], exe, mp, r'(?!)']
import bodydiff_check as B
miss = {int(l.split('\t')[0], 16): l.rstrip('\n').split('\t') for l in open('rounds/missing.tsv') if l.strip()}
mine = {n for v in B.names.values() for n in v}
def fn_of(x):
    j = bisect.bisect_right(B.codes, x) - 1
    return B.codes[j] if j >= 0 else None
refs = collections.defaultdict(set)  # missing addr -> referrer fn addrs (code) or 'D' (data)
pe = __import__('pefile').PE(str(B.R / 'clients/2008-06/Roblox.exe'), fast_load=True)
for s in pe.sections:
    lo = B.gbase + s.VirtualAddress; d = bytes(B.gb[s.VirtualAddress:s.VirtualAddress + s.Misc_VirtualSize])
    if s.Characteristics & 0x20:  # code: decode each function, collect operand targets
        for k, a in enumerate(B.codes):
            e = B.codes[k + 1] if k + 1 < len(B.codes) else a + 0x400
            if not lo <= a < lo + len(d): continue
            for i in B.cs.disasm(d[a - lo:min(e, lo + len(d)) - lo], a):
                for t in re.findall(r'0x[0-9a-f]{6,8}\b', i.op_str):
                    t = int(t, 16)
                    if t in miss and t != a: refs[t].add(a)
    else:
        for o in range(0, len(d) - 3, 4):
            v = int.from_bytes(d[o:o + 4], 'little')
            if v in miss: refs[v].add('D')
c = collections.Counter(); rows = []
for a, r in sorted(miss.items()):
    code = [x for x in refs.get(a, ()) if x != 'D']
    pres = [x for x in code if x not in miss]  # referrer not missing = present in ours (named, body or caller-paired)
    k = 'ref-present' if pres else 'ref-missing' if code else 'data-only' if refs.get(a) else 'unreferenced'
    c[k] += 1
    nm = lambda x: B.reg.get('%08x' % x, {}).get('name', '?')[:60]
    rows.append('%08x\t%s\t%s\t%s\t%s' % (a, k, r[2], r[3][:80], ' '.join('%08x:%s' % (x, nm(x)) for x in (pres or code)[:3])))
open('rounds/missing-roots.tsv', 'w').write('\n'.join(rows) + '\n')
for k, n in c.most_common(): print('%-13s %d' % (k, n))
