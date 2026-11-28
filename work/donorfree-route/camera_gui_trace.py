"""Trace the camera GUI builder calls in the rebuilt 2008 client.

Run from work/donorfree-route:
  python camera_gui_trace.py run/RobloxQTSweep.exe

Attaches after the main window exists, so it captures File->New and Run rebuilds.
Writes auto/sweep-20261128/camera-gui-trace.json.
"""
import ctypes
import ctypes.wintypes as w
import json
import os
import subprocess
import sys
import time
from pathlib import Path

import frida

H = Path(__file__).resolve().parent
u = ctypes.WinDLL('user32')
P = ctypes.WINFUNCTYPE(w.BOOL, w.HWND, w.LPARAM)


def cls(h):
    b = ctypes.create_unicode_buffer(128)
    u.GetClassNameW(h, b, 128)
    return b.value


def main_window(pid, seconds=15):
    end = time.time() + seconds
    while time.time() < end:
        found = []

        def cb(h, _):
            q = w.DWORD()
            u.GetWindowThreadProcessId(h, ctypes.byref(q))
            if q.value == pid and u.IsWindowVisible(h) and cls(h).startswith('Afx:'):
                found.append(h)
            return True

        u.EnumWindows(P(cb), 0)
        if found:
            return found[0]
        time.sleep(0.25)
    return None


JS = r"""
const addresses = {
  buildGui: ptr('0x00632370'),
  buildRightPalette: ptr('0x006307c0'),
  buildRightPaletteItems: ptr('0x00558660'),
  buildControlHud: ptr('0x007e70e0')
};
const counts = {};
for (const name of Object.keys(addresses)) {
  counts[name] = 0;
  Interceptor.attach(addresses[name], { onEnter() { counts[name]++; } });
}
rpc.exports = { counts() { return Object.assign({}, counts); } };
"""


def run(exe, label):
    exe = os.path.abspath(exe)
    p = subprocess.Popen([exe], cwd=os.path.dirname(exe))
    m = main_window(p.pid)
    if not m:
        if p.poll() is None:
            p.kill()
        raise SystemExit('no main window for %s' % exe)
    session = frida.attach(p.pid)
    script = session.create_script(JS)
    script.on('message', lambda message, data: print('frida:', message))
    script.load()
    time.sleep(1)
    initial = script.exports_sync.counts()
    u.PostMessageW(m, 0x111, 0xE100, 0)  # ID_FILE_NEW
    time.sleep(5)
    after_new = script.exports_sync.counts()
    u.PostMessageW(m, 0x111, 0x80c6, 0)  # Run / Play Solo
    time.sleep(5)
    after_run = script.exports_sync.counts()
    result = {'exe': exe, 'label': label, 'initial': initial,
              'after_file_new': after_new, 'after_run': after_run,
              'alive': p.poll() is None}
    if p.poll() is None:
        p.kill()
    session.detach()
    return result


if __name__ == '__main__':
    exe = sys.argv[1] if len(sys.argv) > 1 else 'run/RobloxQTSweep.exe'
    label = sys.argv[2] if len(sys.argv) > 2 else 'candidate'
    result = run(exe, label)
    path = H / 'auto' / 'sweep-20261128' / ('camera-gui-trace-%s.json' % label)
    path.write_text(json.dumps(result, indent=2), encoding='utf-8')
    print(json.dumps(result, indent=2))
    print(path)
