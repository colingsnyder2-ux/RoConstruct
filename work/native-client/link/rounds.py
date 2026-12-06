"""rounds.py CMD - multi-round byte-exact pipeline over every function that differs from the original (run from link/).
Each round is cheaper than the next; a function moves on only when the cheaper round failed. State: rounds/state.json.
  pool EXE MAP   pool = bodydiff_check rows (named, paired by original address), DLL thunks skipped; keeps old states, marks rows no longer differing 'gone'
  r0 [N]         script: extract_fn per-function unit + nc_build + thr5 + call-target check (stg_pipeline --only) -> exact|manual
  r2 [N] [MIN]   script: autovariants spelling sweep on r0 near misses (score >= MIN, default 85), re-verified through r0's checks
  r3 N K         write K subagent batch files of N manual functions (rounds/r3-batchK.txt), lowest tries first; max 3 model  [--nopack] (skips rows in other batch files)
                 tries per function (owner rule), counted here when a batch is written
  status         counts per state
Exacts land in rounds-r0-inserts.txt / rounds-r2-inserts.txt (PREFIX-insert lines for apply_props)."""
import sys, os, re, json, subprocess, collections
H = os.path.dirname(os.path.abspath(__file__)); R = os.path.dirname(os.path.dirname(os.path.dirname(H)))
D = os.path.join(H, 'rounds'); os.makedirs(D, exist_ok=True); SP = os.path.join(D, 'state.json')
S = json.load(open(SP)) if os.path.exists(SP) else {}
def save(): json.dump(S, open(SP, 'w'), indent=0)
def run_pipeline(addrs, out, extra=()):
    """-> {addr: (state, why)} from stg_pipeline's done.json + manual.tsv."""
    mp = os.path.join(H, out + '-manual.tsv'); n0 = sum(1 for _ in open(mp)) if os.path.exists(mp) else 0
    os.environ['ROC_SRCMAP'] = os.path.join(D, 'src.json')  # extract_fn source fallback (layout objs)
    for k in range(0, len(addrs), 40):  # chunks: a crash loses one chunk, not the run
        p = subprocess.run([sys.executable, os.path.join(H, 'stg_pipeline.py'), '--only', '--out', out, *extra, '--addrs', *addrs[k:k + 40]], cwd=H, capture_output=True, text=True)
        if p.returncode: print('stg_pipeline error:', p.stderr.strip().splitlines()[-1][:200] if p.stderr.strip() else p.returncode)
    done = json.load(open(os.path.join(H, out + '-done.json')))
    why = {c[0]: c[2] for c in (l.rstrip('\n').split('\t') for l in list(open(mp))[n0:]) if len(c) > 2} if os.path.exists(mp) else {}
    return {a: (done[a], why.get(a, '')) for a in addrs if a in done}  # not in done = crashed chunk: stays pending
LAY = os.path.join(R, 'rebuild/2008-06/layout'); NCD = os.path.join(R, 'rebuild/2008-06/native-classes')
def src_of(obj):
    """map obj -> source: native-classes X.obj -> X.cpp; layout a_b_c_X.cpp.obj -> layout/a/b/c/X.cpp (underscores resolved by existing dirs)."""
    if obj.endswith('.cpp.obj'):
        parts, d = obj[:-4].split('_'), LAY
        while len(parts) > 1 and os.path.isdir(os.path.join(d, parts[0])): d = os.path.join(d, parts.pop(0))
        f = os.path.join(d, '_'.join(parts))
        return f if os.path.isfile(f) else None
    f = os.path.join(NCD, obj[:-4] + '.cpp')
    return f if obj.endswith('.obj') and os.path.isfile(f) else None
def pend(st, n): return [a for a, v in S.items() if v['st'] == st][:n]
cmd = sys.argv[1] if len(sys.argv) > 1 else 'status'
if cmd == 'pool':
    o = subprocess.run([sys.executable, os.path.join(H, 'bodydiff_check.py'), sys.argv[2], sys.argv[3]], capture_output=True, text=True).stdout
    cur = set()
    for l in o.splitlines():
        c = l.split('\t')
        if len(c) < 4 or re.search(r'\.dll$|^mfc|^msvc', c[3]) or not re.fullmatch(r'[0-9a-f]{8}', c[2]): continue
        cur.add(c[2]); S.setdefault(c[2], {'sym': c[1], 'sim': float(c[0]), 'obj': c[3], 'st': 'pending', 'why': '', 'tries': 0})
    for a, v in S.items():
        if a not in cur and v['st'] != 'gone': v['st'] = 'gone'  # no longer differs in this build (fixed elsewhere)
        if v['st'] == 'pending' and ':' in v['obj']: v['st'], v['why'] = 'lib', 'library recipe obj: fix the recipe, not a per-function unit'
    save()
    json.dump({a: src_of(v['obj']) for a, v in S.items() if src_of(v['obj'])}, open(os.path.join(D, 'src.json'), 'w'))
elif cmd in ('r0', 'r2'):
    n = int(sys.argv[2]) if len(sys.argv) > 2 else 40
    if cmd == 'r0':
        todo = pend('pending', n); res = run_pipeline(todo, 'rounds-r0')
    else:
        mn = float(sys.argv[3]) if len(sys.argv) > 3 else 85
        todo = [a for a in pend('manual', 10 ** 9) if not S[a].get('r2') and (m := re.search(r'different ([\d.]+)', S[a]['why'])) and float(m[1]) >= mn][:n]
        res = {}
        for a in todo:
            S[a]['r2'] = 1
            fn = os.path.join(R, 'rebuild/2008-06/native-classes/Fn_%s.cpp' % a)
            if not os.path.exists(fn): continue
            o = subprocess.run([sys.executable, os.path.join(H, '..', 'autovariants.py'), fn, '-c', a, S[a]['sym'], '--pairs'], capture_output=True, text=True, cwd=R).stdout
            if 'wrote ' in o: res.update(run_pipeline([a], 'rounds-r2', ('--src', fn[:-4] + '.auto.cpp')))
            else: S[a]['why'] += ' | r2 none'
    for a, (st, why) in res.items():
        S[a]['st'] = 'exact' if st == 'exact' else 'manual'; S[a]['why'] = why or S[a]['why']
        if st == 'exact': print(a, 'EXACT', S[a]['sym'][:60])
    save()
elif cmd == 'r3':
    n, k = int(sys.argv[2]), int(sys.argv[3])
    NC = os.path.join(H, '../../../rebuild/2008-06/native-classes/Fn_%s.cpp')
    for a, v in S.items():  # an agent already parked it with evidence (rejected variants): don't re-queue, it needs a class/header fix
        if v['st'] == 'manual' and os.path.exists(NC % a) and 'parked' in open(NC % a, errors='ignore').read(4000).lower(): v['st'] = 'parked'
    busy = {l.split('	')[0] for f in os.listdir(D) if f.startswith(('r3-batch', 'mis-batch')) for l in open(os.path.join(D, f))}  # rows another agent holds
    nopack = '--nopack' in sys.argv  # leave packaging rows to autopack.py
    todo = sorted((a for a, v in S.items() if v['st'] == 'manual' and v['tries'] < 3 and a not in busy and not (nopack and v['why'].startswith(('no native-flags', 'no out-of-line')))), key=lambda a: (S[a]['tries'], -S[a]['sim']))
    nb = 0
    while os.path.exists(os.path.join(D, 'r3-batch%d.txt' % nb)): nb += 1  # never overwrite a batch a running agent uses
    for b in range(k):
        grp = todo[b * n:(b + 1) * n]
        if not grp: break
        p = os.path.join(D, 'r3-batch%d.txt' % (nb + b))
        open(p, 'w').write(''.join('%s\t%s\t%s\n' % (a, S[a]['sym'], S[a]['why'][:120]) for a in grp))
        for a in grp: S[a]['tries'] += 1
        print(p, len(grp))
    save()
r3p = os.path.join(H, 'rounds-r3-done.json')  # subagent results (R3_BRIEF.md verify step)
for a, st in (json.load(open(r3p)).items() if os.path.exists(r3p) else []):
    if a in S and st == 'exact' and S[a]['st'] not in ('exact', 'gone'): S[a]['st'] = 'exact'; S[a]['why'] = 'r3'; save()
c = collections.Counter(v['st'] for v in S.values())
r = collections.Counter(re.sub(r'[\d.]+|[0-9a-f]{8}', 'N', v['why'])[:40] for v in S.values() if v['st'] == 'manual')
print('rounds:', dict(c), 'total', len(S)); [print('  %4d %s' % (x, y)) for y, x in r.most_common(6)]
