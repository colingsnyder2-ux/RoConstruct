#!/usr/bin/env python3
"""T3 gate analysis on the canvas screenshot (the in-browser glReadPixels path
returns only the first texel per row under emdawnwebgpu, see README, so the
authoritative gate is the rendered image, like T1/T2).

Checks:
  1. FBO round-trip: the box region rendered directly (left) vs the same box
     rendered into an FBO then displayed 1:1 with a NEAREST quad (right).
  2. Known-colour band: solid (0.2,0.4,0.6) -> exactly (51,102,153).
  3. Stencil shadow volume: ground pixels sampled at world points and compared
     with an analytic ray/box shadow test (same camera, light, box as t3main).
Usage: python analyze_t3.py [out3/canvas_t3.png]
"""
import sys
from pathlib import Path
import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
PNG = Path(sys.argv[1]) if len(sys.argv) > 1 else HERE / "out3/canvas_t3.png"

W, H = 960, 640
kRegW, kRegH = 380, 260
kRegAY, kRegAX, kRegBX = 340, 40, 540
kSolidY, kSolidH = 310, 20
kShY, kShX, kShW, kShH = 40, 40, 880, 260

im = Image.open(PNG).convert("RGB")
arr = np.asarray(im, dtype=np.int16)
ph, pw = arr.shape[:2]
print(f"png {pw}x{ph}")
# element screenshot may be 1 px taller than the 640 backing store
def px(x_gl, y_gl):
    """GL pixel coords (origin bottom-left) -> screenshot pixel via nearest."""
    sx = int(round(x_gl * pw / W))
    sy = int(round((H - y_gl) * ph / H))
    sx = max(0, min(pw - 1, sx)); sy = max(0, min(ph - 1, sy))
    return arr[sy, sx]

fails = 0

# ---- 1. FBO round-trip (interior of each region, edges excluded)
def region(x0, y0, w, h, inset=6):
    xs = np.round(np.arange(x0 + inset, x0 + w - inset) * pw / W).astype(int)
    ys = np.round((H - np.arange(y0 + inset, y0 + h - inset)) * ph / H).astype(int)
    return arr[np.ix_(ys, xs)]
A = region(kRegAX, kRegAY, kRegW, kRegH)
B = region(kRegBX, kRegAY, kRegW, kRegH)
dAB = np.abs(A - B).max(axis=2)
print(f"fbo_roundtrip: maxdiff={int(dAB.max())} mean={dAB.mean():.2f} pct>1={100.0*(dAB>1).mean():.2f}%")
if dAB.max() > 2:   # 1:1 NEAREST copy: allow only rounding at texel edges
    fails += 1; print("FAIL fbo_roundtrip")

# ---- 2. known-colour band
c = px(kRegAX + kRegW // 2, kSolidY + kSolidH // 2)
ok = tuple(int(v) for v in c) == (51, 102, 153)
print(f"solid_band: got {tuple(int(v) for v in c)} expect (51, 102, 153) -> {'PASS' if ok else 'FAIL'}")
fails += 0 if ok else 1

# ---- 3. stencil shadows
eye = np.array([0, 4, 9], dtype=float); ctr = np.zeros(3); up = np.array([0, 1, 0], dtype=float)
f = ctr - eye; f /= np.linalg.norm(f)
s = np.cross(f, up); s /= np.linalg.norm(s)
u = np.cross(s, f)
mv = np.eye(4)
mv[:3, 0], mv[:3, 1], mv[:3, 2], mv[:3, 3] = s, u, -f, [-s @ eye, -u @ eye, f @ eye]
tn = np.tan(np.deg2rad(25.0)); aspect = kShW / kShH
n, ff = 0.5, 100.0
l, r, b, t = -aspect * tn, aspect * tn, -tn, tn
proj = np.zeros((4, 4))
proj[0, 0] = 2 * n / (r - l); proj[1, 1] = 2 * n / (t - b)
proj[0, 2] = (r + l) / (r - l); proj[1, 2] = (t + b) / (t - b)
proj[2, 2] = -(ff + n) / (ff - n); proj[2, 3] = -1
proj[3, 2] = -2 * ff * n / (ff - n)
pv = proj @ mv
boxC = np.array([0, 0.6, 0]); boxH = 0.7
L = np.array([-0.35, -1.0, -0.25]); L /= np.linalg.norm(L)   # matches t3main.cpp

def in_shadow(p):
    o = np.array([p[0], -1.0, p[2]]); d = -L
    tmin, tmax = -1e30, 1e30
    for a in range(3):
        lo, hi = boxC[a] - boxH, boxC[a] + boxH
        if abs(d[a]) < 1e-6:
            if o[a] < lo or o[a] > hi: return False
            continue
        t1, t2 = (lo - o[a]) / d[a], (hi - o[a]) / d[a]
        if t1 > t2: t1, t2 = t2, t1
        tmin, tmax = max(tmin, t1), min(tmax, t2)
        if tmin > tmax: return False
    return tmax > max(tmin, 0.0)

def shadow_unanimous(x, z, eps=0.15):
    """Samples within eps of a hard shadow boundary are excluded: projection
    rounding is +-1-2 px and the volume edge is a step function."""
    sts = {in_shadow(np.array([x + dx, 0, z + dz])) for dx in (-eps, 0, eps) for dz in (-eps, 0, eps)}
    return (True, sts.pop()) if len(sts) == 1 else (False, None)

def px_median(x_gl, y_gl):
    vals = [px(x_gl + dx, y_gl + dy) for dx in (-1, 0, 1) for dy in (-1, 0, 1)]
    m = np.median(np.array(vals), axis=0)
    return m

def ground_class(c):
    """lit ground (0,153,0), shadowed ground (~0,77,0), or 'other' (box,
    background, edge) which cannot be judged."""
    r, g, b = (int(v) for v in c)
    if r < 40 and g > 130 and b < 40: return 'lit'
    if r < 40 and 50 < g < 110 and b < 40: return 'shadow'
    return 'other'

# full-image check: every strip pixel -> inverse-project onto the ground plane
# y=-1 -> analytic shadow test -> compare with the rendered ground class.
inv = np.linalg.inv(pv)
match = mism = skipped = edge = 0
first_bad = []
for sy in range(kShY + 1, kShY + kShH - 1, 1):
    for sx in range(kShX + 1, kShX + kShW - 1, 1):
        got = arr[int(round((H - sy) * ph / H)), int(round(sx * pw / W))]
        cls = ground_class(got)
        if cls == 'other': skipped += 1; continue
        nx = (sx - kShX) / kShW * 2 - 1
        ny = (sy - kShY) / kShH * 2 - 1
        pn = inv @ np.array([nx, ny, -1.0, 1.0]); pf = inv @ np.array([nx, ny, 1.0, 1.0])
        pn, pf = pn[:3] / pn[3], pf[:3] / pf[3]
        d = pf - pn
        if abs(d[1]) < 1e-6: skipped += 1; continue
        tpar = (-1.0 - pn[1]) / d[1]
        if not (0 < tpar < 1): skipped += 1; continue
        p = pn + tpar * d
        okb, exp = shadow_unanimous(p[0], p[2], eps=0.08)
        if not okb: edge += 1; continue
        if (cls == 'shadow') == exp: match += 1
        else:
            mism += 1
            if len(first_bad) < 6: first_bad.append((int(sx), int(sy), round(float(p[0]), 2), round(float(p[2]), 2), bool(exp), cls))
tot = match + mism
print(f"shadow: {match}/{tot} ground pixels match analytic ({100.0*match/max(1,tot):.2f}%), mism={mism}, edge-band={edge}, non-ground={skipped}")
for b_ in first_bad: print("  mismatch sx,sy world(x,z) exp got:", b_)
if mism > 0.005 * max(1, tot):
    fails += 1; print("FAIL shadow")

print("T3 GATE:", "PASS" if fails == 0 else f"FAIL ({fails} checks)")
sys.exit(0 if fails == 0 else 1)
