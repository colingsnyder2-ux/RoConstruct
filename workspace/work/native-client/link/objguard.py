"""objguard.py save|check [--restore] : guard the canonical link's own objs against in-place overwrites (12-06: agents ran
compile_layout and clobbered Surfaces/Body objs; 3 gates + ~25 calls to find and restore them).
save  : sha1 of every obj in canonical.rsp -> canonical.objhash; content-addressed backup copy in rounds/canon-objs/ (only new hashes).
check : objs whose content differs from canonical.objhash (one line each, exit 1); --restore copies the canonical bytes back.
try.sh runs check before linking and save after SHIPPED."""
import sys, os, json, hashlib, shutil
H = os.path.dirname(os.path.abspath(__file__)); R = os.path.abspath(os.path.join(H, '../../..'))
HF = os.path.join(H, 'canonical.objhash'); ST = os.path.join(H, 'rounds', 'canon-objs')
def objs():
    for l in open(os.path.join(H, 'canonical.rsp'), errors='replace'):
        p = l.strip().strip('"')
        if p.lower().endswith('.obj'):
            p = p if os.path.isabs(p) else os.path.join(R, p)
            if os.path.exists(p): yield p
def sha(p): return hashlib.sha1(open(p, 'rb').read()).hexdigest()
if sys.argv[1] == 'save':
    os.makedirs(ST, exist_ok=True); d = {}
    for p in objs():
        h = d[p] = sha(p); b = os.path.join(ST, h + '.obj')
        if not os.path.exists(b): shutil.copyfile(p, b)
    json.dump(d, open(HF, 'w')); print('objguard saved', len(d))
else:
    d = json.load(open(HF)); bad = [p for p in d if os.path.exists(p) and sha(p) != d[p]]
    for p in bad:
        print('objguard CHANGED', os.path.basename(p))
        if '--restore' in sys.argv: shutil.copyfile(os.path.join(ST, d[p] + '.obj'), p); print('  restored')
    sys.exit(1 if bad and '--restore' not in sys.argv else 0)
