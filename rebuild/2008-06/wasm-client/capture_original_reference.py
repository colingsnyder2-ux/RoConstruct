"""Capture the original June 2008 client (0.3.809.0) rendering a place in Play Solo, as the
pixel reference for the browser build.

Mirrors CRobloxDoc Play Solo (CRobloxDoc.cpp handle_4500d0): Roblox.exe <place.rbxl> -script "<visit>",
with the same Play Solo script BrowserClientEntry.cpp runs. Graphics mode is forced through the real
settings store (%LOCALAPPDATA%\\Roblox\\GlobalSettings7.xml, GlobalSettings.cpp 00568460) and restored.

usage: python capture_original_reference.py [--mode 4] [--seconds 10] [--map crossroads.rbxl]
  graphicsMode tokens (measured from the client's own GlobalSettings log):
  2 "OpenGL stable" (G3D), 3 "Direct3D experimental" (rgdx.dll), 4 "OpenGL experimental" (rggl.dll)
Writes work/wasm-client/reference/<map>-mode<N>.png and .json (view size, camera).
The view is read with PrintWindow(PW_RENDERFULLCONTENT): no focus change, no other window's pixels.
"""
import argparse
import ctypes
import ctypes.wintypes as wt
import json
import re
import os
import shutil
import subprocess
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
ORIGINAL = Path.home() / 'OneDrive/Desktop/June 22 (0.3.809.0)'
STAGE = ROOT / 'work/wasm-client/original-client'
OUT = ROOT / 'work/wasm-client/reference'
SETTINGS = Path(os.environ['LOCALAPPDATA']) / 'Roblox' / 'GlobalSettings7.xml'
LOGDIR = Path(os.environ['LOCALAPPDATA']) / 'Roblox' / 'logs'

# Same Play Solo script as BrowserClientEntry.cpp kPlaySoloScript. Crossroads has 8 SpawnLocations
# (random spawn), so the camera is pinned to REF_CAMERA every frame on both sides; the browser
# comparison (compare_reference.cjs) runs this exact script.
REF_CAMERA = 'CFrame.new(Vector3.new(60, 70, 140), Vector3.new(0, 10, 0))'
# CameraType Fixed: the Custom controller would otherwise re-aim at the character between script resumes.
PIN = (
    "local cam = workspace.CurrentCamera cam.CameraType = Enum.CameraType.Fixed "
    "while true do cam.CoordinateFrame = " + REF_CAMERA + " cam.Focus = CFrame.new(Vector3.new(0, 10, 0)) wait() end"
)
PLAY_SOLO = (
    "local p = game:GetService('Players'):CreateLocalPlayer(0) "
    "p:LoadCharacter() "
    "game:GetService('RunService'):Run() " + PIN
)

SETTINGS_XML = '''<roblox xmlns:xmime="http://www.w3.org/2005/05/xmlmime" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" xsi:noNamespaceSchemaLocation="http://www.roblox.com/roblox.xsd" version="4">
	<External>null</External>
	<External>nil</External>
	<Item class="RenderSettings">
		<Properties>
			<string name="Name">Rendering</string>
			<token name="graphicsMode">%(mode)d</token>
			<token name="Bevels">%(bevels)d</token>
			<token name="Shadow">%(shadow)d</token>
			<Vector2int16 name="WindowSize"><X>%(w)d</X><Y>%(h)d</Y></Vector2int16>
		</Properties>
	</Item>
</roblox>
'''

user32 = ctypes.windll.user32
gdi32 = ctypes.windll.gdi32


def process_windows(pid):
    found = []
    cb = ctypes.WINFUNCTYPE(ctypes.c_bool, wt.HWND, wt.LPARAM)

    def top(h, _):
        owner = wt.DWORD()
        user32.GetWindowThreadProcessId(h, ctypes.byref(owner))
        if owner.value == pid and user32.IsWindowVisible(h):
            found.append(h)
        return True
    user32.EnumWindows(cb(top), 0)
    return found


def largest_child(hwnd):
    best = [None, 0]
    cb = ctypes.WINFUNCTYPE(ctypes.c_bool, wt.HWND, wt.LPARAM)

    def child(h, _):
        r = wt.RECT()
        user32.GetClientRect(h, ctypes.byref(r))
        area = r.right * r.bottom
        if user32.IsWindowVisible(h) and area > best[1] and not user32.GetWindow(h, 5):  # GW_CHILD: leaf
            best[:] = [h, area]
        return True
    user32.EnumChildWindows(hwnd, cb(child), 0)
    return best[0]


def grab(hwnd, path):
    """PrintWindow(PW_RENDERFULLCONTENT) of the view window itself (works while occluded)."""
    from PIL import Image
    r = wt.RECT()
    user32.GetClientRect(hwnd, ctypes.byref(r))
    w, h = r.right, r.bottom
    screen = user32.GetDC(0)
    mem = gdi32.CreateCompatibleDC(screen)
    bmp = gdi32.CreateCompatibleBitmap(screen, w, h)
    gdi32.SelectObject(mem, bmp)
    if not user32.PrintWindow(hwnd, mem, 1 | 2):  # PW_CLIENTONLY | PW_RENDERFULLCONTENT
        raise SystemExit('PrintWindow failed')
    buf = ctypes.create_string_buffer(w * h * 4)
    header = (ctypes.c_uint32 * 10)(40, w, (-h) & 0xffffffff, 1 | (32 << 16), 0, 0, 0, 0, 0, 0)
    gdi32.GetDIBits(mem, bmp, 0, h, buf, header, 0)
    gdi32.DeleteObject(bmp)
    gdi32.DeleteDC(mem)
    user32.ReleaseDC(0, screen)
    Image.frombuffer('RGBA', (w, h), buf.raw, 'raw', 'BGRA', 0, 1).convert('RGB').save(path)
    return w, h


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--mode', type=int, default=4)
    ap.add_argument('--seconds', type=float, default=10)
    ap.add_argument('--map', default='crossroads.rbxl')
    # CRenderSettings BevelMode / ShadowMode: 0 Auto, 1 On, 2 Off
    ap.add_argument('--bevels', type=int, default=1)
    ap.add_argument('--shadow', type=int, default=1)
    ap.add_argument('--width', type=int, default=1280)
    ap.add_argument('--height', type=int, default=720)
    ap.add_argument('--camera', help='px,py,pz,fx,fy,fz eye + focus (default: crossroads REF_CAMERA)')
    ap.add_argument('--pin-file', help='Lua file replacing the camera pin loop (e.g. character closeup)')
    ap.add_argument('--tag', default='', help='suffix for output stem')
    args = ap.parse_args()
    global REF_CAMERA, PIN, PLAY_SOLO
    if args.camera:
        px, py, pz, fx, fy, fz = [float(v) for v in args.camera.split(',')]
        REF_CAMERA = f'CFrame.new(Vector3.new({px}, {py}, {pz}), Vector3.new({fx}, {fy}, {fz}))'
        PIN = PIN.replace('CFrame.new(Vector3.new(60, 70, 140), Vector3.new(0, 10, 0))', REF_CAMERA).replace(
            'cam.Focus = CFrame.new(Vector3.new(0, 10, 0))', f'cam.Focus = CFrame.new(Vector3.new({fx}, {fy}, {fz}))')
        PLAY_SOLO = PLAY_SOLO.split('local cam')[0] + PIN

    if args.pin_file:
        PIN = ' '.join(Path(args.pin_file).read_text().split())
        PLAY_SOLO = PLAY_SOLO.split('local cam')[0] + PIN
        REF_CAMERA = 'pin-file:' + args.pin_file

    if not STAGE.is_dir():
        shutil.copytree(ORIGINAL, STAGE, ignore=shutil.ignore_patterns('logs', '*.dmp', 'RobloxRebuilt*'))
    place = STAGE / args.map
    shutil.copy2(ROOT / 'work/wasm-client/browser-build/maps' / args.map, place)
    OUT.mkdir(parents=True, exist_ok=True)

    backup = SETTINGS.read_bytes() if SETTINGS.is_file() else None
    SETTINGS.parent.mkdir(parents=True, exist_ok=True)
    SETTINGS.write_text(SETTINGS_XML % {'mode': args.mode, 'bevels': args.bevels, 'shadow': args.shadow, 'w': args.width, 'h': args.height})
    before = set(LOGDIR.glob('log_*.txt')) if LOGDIR.is_dir() else set()
    script = PLAY_SOLO
    proc = subprocess.Popen([str(STAGE / 'Roblox.exe'), str(place), '-script', script], cwd=str(STAGE))
    stem = f'{Path(args.map).stem}-mode{args.mode}{args.tag}'
    try:
        time.sleep(args.seconds)
        tops = process_windows(proc.pid)
        if not tops:
            raise SystemExit('Original client opened no window (exit %s)' % proc.poll())
        main_wnd = max(tops, key=lambda h: (lambda r: (user32.GetWindowRect(h, ctypes.byref(r)), r.right - r.left)[1])(wt.RECT()))
        # The Ogre render window is the view HWND Ogre logs as externalWindowHandle.
        view = None
        for g in sorted(set(LOGDIR.glob('log_*gfx.txt')) - before):
            m = re.search(r'externalWindowHandle=(\d+)', g.read_text(errors='replace'))
            if m:
                view = int(m.group(1))
        view = view or largest_child(main_wnd) or main_wnd
        w, h = grab(view, OUT / f'{stem}.png')
        logs = []
        for p in sorted(set(LOGDIR.glob('log_*.txt')) - before):
            logs += [l.strip() for l in p.read_text(errors='replace').splitlines()
                     if 'REF_CAMERA' in l or 'graphicsMode' in l or 'loadState' in l or 'Bevel' in l or 'Shadow' in l]
        (OUT / f'{stem}.json').write_text(json.dumps({'mode': args.mode, 'bevels': args.bevels, 'shadow': args.shadow, 'view': [w, h], 'camera': REF_CAMERA, 'pin': PIN, 'log': logs[-20:]}, indent=2))
        print(f'REFERENCE {OUT / stem}.png view={w}x{h}')
        print('\n'.join(logs[-8:]))
    finally:
        proc.kill()
        if backup is None:
            SETTINGS.unlink(missing_ok=True)
        else:
            SETTINGS.write_bytes(backup)


if __name__ == '__main__':
    main()
