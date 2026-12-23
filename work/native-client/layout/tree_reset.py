"""tree_reset.py SNAPDIR: put the layout tree back to refs/heads/layout/2008-06 and the srcgate lists back to a layout_auto snapshot.
Only for undoing a layout_auto batch that was stopped; refuses to run while a gate is running is the caller's job."""
import os, shutil, subprocess, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]; P = 'rebuild/2008-06/layout'
g = lambda *a, **k: subprocess.run(['git', *a], cwd=ROOT, capture_output=True, check=True, **k).stdout
base = {l.split('\t')[1]: l.split()[2] for l in g('ls-tree', '-r', 'layout/2008-06', P).decode().splitlines()}
disk = [p.relative_to(ROOT).as_posix() for p in (ROOT / P).rglob('*') if p.is_file()]
h = dict(zip(disk, g('hash-object', '--stdin-paths', input='\n'.join(disk).encode()).decode().split())); n = d = 0
for p in disk:
    if p not in base: (ROOT / p).unlink(); d += 1
for p, b in base.items():
    if h.get(p) != b: (ROOT / p).parent.mkdir(parents=True, exist_ok=True); (ROOT / p).write_bytes(g('cat-file', 'blob', b)); n += 1
for f in ('srcgate-order.txt', 'srcgate-exclude.txt', 'srcgate-pch.txt'): shutil.copy(Path(sys.argv[1]) / f, ROOT / 'work/native-client/link' / f)
print(n, 'restored', d, 'removed')
