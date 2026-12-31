"""Pixel diff of two scene dirs. usage: python diff.py REFDIR WASMDIR OUTDIR [--thr 16] [scene ...]
Per scene: MAE (0-255, RGB mean), % pixels with any channel diff > thr, RMSE, PSNR; writes <scene>-diff.png (ref | wasm | |diff|x4)
and results.json. Masked (excluded) regions: the engine's Tools/Insert/Fullscreen bar (top-left 500x24), nav buttons
(bottom-right 60x60) and the cursor is moved off-screen by the original capture."""
import json, sys
from pathlib import Path
import numpy as np
from PIL import Image

def mask_for(h, w):
    m = np.ones((h, w), bool); m[:26, :505] = False; m[h - 64:, w - 64:] = False; return m

def compare(ref, ours, thr=16):
    a = np.asarray(Image.open(ref).convert('RGB')).astype(int); b = np.asarray(Image.open(ours).convert('RGB')).astype(int)
    if a.shape != b.shape: return None, a, b, None
    m = mask_for(*a.shape[:2]); d = np.abs(a - b); dm = d[m]
    return dict(mae=float(dm.mean()), pct_over=float(100 * (dm.max(axis=1) > thr).mean()), pct_any=float(100 * (dm.max(axis=1) > 0).mean()),
                rmse=float(np.sqrt((dm ** 2).mean())), psnr=float(20 * np.log10(255 / max(np.sqrt((dm ** 2).mean()), 1e-9))),
                mean_signed_rgb=[float((b - a)[..., c][m].mean()) for c in range(3)]), a, b, d

def main():
    args = sys.argv[1:]; ref, wasm, out = map(Path, args[:3]); args = args[3:]; thr = 16
    if args[:1] == ['--thr']: thr = int(args[1]); args = args[2:]
    out.mkdir(parents=True, exist_ok=True); res = {}
    for r in sorted(ref.glob('*.png')):
        n = r.stem
        if args and n not in args: continue
        w = wasm / r.name
        if not w.is_file(): res[n] = dict(status='MISSING wasm'); continue
        s, a, b, d = compare(r, w, thr)
        if s is None: res[n] = dict(status=f'SIZE {a.shape} vs {b.shape}'); continue
        h, wd = a.shape[:2]; m = mask_for(h, wd)
        vis = np.clip(d * 4, 0, 255).astype(np.uint8); vis[~m] = 0
        Image.fromarray(np.concatenate([a.astype(np.uint8), b.astype(np.uint8), vis], 1)).save(out / f'{n}-diff.png')
        res[n] = dict(status='OK', **s)
    (out / 'results.json').write_text(json.dumps(res, indent=1))
    print(f"{'scene':16}{'MAE':>7}{'%>thr':>8}{'%any':>7}{'PSNR':>7}   dRGB(wasm-ref)")
    for n, s in sorted(res.items(), key=lambda kv: -kv[1].get('mae', -1)):
        print(f"{n:16}{s['mae']:7.2f}{s['pct_over']:8.1f}{s['pct_any']:7.1f}{s['psnr']:7.1f}   {[round(v, 1) for v in s['mean_signed_rgb']]}" if s['status'] == 'OK' else f"{n:16}{s['status']}")
    ok = [s for s in res.values() if s['status'] == 'OK']
    if ok: print(f"{'MEAN':16}{np.mean([s['mae'] for s in ok]):7.2f}{np.mean([s['pct_over'] for s in ok]):8.1f}")

if __name__ == '__main__': main()
