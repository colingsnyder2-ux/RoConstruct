"""layoutpatch.py MSG REL=FILE [REL=FILE ...] : owner-approved (2026-12-07) targeted re-export of the pinned layout snapshot.
Makes a commit whose tree = the current pin's tree with rebuild/2008-06/layout/REL replaced by FILE's bytes (git plumbing, no
checkout touched), stores it as refs/heads/layout/2008-06-pin, and writes its sha to snapshot-pin.txt. compile_layout.py then
re-extracts the snapshot; only the changed units recompile. REL like client/win/InstanceExplorer.cpp.
Edit a unit: copy rebuild/2008-06/layout-snapshot/REL to a scratch file, edit it, pass REL=scratch."""
import os, subprocess, sys, tempfile
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[2]; PIN = HERE / 'snapshot-pin.txt'
g = lambda *a, **k: subprocess.run(['git', *a], cwd=ROOT, capture_output=True, text=True, check=True, **k).stdout.strip()
msg, pairs = sys.argv[1], [a.split('=', 1) for a in sys.argv[2:]]
old = PIN.read_text().split('#')[0].strip() or 'refs/heads/layout/2008-06'
base = g('rev-parse', old + '^{commit}')
env = dict(os.environ, GIT_INDEX_FILE=os.path.join(tempfile.mkdtemp(), 'idx'))
g('read-tree', base, env=env)
for rel, f in pairs:
    blob = g('hash-object', '-w', str(Path(f).resolve()))  # 12-07: relative paths failed (git cwd=ROOT)
    g('update-index', '--add', '--cacheinfo', '100644,%s,rebuild/2008-06/layout/%s' % (blob, rel.replace('\\', '/')), env=env)
tree = g('write-tree', env=env)
new = g('commit-tree', tree, '-p', base, '-m', 'layout pin patch: ' + msg + '\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>')
g('update-ref', 'refs/heads/layout/2008-06-pin', new)
PIN.write_text('%s   # layoutpatch.py on %s: %s (owner-approved targeted re-export, 2026-12-07). Previous pin: %s\n' % (new[:10], base[:10], msg, old))
snap = ROOT / 'rebuild/2008-06/layout-snapshot'   # mirror the patch into the extracted snapshot + stamp, so --keep-snapshot builds see it
for rel, f in pairs:
    (snap / rel).parent.mkdir(parents=True, exist_ok=True); (snap / rel).write_bytes(Path(f).resolve().read_bytes())
(snap.with_name(snap.name + '.sha')).write_text('%s %d' % (new, sum(1 for _ in snap.rglob('*.cpp'))))
print('pin', base[:10], '->', new[:10], '|', ' '.join(r for r, _ in pairs))
