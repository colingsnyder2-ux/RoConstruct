"""python dup_report.py LINKLOG [OUTDIR] -> dup-pairs.tsv (+ drop-candidates.txt) grouped by (kept obj, ignored obj).
Class: stopgap (either obj is stopgap/Stopgap), native-vs-stale (one obj has a rebuild/2008-06/native-classes/<stem>.cpp,
the other does not -> drop candidate = the non-native one), native-vs-native / other = genuine conflict."""
import re, sys, os, collections
root = os.path.dirname(os.path.abspath(__file__))
repo = os.path.abspath(os.path.join(root, '..', '..', '..'))
log = sys.argv[1]; out = sys.argv[2] if len(sys.argv) > 2 else root
nat = {f[:-4].lower() for f in os.listdir(os.path.join(repo, 'rebuild/2008-06/native-classes')) if f.endswith('.cpp')}
rx = re.compile(r'^(\S+) : warning LNK4006: (.*?) already defined in (\S+?); second definition ignored', re.M)
pairs = collections.defaultdict(list)
for m in rx.finditer(open(log, errors='replace').read()):
    pairs[(m.group(3), m.group(1))].append(m.group(2))
def isnat(o): return os.path.splitext(os.path.basename(o))[0].lower() in nat
def cls(a, b):
    if 'stopgap' in (a + b).lower(): return 'stopgap'
    na, nb = isnat(a), isnat(b)
    if na and nb: return 'conflict-native-native'
    if na != nb: return 'drop-candidate'
    return 'conflict-analog-analog'
rows = sorted(pairs.items(), key=lambda kv: -len(kv[1]))
drops = collections.Counter()
with open(os.path.join(out, 'dup-pairs.tsv'), 'w') as f:
    f.write('count\tkept\tignored\tclass\tsample\n')
    for (a, b), s in rows:
        c = cls(a, b)
        if c == 'drop-candidate': drops[b if isnat(a) else a] += len(s)
        f.write(f'{len(s)}\t{a}\t{b}\t{c}\t{s[0][:120]}\n')
with open(os.path.join(out, 'drop-candidates.txt'), 'w') as f:
    for o, n in drops.most_common(): f.write(f'{n}\t{o}\n')
print(len(rows), 'pairs', sum(map(len, pairs.values())), 'dups', collections.Counter(cls(*k) for k in pairs))
