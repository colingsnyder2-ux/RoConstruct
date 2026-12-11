"""rootcall.py [GATE] : for each ROOT in rounds/missroots.tsv with a code: referrer, find OUR function whose normalized body
equals the original referrer (registry name, else body match), and print what our copy calls at the same call index where the
original calls the missing function. Shows the symbol our build uses instead (a non-exact twin, an inlined body, an alias):
fix THAT, adding an exact obj alone links nothing (/OPT:REF). 12-07: 6 network + getPlayDocument exacts linked nothing.
Output: orig_missing  orig_caller  our_caller  our_target_at_same_call  (or why not found)."""
import sys, bisect, collections, re
from pathlib import Path
H = Path(__file__).resolve().parent; R = H.parents[2]
gate = sys.argv[1] if len(sys.argv) > 1 else open(H / 'canonical.gate').read().split()[1]
exe, mp = str(R / 'out/one-build/run' / (gate + '.exe')), str(R / 'out/one-build/run' / (gate + '.map'))
sys.argv = [sys.argv[0], exe, mp, '^$']
g = {'__file__': str(H / 'bodydiff_check.py')}; exec(open(H / 'bodydiff_check.py').read().split('rows = []')[0], g)
norm, gb, gbase, codes, ob, obase, st, names, cs = (g[k] for k in 'norm gb gbase codes ob obase st names cs'.split())
by = {n: a for a, ns in names.items() for n in ns}
import json
reg = json.load(open(R / 'work/2008-06/identity-registry.json'))
def calls(im, base, lo, hi):  # call targets in order
    return [int(i.op_str, 16) for i in cs.disasm(bytes(im[lo - base:hi - base]), lo) if i.mnemonic == 'call' and i.op_str.startswith('0x')]
end = lambda arr, a: arr[bisect.bisect_right(arr, a)]
ours = collections.defaultdict(list)
for x in names:
    try: ours[tuple(norm(ob, obase, x, end(st, x)))].append(x)
    except Exception: pass
for l in open(H / 'rounds/missroots.tsv'):
    f = l.rstrip('\n').split('\t')
    if f[0] != 'ROOT': continue
    m = int(f[1], 16)
    for c in sorted({int(x[5:], 16) for x in f[4].split() if x.startswith('code:')}):
        nm = (reg.get('%08x' % c) or {}).get('name') or ''
        x = by.get(nm)
        if x is None:
            try: x = (ours.get(tuple(norm(gb, gbase, c, end(codes, c)))) or [None])[0]
            except Exception: x = None
        if x is None: print('%s\t%08x\t-\tcaller not in ours (%s)' % (f[1], c, nm[:50])); continue
        oc = calls(gb, gbase, c, end(codes, c)); uc = calls(ob, obase, x, end(st, x))
        tg = [uc[k] if k < len(uc) else None for k, t in enumerate(oc) if t == m]
        print('%s\t%08x\t%s\t%s' % (f[1], c, names[x][0][:60], ' '.join((names.get(t, ['?%x' % t])[0][:90] if t else 'n/a') for t in tg) or 'no call to it in orig caller'))
