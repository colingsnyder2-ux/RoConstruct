"""Group Stage-2 compile failures by first error. python stage2_triage.py RUN_DIR [-v]"""
import json, glob, os, re, sys, collections
R = sys.argv[1]; fails = []
for d in glob.glob(R + '/unit-*'):
    rp = os.path.join(d, 'receipt.json')
    if not os.path.exists(rp) or os.path.exists(os.path.join(d, 'candidate.obj')):
        continue
    src = json.load(open(rp)).get('source', '?')
    log = open(os.path.join(d, 'compile.log'), errors='replace').read() if os.path.exists(os.path.join(d, 'compile.log')) else ''
    m = re.search(r'(?:fatal )?error C\d+:[^\n]*', log)
    first = m.group(0) if m else ('MISSING' if not os.path.exists(src) else 'NOLOG')
    key = re.sub(r"'[^']*'", "'X'", first)[:90]
    fails.append((key, first, src))
by = collections.defaultdict(list)
for k, f, s in fails:
    by[k].append((f, s))
print('fails', len(fails))
for k, v in sorted(by.items(), key=lambda kv: -len(kv[1])):
    print('%4d  %s' % (len(v), k))
    if '-v' in sys.argv:
        for f, s in v[:4]:
            print('        %s :: %s' % (os.path.basename(s), f[:140]))
