"""Pixel-diff the Wasm client against the real June 2008 client (OpenGL experimental, Bevels+Shadows On).
usage: python pixeldiff.py [--maps crossroads,balance,sfoth1,happy-home] [--recapture] [--thr 16] [--mode 4]
          [--mask map=x,y,w,h ...]   (regions excluded from the metric, e.g. the spawn ForceField)
Per map: ensures work/wasm-client/reference/<map>-mode<N>.png (+json) exists (capture_original_reference.py,
captures after --settle seconds so the spawn ForceField has stopped flickering), screenshots the Wasm client with
the same pinned camera/view size (pixeldiff_shot.cjs), writes <map>-mode<N>-pixeldiff.png (ref | wasm | diff x4)
and -pixeldiff.json. A missing reference is reported, never faked."""
import argparse, json, re, subprocess, sys
from pathlib import Path
import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
REF = ROOT / 'work/wasm-client/reference'
CAMS = {'crossroads': None}  # None = capture default camera


def spawn_camera(map_file):
    s = map_file.read_bytes().decode('latin1')
    m = re.search(r'class="SpawnLocation".{0,1500}?<CoordinateFrame name="CFrame">\s*<X>([-\d.e]+)</X>\s*<Y>([-\d.e]+)</Y>\s*<Z>([-\d.e]+)</Z>', s, re.S)
    x, y, z = [float(v) for v in m.groups()]
    return f'{x + 35},{y + 30},{z + 60},{x},{y},{z}'  # 3/4 view of the first spawn


def metrics(ref, ours, thr, masks):
    h, w = ref.shape[:2]
    o = np.zeros_like(ref); hh, ww = min(h, ours.shape[0]), min(w, ours.shape[1]); o[:hh, :ww] = ours[:hh, :ww]
    d = np.abs(ref.astype(int) - o.astype(int))
    keep = np.ones((h, w), bool)
    for x, y, mw, mh in masks: keep[y:y + mh, x:x + mw] = False
    mx = d.max(axis=2)
    n = keep.sum()
    # coarse region split (thirds of height) to localize sky / mid / ground divergence
    bands = {k: float((mx[a:b][keep[a:b]] > thr).mean() * 100) for k, (a, b) in
             {'top_third': (0, h // 3), 'mid_third': (h // 3, 2 * h // 3), 'bottom_third': (2 * h // 3, h)}.items()}
    return d, keep, {
        'pctOverThr': float((mx[keep] > thr).sum() / n * 100), 'thr': thr,
        'pctExact': float((mx[keep] == 0).sum() / n * 100),
        'meanAbsErr_RGB': [float(d[..., k][keep].mean()) for k in range(3)],
        'meanAbsErr': float(d[keep].mean()),
        'meanSignedErr_RGB(wasm-ref)': [float((o[..., k].astype(int) - ref[..., k].astype(int))[keep].mean()) for k in range(3)],
        'bandPctOverThr': bands, 'maskedPx': int((~keep).sum())}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--maps', default='crossroads,balance,sfoth1,happy-home')
    ap.add_argument('--mode', type=int, default=4)
    ap.add_argument('--recapture', action='store_true')
    ap.add_argument('--settle', type=float, default=16)
    ap.add_argument('--wasm-seconds', type=float, default=16)
    ap.add_argument('--thr', type=int, default=16)
    ap.add_argument('--closeup', action='store_true', help='front-facing character closeup (use with --maps happy-home)')
    ap.add_argument('--mask', action='append', default=[])
    a = ap.parse_args()
    masks = {}
    for m in a.mask:
        k, v = m.split('='); masks.setdefault(k, []).append([int(t) for t in v.split(',')])
    summary = {}
    for name in a.maps.split(','):
        tag = '-closeup' if a.closeup else ''
        stem = f'{name}-mode{a.mode}{tag}'
        ref_png, ref_json = REF / f'{stem}.png', REF / f'{stem}.json'
        res = {}
        if a.recapture or not (ref_png.is_file() and ref_json.is_file()):
            cmd = [sys.executable, str(HERE / 'capture_original_reference.py'), '--mode', str(a.mode),
                   '--map', f'{name}.rbxl', '--seconds', str(a.settle)]
            if a.closeup: cmd += ['--pin-file', str(HERE / 'closeup_pin.lua'), '--tag=' + tag]
            cam = None if a.closeup else CAMS.get(name, 'auto')
            if cam == 'auto' and not a.closeup: cam = spawn_camera(ROOT / f'work/wasm-client/browser-build/maps/{name}.rbxl')
            if cam: cmd += ['--camera=' + cam]
            r = subprocess.run(cmd, capture_output=True, text=True, timeout=180)
            if r.returncode or not ref_png.is_file():
                res = {'status': 'NO_REFERENCE', 'why': (r.stdout + r.stderr).strip()[-300:]}
                summary[name] = res; print(name, res); continue
        ours = REF / f'{stem}-wasm.png'
        r = subprocess.run(['node', str(HERE / 'pixeldiff_shot.cjs'), name, str(ref_json), str(ours), str(a.wasm_seconds)],
                           capture_output=True, text=True, timeout=300)
        if not ours.is_file():
            res = {'status': 'WASM_FAIL', 'why': (r.stdout + r.stderr).strip()[-300:]}
            summary[name] = res; print(name, res); continue
        ref = np.array(Image.open(ref_png).convert('RGB')); wa = np.array(Image.open(ours).convert('RGB'))
        d, keep, m = metrics(ref, wa, a.thr, masks.get(name, []))
        vis = np.clip(d * 4, 0, 255).astype(np.uint8); vis[~keep] = (0, 0, 255)
        Image.fromarray(np.concatenate([ref, wa[:ref.shape[0], :ref.shape[1]] if wa.shape == ref.shape else np.array(Image.fromarray(wa).resize(ref.shape[1::-1])), vis], axis=1)).save(REF / f'{stem}-pixeldiff.png')
        res = {'status': 'OK', 'view': list(ref.shape[1::-1]), 'wasmCanvas': list(wa.shape[1::-1]),
               'refMeta': json.loads(ref_json.read_text()).get('camera'), **m}
        (REF / f'{stem}-pixeldiff.json').write_text(json.dumps(res, indent=2))
        summary[name] = res
        print(f"{name}: {m['pctOverThr']:.1f}% >thr{a.thr}, meanErr {m['meanAbsErr']:.2f} RGB {[round(v,1) for v in m['meanAbsErr_RGB']]}, bands {({k: round(v) for k, v in m['bandPctOverThr'].items()})}")
    (REF / 'pixeldiff-summary.json').write_text(json.dumps(summary, indent=2))


if __name__ == '__main__':
    main()
