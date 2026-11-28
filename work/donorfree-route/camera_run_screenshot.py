"""Launch a 2008 client, File->New, Run/Play Solo, screenshot the main window.

Run from work/donorfree-route:
  python camera_run_screenshot.py run/RobloxQTSweepMax2.exe max2
"""
import ctypes
import ctypes.wintypes as w
import os
import subprocess
import sys
import time
from pathlib import Path

from PIL import ImageGrab

H = Path(__file__).resolve().parent
u = ctypes.WinDLL('user32')
P = ctypes.WINFUNCTYPE(w.BOOL, w.HWND, w.LPARAM)


def cls(h):
    b = ctypes.create_unicode_buffer(128)
    u.GetClassNameW(h, b, 128)
    return b.value


def title(h):
    b = ctypes.create_unicode_buffer(256)
    u.GetWindowTextW(h, b, 256)
    return b.value


def rect(h):
    r = w.RECT()
    u.GetWindowRect(h, ctypes.byref(r))
    return r.left, r.top, r.right, r.bottom


def run(exe, label, secs=14.0):
    exe = str(Path(exe).resolve())
    p = subprocess.Popen([exe], cwd=os.path.dirname(exe))
    main = None
    end = time.time() + secs
    while time.time() < end and p.poll() is None:
        found = []

        def cb(h, _):
            pid = w.DWORD()
            u.GetWindowThreadProcessId(h, ctypes.byref(pid))
            if pid.value == p.pid and u.IsWindowVisible(h) and cls(h).startswith('Afx:'):
                found.append(h)
            return True

        u.EnumWindows(P(cb), 0)
        if found:
            main = found[0]
            break
        time.sleep(0.25)
    if not main:
        if p.poll() is None:
            p.kill()
        raise SystemExit('no main window for %s (exit=%r)' % (exe, p.poll()))
    time.sleep(1.5)
    u.PostMessageW(main, 0x111, 0xE100, 0)  # ID_FILE_NEW
    time.sleep(4)
    u.PostMessageW(main, 0x111, 0x80c6, 0)  # Run / Play Solo
    time.sleep(5)
    out = H / 'auto' / ('camera_run_%s.png' % label)
    ImageGrab.grab(bbox=rect(main), all_screens=True).save(out)
    print(label, 'title=', title(main), 'rect=', rect(main), 'pid=', p.pid, 'image=', out)
    if p.poll() is None:
        p.kill()
    return out


if __name__ == '__main__':
    run(sys.argv[1] if len(sys.argv) > 1 else 'run/RobloxOrig.exe',
        sys.argv[2] if len(sys.argv) > 2 else 'orig')
