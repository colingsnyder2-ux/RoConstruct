# GL→WebGPU translator plan (Option B) — conversion slices

Goal: fully convert the engine renderer from WebGL1 (Ogre GL + gl4es) to
WebGPU (Dawn via `--use-port=emdawnwebgpu`, emcc 7.0.0), slice by slice —
**acceptance bar: 1:1 pixel-perfect vs the reference (current WebGL1/gl4es)
renderer**, every slice gated by numeric pixeldiff (max abs diff in LSB,
% pixels >1), not just screenshots. Known trap: WebGPU preferred surface
format is sRGB (`BGRA8UnormSrgb`) while WebGL1 drawing buffers are
non-sRGB — the translator must request the non-sRGB unorm format or every
mid-tone shifts. Precision/filtering divergences must be measured and
attributed (shader precision, implicit-LOD rounding), never hand-waved.

## Measured GL surface (Ogre 1.4.5 GL RS, static scan)

220 distinct `gl*` entry points; 1,615 categorized call sites:

| Category | Sites | Notes |
|---|---|---|
| programs (GLSL/CG paths) | 398 | mostly unused code paths; verify at runtime |
| vertex arrays / draw / lights | 374 | the hot path |
| texture env/gen/combiner | 331 | fixed-function core (`glTexEnvi` ×175) |
| enable/disable/state | 151 | |
| texture bind/image | 120 | |
| buffers (VBO) | 90 | OgreMain uploads via shared shadow buffers |
| FBO | 58 | render targets, shadow maps |
| matrix/transform | 47 | |
| queries/errors | 46 | |

gl4es upstream is the existence proof + architecture reference (73k lines);
our translator targets only the subset above, WGSL instead of GLSL ES.

## Slices

- **T0 Spike (DONE 2026-12-11):** standalone Dawn app in `webgpu-spike/` —
  textured, lit box via WGSL fixed-function-style shader, depth, texture
  upload, screenshot-verified in Edge (`webgpu-spike/out/spike_a.png`).
  Proved toolchain + pipeline basics; Dawn traps documented in its README.
- **T1 Translator core (DONE 2026-12-11):** `webgpu-translator/glwgpu.{h,cpp}`
  (66 KB) — full T1 scope: state caps (depth/cull/blend w/ separate funcs,
  alpha-test discard, color mask, polygon-offset→depthBias), CPU matrix
  stacks, 8-light unrolled per-vertex lighting + materials, 2 texture units,
  NPOT textures w/ CPU mips, VBOs w/ shadow copies, client+VBO vertex arrays,
  parameterized WGSL generator + pipeline cache (3 pipelines created).
  Gate PASSED: Ogre-pattern scene screenshot + pixel sampling (blend math
  exact (8,137,134), decal texels exact), **zero** Dawn validation errors
  over 631+ frames (`webgpu-translator/out/t1_a.png`, `capture.log`).
- **T2 Fixed-function semantics (DONE 2026-12-11):** full TexEnv (units 0–3,
  DECAL/ADD/BLEND exact), per-unit stacks, TexGen, fog (LINEAR/EXP/EXP2),
  COLOR_MATERIAL, attenuation/spot, GL_FLAT. Key finding: Ogre 1.4.5 GL RS
  emits **GL_COMBINE TexEnv**, not NV combiners (NV only in nvparse path) —
  implemented GL_COMBINE fully + NV subset; gate region f = Ogre's exact
  LBX_MODULATE_X2 config. Surface format verified **non-sRGB** (enum 27 =
  BGRA8Unorm; spike README had mislabeled it). Oracle gate (WebGL1 FF
  emulation): interiors **0 LSB** for MODULATE/COMBINE_X2 regions (diffs only
  in ±2px texel-edge bands), DECAL/BLEND/NV/ADD ≤1 LSB, INTERPOLATE/DOT3 = 0;
  12 pipelines created then cached; zero validation errors; T1 regression clean.
- **T3 Render targets + stencil (DONE 2026-12-11):** FBO objects with real
  completeness checks, renderbuffers, blit, glCopyTexSubImage2D, stencil
  state mapped to WebGPU pipelines (front/back, clamp vs wrap ops), glReadPixels.
  Gate: FBO round-trip **0 LSB**, solid readback exact, stencil shadow volume
  **99.60%** full-image match vs analytic (remaining: 1-px boundary row).
  Three engine bugs found+fixed: viewport/scissor are dynamic pass state;
  glClear must bind to the framebuffer at call time; surface texture must be
  acquired lazily. Known platform defect: emdawnwebgpu copies 1 texel/row on
  buffer readback (documented in webgpu-translator/README.md). Depth-texture
  sampling in WGSL still deferred (renderable depth textures work).
- **T4 Programs (only if runtime proves needed):** log `glUseProgram`
  hits; if 2008 materials never bind custom programs, skip. If hit,
  GLSL ES→WGSL via tint/spirv-cross in the build, not at runtime.
- **T5 Integration:** alternate backend behind a build flag in the
  BrowserGL4ESSupport layer (`BrowserOgreRenderer.cpp`), keep WebGL1
  fallback, resize/context-loss handling, perf pass (pipeline cache,
  deferred uploads like the buffer-orphan fix). **Performance gate site:
  Thrillville** (`games/2007/2007L_-_Thrillville_park_(theme_park!)_V3.99-8.rbxl`,
  28.6 MB stress place) — same camera path, real GPU (not SwiftShader):
  median + 1%-low frame time and pipeline-creation counts, WebGPU vs
  WebGL1 builds side by side; also serves as the large-scene pixeldiff site.

## Rules per slice

- Screenshot/pixeldiff evidence before advancing; no silent divergence.
- Keep `build_gl4es_ogre.py` behavior as the reference oracle.
- WebGPU unavailable → WebGL1 fallback stays until parity is proven.
