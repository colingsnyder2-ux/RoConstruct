"""lib_drop_member.py IN.lib OUT.lib MEMBER_BASENAME... : copy lib without the named members (VS2008 lib /REMOVE)."""
import sys, os, subprocess
sys.path.insert(0, r'C:\Users\colin\RoConstruct\work\donorfree-route'); import auto_link_triage as a
src, dst, names = sys.argv[1], sys.argv[2], {n.lower() for n in sys.argv[3:]}
env = dict(os.environ, PATH=f'{a.VC_IDE};{a.VC_BIN};' + os.environ['PATH'])
lib = [str(a.VC_BIN / 'link.exe'), '/lib', '/nologo']
mem = subprocess.run(lib + ['/list', src], capture_output=True, text=True, env=env).stdout.split()
rm = [m for m in mem if os.path.basename(m).lower() in names]
print('members', len(mem), 'removing', rm)
r = subprocess.run(lib + ['/out:' + dst, src] + ['/remove:' + m for m in rm], capture_output=True, text=True, env=env)
print(r.returncode, r.stdout[-300:])
