"""Capture scenes from the original June 2008 client (copy of the install in work/render-parity/original;
the source folder is never run or modified).  usage: python -I orig_capture.py OUTDIR [--mode 4] [--w 800 --h 600] [scene ...]
Graphics mode is forced via %LOCALAPPDATA%\\Roblox\\GlobalSettings7.xml (restored afterwards): 3 = Direct3D
(rgdx.dll), 4 = OpenGL experimental (rggl.dll, the same Ogre GL render system the wasm build ports)."""
import ctypes, ctypes.wintypes as wt, json, os, re, shutil, subprocess, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import scenes

ROOT = Path(__file__).resolve().parents[4]
SRC = Path.home() / 'OneDrive/Desktop/June 22 (0.3.809.0)'
STAGE = ROOT / 'work/render-parity/original'
TEAPOT = ROOT / 'work/wasm-client/stable-build/avatar/charcustom/hats/fonts/teapot.mesh'
SETTINGS = Path(os.environ['LOCALAPPDATA']) / 'Roblox' / 'GlobalSettings7.xml'
LOGDIR = Path(os.environ['LOCALAPPDATA']) / 'Roblox' / 'logs'
XML = '''<roblox xmlns:xmime="http://www.w3.org/2005/05/xmlmime" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" xsi:noNamespaceSchemaLocation="http://www.roblox.com/roblox.xsd" version="4">
	<External>null</External>
	<External>nil</External>
	<Item class="RenderSettings">
		<Properties>
			<string name="Name">Rendering</string>
			<token name="graphicsMode">%d</token>
			<token name="Bevels">1</token>
			<token name="Shadow">1</token>
		</Properties>
	</Item>
</roblox>
'''
u = ctypes.windll.user32; g = ctypes.windll.gdi32
u.SetProcessDPIAware()
u.SetWindowPos.argtypes = [wt.HWND, wt.HWND, ctypes.c_int, ctypes.c_int, ctypes.c_int, ctypes.c_int, wt.UINT]
u.PostMessageW.argtypes = [wt.HWND, wt.UINT, wt.WPARAM, wt.LPARAM]
CB = ctypes.WINFUNCTYPE(ctypes.c_bool, wt.HWND, wt.LPARAM)

def tops(pid):
    out = []
    def f(h, _):
        o = wt.DWORD(); u.GetWindowThreadProcessId(h, ctypes.byref(o))
        if o.value == pid: out.append(h)
        return True
    u.EnumWindows(CB(f), 0); return out

def txt(h):
    b = ctypes.create_unicode_buffer(256); u.GetWindowTextW(h, b, 256); return b.value
def cls(h):
    b = ctypes.create_unicode_buffer(64); u.GetClassNameW(h, b, 64); return b.value

def find_view(pid):
    for h in tops(pid):
        if txt(h).startswith('Roblox - ['):
            kids = []
            u.EnumChildWindows(h, CB(lambda c, _: kids.append(c) or True), 0)
            for c in kids:
                if txt(c) == 'Roblox' and cls(c).startswith('Afx:'): return h, c
    return None, None

def grab(hwnd):
    from PIL import Image
    r = wt.RECT(); u.GetClientRect(hwnd, ctypes.byref(r)); w, h = r.right, r.bottom
    scr = u.GetDC(0); mem = g.CreateCompatibleDC(scr); bmp = g.CreateCompatibleBitmap(scr, w, h); g.SelectObject(mem, bmp)
    if not u.PrintWindow(hwnd, mem, 3): raise RuntimeError('PrintWindow failed')
    buf = ctypes.create_string_buffer(w * h * 4)
    hdr = (ctypes.c_uint32 * 10)(40, w, (-h) & 0xffffffff, 1 | (32 << 16), 0, 0, 0, 0, 0, 0)
    g.GetDIBits(mem, bmp, 0, h, buf, hdr, 0); g.DeleteObject(bmp); g.DeleteDC(mem); u.ReleaseDC(0, scr)
    return Image.frombuffer('RGBA', (w, h), buf.raw, 'raw', 'BGRA', 0, 1).convert('RGB')

def stage():
    if not STAGE.is_dir():
        shutil.copytree(SRC, STAGE, ignore=shutil.ignore_patterns('logs', '*.dmp'))
    shutil.copy2(ROOT / 'work/wasm-client/stable-build/assets/1029523', STAGE / 'content/fonts/rcmesh_1029523')
    if TEAPOT.is_file(): shutil.copy2(TEAPOT, STAGE / 'content/fonts/teapot.mesh')

ASSETS = ROOT / 'work/wasm-client/stable-build/assets'
def stage_map(file, name):
    """Copy of the place for the original: shareddata asset urls -> rbxasset://fonts/rcmesh_<id> (files copied from the served asset cache)."""
    import re
    t = ((ROOT / 'work/render-parity/places' / (file + '_orig.rbxl')) if file.startswith('rc_') else (ROOT / 'work/wasm-client/stable-build/maps' / file)).read_text('latin1')
    def fix(m):
        src = ASSETS / m.group(1)
        if src.is_file(): shutil.copy2(src, STAGE / 'content/fonts' / ('rcmesh_' + m.group(1))); return 'rbxasset://fonts/rcmesh_' + m.group(1)
        return m.group(0)
    t = re.sub(r'rbxasset://\.\./\.\./\.\./shareddata/assets/(\d+)', fix, t)
    p = STAGE / (name + '.rbxl'); p.write_text(t, 'latin1'); return str(p)

def capture(name, out, mode, vw, vh, settle):
    lua = scenes.SCENES[name]['lua']
    place = [stage_map(scenes.SCENES[name]['map'], name)] if 'map' in scenes.SCENES[name] else []
    # wait() first: Workspace.CurrentCamera / the default place do not exist yet when -script runs.
    p = subprocess.Popen([str(STAGE / 'Roblox.exe')] + place + ['-script', 'wait(2) ' + lua], cwd=str(STAGE))
    try:
        t0 = time.time(); main = view = None
        while time.time() - t0 < 40 and not view:
            main, view = find_view(p.pid); time.sleep(0.5)
        if not view: raise RuntimeError('no view window')
        for h in tops(p.pid):
            if cls(h) == '#32770': u.PostMessageW(h, 0x10, 0, 0)  # start-page dialog
        # size the main frame so the 3D view client area is exactly vw x vh (frame chrome measured once)
        u.SetWindowPos(main, wt.HWND(-1), 0, 0, 1200, 900, 0x40); time.sleep(1.0)
        r = wt.RECT(); u.GetClientRect(view, ctypes.byref(r))
        u.SetWindowPos(main, wt.HWND(-1), 0, 0, 1200 + vw - r.right, 900 + vh - r.bottom, 0x40)
        pt = wt.POINT(vw - 2, vh - 2); u.ClientToScreen(view, ctypes.byref(pt)); u.SetCursorPos(pt.x, pt.y)  # engine draws its cursor in the view: park it in the masked bottom-right corner
        time.sleep(settle + (8 if place else 0))
        _, v2 = find_view(p.pid); img = grab(v2 or view); img.save(out)
        return img.size
    finally:
        p.kill(); p.wait()

def main():
    a = sys.argv[1:]
    outdir = Path(a.pop(0)); mode = 4; vw, vh = 800, 600; settle = 4.0
    while a and a[0].startswith('--'):
        k = a.pop(0)
        if k == '--mode': mode = int(a.pop(0))
        elif k == '--w': vw = int(a.pop(0))
        elif k == '--h': vh = int(a.pop(0))
        elif k == '--settle': settle = float(a.pop(0))
    names = a or list(scenes.SCENES)
    outdir.mkdir(parents=True, exist_ok=True); stage()
    backup = SETTINGS.read_bytes() if SETTINGS.is_file() else None
    SETTINGS.parent.mkdir(parents=True, exist_ok=True); SETTINGS.write_text(XML % mode)
    try:
        for n in names:
            sz = capture(n, outdir / f'{n}.png', mode, vw, vh, settle)
            print('ORIG', n, sz, flush=True)
    finally:
        if backup is None: SETTINGS.unlink(missing_ok=True)
        else: SETTINGS.write_bytes(backup)

if __name__ == '__main__': main()
