"""Capture File->New and Play Solo windows with PrintWindow for stable comparison.

Runs each executable separately, posts ID_FILE_NEW and Run, and captures the
main Roblox window through PrintWindow/PW_RENDERFULLCONTENT so focus and screen
occlusion do not turn the screenshots black.

Usage: python camera_printwindow_capture.py orig run/RobloxOrig.exe
       python camera_printwindow_capture.py max2 run/RobloxQTSweepMax2.exe
       python camera_printwindow_capture.py vt run/RobloxQTSweepVT.exe
       python camera_printwindow_capture.py ir6 run/RobloxQTSweepIR6.exe
"""
import ctypes
import ctypes.wintypes as w
import os
import subprocess
import sys
import time
from pathlib import Path

from PIL import Image, ImageStat

H = Path(__file__).resolve().parent
u = ctypes.WinDLL('user32')
g = ctypes.WinDLL('gdi32')
CB = ctypes.WINFUNCTYPE(w.BOOL, w.HWND, w.LPARAM)


class BIH(ctypes.Structure):
    _fields_ = [
        ('a', w.DWORD), ('w', w.LONG), ('h', w.LONG), ('p', w.WORD),
        ('b', w.WORD), ('c', w.DWORD), ('s', w.DWORD), ('x', w.LONG),
        ('y', w.LONG), ('u', w.DWORD), ('i', w.DWORD),
    ]


def windows(pid):
    """Return visible Roblox top-level windows, largest first.

    The first enumerated window can be a 160x28 splash/popup. The camera proof
    must compare the actual Studio main window, so prefer Afx windows and then
    sort by client area instead of relying on enumeration order.
    """
    found = []

    def cb(h, _):
        p = w.DWORD()
        u.GetWindowThreadProcessId(h, ctypes.byref(p))
        if p.value != pid or not u.IsWindowVisible(h):
            return True
        t = ctypes.create_unicode_buffer(256)
        u.GetWindowTextW(h, t, 256)
        c = ctypes.create_unicode_buffer(128)
        u.GetClassNameW(h, c, 128)
        if 'Roblox' not in t.value and not c.value.startswith('Afx:'):
            return True
        r = w.RECT()
        u.GetWindowRect(h, ctypes.byref(r))
        area = (r.right - r.left) * (r.bottom - r.top)
        found.append((area, c.value.startswith('Afx:'), h))
        return True

    u.EnumWindows(CB(cb), 0)
    found.sort(key=lambda x: (x[1], x[0], x[2]), reverse=True)
    return found


def acquire(pid, timeout=25):
    """Wait for the real Studio frame, not the first enumerated popup."""
    main = None
    best = None
    end = time.time() + timeout
    while time.time() < end:
        ws = windows(pid)
        if ws:
            best = ws[0]
            if best[0] >= 120000 and best[1]:
                return best[2]
        time.sleep(0.25)
    return best[2] if best else None


def capture(h, out):
    r = w.RECT()
    u.GetWindowRect(h, ctypes.byref(r))
    W, Hgt = r.right - r.left, r.bottom - r.top
    cls = ctypes.create_unicode_buffer(128)
    u.GetClassNameW(h, cls, 128)
    hdc = u.GetWindowDC(h)
    mdc = g.CreateCompatibleDC(hdc)
    bmp = g.CreateCompatibleBitmap(hdc, W, Hgt)
    old = g.SelectObject(mdc, bmp)
    ok = u.PrintWindow(h, mdc, 2)
    bi = BIH(40, W, -Hgt, 1, 32, 0, 0, 0, 0, 0, 0)
    buf = ctypes.create_string_buffer(W * Hgt * 4)
    g.GetDIBits(mdc, bmp, 0, Hgt, buf, ctypes.byref(bi), 0)
    im = Image.frombuffer('RGBA', (W, Hgt), buf.raw, 'raw', 'BGRA', 0, 1).convert('RGB')
    im.save(out)
    g.SelectObject(mdc, old)
    g.DeleteObject(bmp)
    g.DeleteDC(mdc)
    u.ReleaseDC(h, hdc)
    view = im.crop((W // 4, Hgt // 3, 3 * W // 4, 5 * Hgt // 6))
    sd = sum(ImageStat.Stat(view).stddev) / 3
    print(out.name, 'PrintWindow=', ok, 'size=', im.size, 'view stddev=%.1f' % sd,
          'class=', cls.value, 'rect=', (r.left, r.top, r.right, r.bottom))
    return im


def run(label, exe):
    exe = str(Path(exe).resolve())
    p = subprocess.Popen([exe], cwd=os.path.dirname(exe))
    main = None
    best = None
    end = time.time() + 25
    while time.time() < end and p.poll() is None:
        ws = windows(p.pid)
        if ws:
            best = ws[0]
            # A real Studio frame is at least a few hundred pixels in each
            # dimension. Keep waiting briefly if only a splash/popup exists.
            if best[0] >= 120000 and best[1]:
                main = best[2]
                break
        time.sleep(0.25)
    if main is None and best is not None:
        main = best[2]
    if not main:
        p.kill()
        raise SystemExit('no main window: ' + exe)
    time.sleep(2)
    u.PostMessageW(main, 0x111, 0xE100, 0)  # ID_FILE_NEW
    time.sleep(6)
    capture(main, H / 'auto' / ('camera_gui_pw_%s.png' % label))
    u.PostMessageW(main, 0x111, 0x80c6, 0)  # Run / Play Solo
    time.sleep(6)
    capture(main, H / 'auto' / ('camera_run_pw_%s.png' % label))
    if p.poll() is None:
        p.kill()
    print(label, 'done')


if __name__ == '__main__':
    run(sys.argv[1], sys.argv[2])
