"""Stage 5 near-miss census: compare census objects against original function bytes.
usage: python nearmiss.py [RUN_DIR ...]  (several runs are merged)   (default: biggest recent full census, see RUN below)
writes nearmiss.tsv (addr, source, score, diff_bytes, kind, status) next to this file.
Scope: masked-byte comparison by decorated symbol (or address embedded in the symbol);
no call/data binding proof. Diagnostic only."""
import sys, os, json, re, collections
from multiprocessing import Pool
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
sys.path.insert(0, ROOT)
from roc import match
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

RUN = r'work\2008-06\native-check-runs\20261205-113424-c5abfc46'
OUT = os.path.join(os.path.dirname(__file__), 'nearmiss.tsv')
ADDR = re.compile(r'(?<![0-9a-fA-F])(00[4-6][0-9a-fA-F]{5})(?![0-9a-fA-F])')
ADDR6 = re.compile(r'(?:fn|func|sub|loc)_([4-6][0-9a-fA-F]{5})(?![0-9a-fA-F])')


def scan(item):
    src, obj = item
    try:
        return src, [(n, b, r) for n, b, r in match.coff_functions(open(obj, 'rb').read())]
    except Exception:
        return src, []


def kind_of(t, tr, c, cr, m):
    d = match.diagnose(t, tr, c, cr)
    if m['unmasked_differences'] == 0 and len(t) == len(c):
        return 'reloc-only'
    if any(i[1].startswith('dword ptr [') and '*4' in i[1] and i[0] == 'jmp' for i in match._insn_parts(t)) \
            and d['opcode_delta'] != {} and abs(len(t) - len(c)) > 0:
        return 'jump table'
    cls, st = d['mismatch_class'], d['alignment']['steps']
    if cls == 'register allocation difference' or (st['regalloc'] and not st['ins'] and not st['del'] and not st['args']):
        return 'register allocation'
    if cls == 'scheduling-only':
        return 'instruction order'
    if cls == 'stack-frame/layout mismatch' or d['frame_size']['target'] != d['frame_size']['candidate']:
        return 'frame/prolog'
    if cls == 'immediate/constant mismatch':
        return 'constant/immediate'
    if cls in ('missing/extra instruction', 'code-size mismatch'):
        return 'inlining/size'
    return 'other:' + cls


def main():
    runs = [os.path.join(ROOT, r) for r in (sys.argv[1:] or [RUN])]
    reg = json.load(open(os.path.join(ROOT, 'work/2008-06/identity-registry.json')))
    funcs = {}
    for l in open(os.path.join(ROOT, 'work/2008-06/functions.jsonl')):
        f = json.loads(l)
        if f.get('kind', 'code') == 'code':
            funcs[f['addr']] = f
    byname = collections.defaultdict(list)
    for a, v in reg.items():
        if a in funcs and not re.match(r'(func|fn)_', v.get('name', '')):
            byname[v['name']].append(a)
    items = []
    for run in runs:
      for u in sorted(os.listdir(run)):
        r = os.path.join(run, u, 'receipt.json')
        if u.startswith('unit-') and os.path.isfile(r):
            j = json.load(open(r))
            if j.get('object') and os.path.isfile(j['object']):
                items.append((j['source'], j['object']))
    print(len(items), 'objects', len(funcs), 'code functions', flush=True)
    cand = collections.defaultdict(list)  # addr -> [(src, body, relocs)]
    with Pool(4) as p:
        for src, bodies in p.imap_unordered(scan, items, chunksize=16):
            for n, b, r in bodies:
                hit = set(byname.get(n, [])) | {a.lower() for a in ADDR.findall(n)}                     | {'00' + a.lower() for a in ADDR6.findall(n)}
                if not hit and len(bodies) == 1:  # Unit_ADDR.cpp with one function
                    hit = {a.lower() for a in ADDR.findall(os.path.basename(src))}
                for a in hit:
                    if a in funcs:
                        cand[a].append((src, b, r))
    rows, counts, kinds = [], collections.Counter(), collections.Counter()
    for a in sorted(funcs):
        if a not in cand:
            counts['no-check'] += 1
            rows.append((a, '', '', '', '', 'no-check'))
            continue
        t, tr, _ = match.target('2008-06', a)
        best = None
        for src, b, r in cand[a]:
            if match.exact_match(t, tr, b, r) and set(tr) <= set(r):
                best = (100.0, 0, src, b, r, True)
                break
            if len(t) > 30000 or len(b) > 30000:
                continue
            m = match.comparison_metrics(t, tr, b, r)
            s = m['fuzzy_percent']
            if best is None or s > best[0]:
                best = (s, m['unmasked_differences'], src, b, r, False)
        if best is None:
            counts['far'] += 1
            rows.append((a, cand[a][0][0], '', '', '', 'far'))
            continue
        s, diff, src, b, r, ex = best
        src = os.path.basename(src)
        if ex:
            counts['exact'] += 1
            rows.append((a, src, '100', 0, '', 'exact'))
            continue
        if s >= 90 or diff <= 16:
            m = match.comparison_metrics(t, tr, b, r)
            try:
                k = kind_of(t, tr, b, r, m)
            except Exception as e:
                k = 'other:diag-error'
            counts['near-miss'] += 1
            kinds[k] += 1
            rows.append((a, src, '%.2f' % s, diff, k, 'near-miss'))
        else:
            counts['far'] += 1
            rows.append((a, src, '%.2f' % s, diff, '', 'far'))
    with open(OUT, 'w') as f:
        f.write('addr\tsource\tscore\tdiff_bytes\tkind\tstatus\n')
        for r in rows:
            f.write('\t'.join(map(str, r)) + '\n')
    print(dict(counts))
    for k, v in kinds.most_common():
        print(v, k)


if __name__ == '__main__':
    main()
