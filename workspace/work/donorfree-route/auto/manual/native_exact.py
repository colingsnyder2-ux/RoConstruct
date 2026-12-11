"""exact_check every native file that defines a review-list address; record per-address result (2026-11-24)."""
import json, subprocess, sys, re
from concurrent.futures import ThreadPoolExecutor
d = json.load(open('auto/manual/review_native_class.json'))['defined']
files = sorted({w[0] for w in d.values()})
def chk(f):
    r = subprocess.run([sys.executable, 'exact_check.py', 'native-classes/' + f], capture_output=True, text=True)
    return f, (r.stdout.strip().splitlines() or [''])[-1]
out = {}
with ThreadPoolExecutor(3) as ex:
    for f, line in ex.map(chk, files):
        out[f] = line
        print(f, line[:150], flush=True)
res = {}
for a, (f, _) in d.items():
    line = out.get(f, '')
    m = re.search(r'exact (\d+)/(\d+)', line)
    res[a] = {'file': f, 'exact': bool(m) and ("'%s'" % a) not in line and int(m.group(2)) > 0, 'line': line[:300]}
json.dump(res, open('auto/manual/native_exact.json', 'w'), indent=1)
print('exact natively:', sum(v['exact'] for v in res.values()), 'of', len(res))
