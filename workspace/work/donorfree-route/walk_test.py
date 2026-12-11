"""Stage-1 walk test: Play Solo, character walks in a square for 35 s, process must survive.

    python work/donorfree-route/walk_test.py EXE [PLACE]

Each tick is a separate `delay` thread that reports through error() -> Roblox log
(`WALK_TICK t=.. pos=..`). PASS = process alive at 40 s, >=6 ticks, torso moved, no crash dialog.
"""
import re, os
import ctypes, subprocess, sys, time
from pathlib import Path

LOGDIR = Path.home() / 'AppData' / 'Local' / 'Roblox' / 'logs'
PROBE = r"""
_G.st = 0 game:GetService('RunService').Stepped:connect(function() _G.st = _G.st + 1 end)
local p = game:GetService('Players'):CreateLocalPlayer(0)
p:LoadCharacter()
game:GetService('RunService'):Run()
wait(2)
local start = p.Character.Torso.Position
local ref = Instance.new('Part') ref.Anchored = true ref.CanCollide = false ref.Transparency = 1 ref.Size = Vector3.new(1,1,1) ref.Position = start - Vector3.new(0, 50, 0) ref.Parent = workspace
local sz = (start + Vector3.new(0,0,20)).magnitude > start.magnitude and -20 or 20  -- square toward map origin (Room Environment spawn z=25.5 sits near the floor edge z=32)
local corners = {Vector3.new(20,0,0), Vector3.new(20,0,sz), Vector3.new(0,0,sz), Vector3.new(0,0,0)}
for i = 1, 8 do
    delay(i * 3.5, function()
        local c = p.Character
        local t = c and c:FindFirstChild('Torso')
        local d = t and (t.Position - start).magnitude or -1
        local sp = t and t.Velocity.magnitude or -1
        error('WALK_TICK i=' .. i .. ' dist=' .. tostring(d) .. ' speed=' .. tostring(sp) .. ' hp=' .. tostring(c and c.Humanoid.Health) .. ' steps=' .. tostring(_G.st))
    end)
end
local i = 0
while true do
    i = i % 4 + 1
    p.Character.Humanoid:MoveTo(start + corners[i], ref)
    wait(2)
end
"""


def crash_window(pid):
    found, pids = [], (pid, *werfault())
    cb = ctypes.WINFUNCTYPE(ctypes.c_bool, ctypes.c_void_p, ctypes.c_void_p)
    def f(h, _):
        buf = ctypes.create_unicode_buffer(256)
        ctypes.windll.user32.GetWindowTextW(h, buf, 256)
        wp = ctypes.c_ulong()
        ctypes.windll.user32.GetWindowThreadProcessId(h, ctypes.byref(wp))
        if wp.value in pids and ctypes.windll.user32.IsWindowVisible(h) and ('Crash' in buf.value or 'has stopped' in buf.value):
            found.append(buf.value)
        return True
    ctypes.windll.user32.EnumWindows(cb(f), 0)
    return found


def launch_hidden(args, cwd):
    """Start without focus; keep its windows off-screen at the bottom of the Z-order (never minimized: D3D would lose
    the device and RunService stalls). ROC_SHOW=1 shows the window normally."""
    import os, threading
    si = subprocess.STARTUPINFO(); si.dwFlags = 1; si.wShowWindow = 4  # STARTF_USESHOWWINDOW, SW_SHOWNOACTIVATE
    proc = subprocess.Popen(args, cwd=cwd, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, startupinfo=si)
    if os.environ.get('ROC_SHOW') == '1':
        return proc
    u = ctypes.windll.user32
    u.SetWindowPos.argtypes = [ctypes.c_void_p, ctypes.c_void_p] + [ctypes.c_int] * 4 + [ctypes.c_uint]
    cb = ctypes.WINFUNCTYPE(ctypes.c_bool, ctypes.c_void_p, ctypes.c_void_p)
    def park():
        while proc.poll() is None:
            def f(h, _):
                wp = ctypes.c_ulong(); u.GetWindowThreadProcessId(h, ctypes.byref(wp))
                if wp.value == proc.pid and u.IsWindowVisible(h):
                    u.SetWindowPos(h, ctypes.c_void_p(1), -4000, 0, 0, 0, 0x0001 | 0x0010)  # HWND_BOTTOM, NOSIZE|NOACTIVATE
                return True
            u.EnumWindows(cb(f), 0)
            time.sleep(0.05)
    threading.Thread(target=park, daemon=True).start()
    return proc


def werfault():
    out = subprocess.run(['tasklist', '/FI', 'IMAGENAME eq WerFault.exe', '/FO', 'CSV', '/NH'], capture_output=True, text=True).stdout
    return [int(l.split('","')[1]) for l in out.splitlines() if l.startswith('"WerFault')]


QUICK = '--quick' in sys.argv
if QUICK:
    sys.argv.remove('--quick')
    PROBE = (PROBE.replace('for i = 1, 8 do', 'for i = 1, 3 do').replace('delay(i * 3.5,', 'delay(i * 1.6,')
             .replace('wait(2)\nlocal start', 'wait(1)\nlocal start').replace('    wait(2)\nend', '    wait(1.2)\nend'))


def crash_dump(proc, exe):
    """Write out/one-build/dumps/EXE.dmp from the live crashed process (cdb -pv attach), then print walkfail DUMPSITE from dumpsite.py."""
    cdb = r'C:\Program Files (x86)\Windows Kits\10\Debuggers\x86\cdb.exe'
    dmp = ROOT_ / 'out/one-build/dumps' / (exe.name + '.dmp')
    dmp.parent.mkdir(parents=True, exist_ok=True)
    dmp.unlink(missing_ok=True)
    if proc.poll() is not None:
        print('walkfail DUMPSITE no dump: process exited before attach (cdb -g -G launch needed)')
        return
    try:
        subprocess.run([cdb, '-pv', '-p', str(proc.pid), '-c', '.dump /mh /o %s;qd' % dmp], capture_output=True, timeout=60)
    except Exception as e:
        print('walkfail DUMPSITE dump failed: %r' % e)
        return
    if not dmp.exists():
        print('walkfail DUMPSITE dump not written')
        return
    o = subprocess.run([sys.executable, str(ROOT_ / 'work/native-client/link/dumpsite.py'), str(dmp)], capture_output=True, text=True, timeout=120).stdout.strip().splitlines()
    print('walkfail DUMPSITE ' + (' | '.join(l.strip() for l in o[:3] if not l.startswith('instr:')) or 'dumpsite empty'))


ROOT_ = Path(__file__).resolve().parents[2]


def main():
    exe = Path(sys.argv[1]).resolve(strict=True)
    place = sys.argv[2] if len(sys.argv) > 2 else None
    before = set(LOGDIR.glob('log_*.txt'))
    proc = launch_hidden([str(exe)] + ([place] if place else []) + ['-script', PROBE], str(exe.parent))
    dead = None
    for s in range(14 if QUICK else 40):
        time.sleep(1)
        if proc.poll() is not None or crash_window(proc.pid):
            dead = s + 1
            break
        if QUICK and s >= 4 and any('speed=' in l and float(l.split('speed=')[1].split()[0]) > 1
                                    for pth in set(LOGDIR.glob('log_*.txt')) - before
                                    for l in pth.read_text(errors='replace').splitlines() if 'WALK_TICK i=' in l and 'error(' not in l):
            break  # early pass signal; the log flushes lazily, so otherwise the full window runs
    alive = dead is None
    cw = crash_window(proc.pid)
    if not alive:
        crash_dump(proc, exe)   # before kill: the WER dialog keeps the process alive; attach and write a minidump
    proc.kill()
    time.sleep(0.5)
    ticks = [l.strip() for pth in set(LOGDIR.glob('log_*.txt')) - before
             for l in pth.read_text(errors='replace').splitlines() if 'WALK_TICK i=' in l and 'error(' not in l]
    for t in ticks:
        print(t)
    ds = [float(t.split('dist=')[1].split()[0]) for t in ticks]
    moved = (any(float(t.split('speed=')[1].split()[0]) > 1 for t in ticks) if QUICK else len(set(round(d, 1) for d in ds)) >= 4) and bool(ds) and min(ds) >= 0
    new = set(LOGDIR.glob('log_*.txt')) - before
    own = [p for p in new if 'WALK_TICK' in p.read_text(errors='replace')] or list(new)  # only this run's client logs (playsolo90: a concurrent DRAG test log failed the gate)
    errs = [l.strip() for pth in own
            for l in pth.read_text(errors='replace').splitlines() if 'Error:' in l and 'WALK_TICK' not in l]
    allow = [re.compile(l.strip()) for l in open(os.environ['WALK_ALLOW']) if l.strip() and not l.startswith('#')] if os.environ.get('WALK_ALLOW') else []
    errs = [e for e in errs if not any(a.search(e.split('Error:', 1)[-1].strip()) for a in allow)]  # per-map content errors (owner 12-06: Thrillville walk)
    for e in errs:
        print('SCRIPT', e)
    ok = alive and len(ticks) >= (1 if QUICK else 6) and moved and not cw and not errs
    if ticks and all(' steps=0' in t for t in ticks):
        print('RUN_STALL: RunService never stepped (intermittent; D3D device-lost/occlusion timing), rerun before bisecting')
    print('alive=%s died_at=%s crash_windows=%s ticks=%d moved=%s' % (alive, dead, cw, len(ticks), moved))
    print('WALK_TEST', 'PASS' if ok else 'FAIL')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
