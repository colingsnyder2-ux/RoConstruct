"""Live capture from ONE original-client session per scene group (scenes.master Lua walks the scenes on a timer; red marker = sync).
usage: python orig_live.py OUTDIR [--mode 4] [--T 1.2] [--only a,b] [--group blank|all]"""
import os, ctypes, ctypes.wintypes as wt, subprocess, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import numpy as np, scenes, orig_capture as oc

def red_frac(img):
    a = np.asarray(img.resize((100, 75)))
    return float(((a[..., 0] > 100) & (a[..., 1] < 60) & (a[..., 2] < 60)).mean())

def live(group, m, outdir, vw=800, vh=600):
    names, T = m['names'], m['T']
    place = []
    if group == 'all': place = [oc.stage_map('rc_all', 'rc_all')]
    lua = 'wait(2) ' + m['lua']
    p = subprocess.Popen([str(oc.STAGE / 'Roblox.exe')] + place + ['-script', lua], cwd=str(oc.STAGE))
    try:
        t0 = time.time(); main = view = None
        while time.time() - t0 < 40 and not view: main, view = oc.find_view(p.pid); time.sleep(0.5)
        for h in oc.tops(p.pid):
            if oc.cls(h) == '#32770': oc.u.PostMessageW(h, 0x10, 0, 0)
        oc.u.SetWindowPos(main, wt.HWND(-1), 0, 0, 1200, 900, 0x40); time.sleep(1.0)
        r = wt.RECT(); oc.u.GetClientRect(view, ctypes.byref(r))
        oc.u.SetWindowPos(main, wt.HWND(-1), 0, 0, 1200 + vw - r.right, 900 + vh - r.bottom, 0x40)
        pt = wt.POINT(vw - 2, vh - 2); oc.u.ClientToScreen(view, ctypes.byref(pt)); oc.u.SetCursorPos(pt.x, pt.y)
        reds = nons = 0; t_sync = None; first_non = 0; t0 = time.time()
        while time.time() - t0 < 90:
            if p.poll() is not None: raise RuntimeError('original client exited/crashed, code %s' % p.poll())
            try: _, v2 = oc.find_view(p.pid); f = red_frac(oc.grab(v2 or view)); now = time.perf_counter()
            except RuntimeError: time.sleep(0.05); continue
            if f > 0.05 or nons: print("f", round(f, 2), round(now % 1000, 2), flush=True)
            if f > 0.8: reds += 1; nons = 0
            elif reds >= 5:
                if nons == 0: first_non = now
                nons += 1
                if nons >= 3: t_sync = first_non; break
            else: reds = 0
        if t_sync is None: raise RuntimeError('sync marker never seen')
        for k, n in enumerate(names):
            t = t_sync + T * k + 0.75 * T
            while time.perf_counter() < t: time.sleep(0.01)
            oc.grab(view).save(outdir / f'{n}.png'); print('ORIG', n, flush=True)
    finally:
        p.kill(); p.wait()

def main():
    a = sys.argv[1:]; outdir = Path(a.pop(0)); mode = 4; T = 1.5; only = None; grp = None
    while a:
        k = a.pop(0)
        if k == '--mode': mode = int(a.pop(0))
        elif k == '--T': T = float(a.pop(0))
        elif k == '--only': only = a.pop(0).split(',')
        elif k == '--group': grp = a.pop(0)
    outdir.mkdir(parents=True, exist_ok=True); oc.stage()
    backup = oc.SETTINGS.read_bytes() if oc.SETTINGS.is_file() else None
    oc.SETTINGS.parent.mkdir(parents=True, exist_ok=True); oc.SETTINGS.write_text(oc.XML % mode)
    try:
        for g, m in scenes.masters(only, T).items():
            if not grp or g == grp: live(g, m, outdir)
    finally:
        if backup is None: oc.SETTINGS.unlink(missing_ok=True)
        else: oc.SETTINGS.write_bytes(backup)

if __name__ == '__main__': main()
