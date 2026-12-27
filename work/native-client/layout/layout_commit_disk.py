"""layout_commit_disk.py MESSAGE [--base REF] : commit the on-disk export tree rebuild/2008-06/layout onto the layout branch.

Tree = BASE's tree with rebuild/2008-06/layout replaced by the files on disk (git plumbing, temp index, no checkout touched).
Parent = BASE (default refs/remotes/origin/layout/2008-06). Moves refs/heads/layout/2008-06 to the new commit (never pushes).
Prints the new sha and the change stat."""
import os, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
PREFIX = 'rebuild/2008-06/layout'


def g(*a, env=None, inp=None):
    # bytes on stdin: text mode would send CRLF on Windows and git would read a trailing CR into every path
    return subprocess.run(['git', *a], cwd=ROOT, capture_output=True, check=True, env=env,
                          input=inp.encode('utf-8') if inp is not None else None).stdout.decode('utf-8', 'replace').strip()


def main():
    msg = sys.argv[1]
    base = sys.argv[sys.argv.index('--base') + 1] if '--base' in sys.argv else 'refs/remotes/origin/layout/2008-06'
    base = g('rev-parse', base + '^{commit}')
    env = dict(os.environ, GIT_INDEX_FILE=os.path.join(tempfile.mkdtemp(), 'idx'))
    g('read-tree', base, env=env)
    old = g('ls-files', '--', PREFIX, env=env).splitlines()   # git rm refuses ignored paths: drop the entries with mode-0 index-info lines
    g('update-index', '--index-info', env=env, inp=''.join('0 %s\t%s\n' % ('0' * 40, f) for f in old))
    files = sorted(p.relative_to(ROOT).as_posix() for p in (ROOT / PREFIX).rglob('*') if p.is_file() and not p.name.startswith('ABSORB_'))
    blobs = g('hash-object', '-w', '--stdin-paths', inp='\n'.join(files) + '\n').split()
    g('update-index', '--add', '--index-info', env=env, inp=''.join('100644 %s\t%s\n' % (b, f) for b, f in zip(blobs, files)))
    tree = g('write-tree', env=env)
    if tree == g('rev-parse', base + '^{tree}'):
        print('no change'); return
    new = g('commit-tree', tree, '-p', base, '-m', msg + '\n\nCo-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>')
    g('update-ref', 'refs/heads/layout/2008-06', new)
    print(new)
    print(g('diff', '--shortstat', base, new))


if __name__ == '__main__':
    main()
