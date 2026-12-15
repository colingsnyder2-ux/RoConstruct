# WebGPU translator T1 — minimal GL→WebGPU core + Ogre-pattern gate

Slice T1 of `../WEBGPU_TRANSLATOR_PLAN.md` (Option B). A small GL-subset
translator on Dawn (`--use-port=emdawnwebgpu`), reusing the spike's plumbing
(`webgpu-spike/README.md`): AllowSpontaneous futures + `wgpuInstanceProcessEvents`
pumping, chained WGSL/surface structs, `depthSlice=WGPU_DEPTH_SLICE_UNDEFINED`,
no `wgpuSurfacePresent` (implicit at submit under rAF).

Files: `glwgpu.h` / `glwgpu.cpp` (library), `main.cpp` (gate scene),
`shell.html`, `build.py`, `capture.cjs`, artifacts under `out/`.

## Build (one line, from repo root)

```powershell
$env:EMSDK = "$PWD/tools/emsdk"; $env:EM_CONFIG = "$PWD/tools/emsdk/.emscripten"
python tools/emsdk/upstream/emscripten/em++.py --use-port=emdawnwebgpu -O2 `
  --shell-file=rebuild/2008-06/wasm-client/webgpu-translator/shell.html `
  rebuild/2008-06/wasm-client/webgpu-translator/main.cpp `
  rebuild/2008-06/wasm-client/webgpu-translator/glwgpu.cpp `
  -o rebuild/2008-06/wasm-client/webgpu-translator/out/index.html
```

or `python rebuild/2008-06/wasm-client/webgpu-translator/build.py`.
Screenshot: `node rebuild/2008-06/wasm-client/webgpu-translator/capture.cjs`
(Playwright+Edge swiftshader, serves `out/` itself) → `out/t1.png`
(+ `t1_a.png`/`t1_b.png`, log in `out/capture.log`).

## Verified gate (2026-12-11)

- Build clean; `out/index.wasm` 110,559 B.
- **Validation errors: ZERO.** Uncaptured-error counter stays 0 over 631+
  frames; console carries only the benign `powerPreference ignored on
  Windows` warning (same as the spike). `glGetError()` returns 0 throughout.
  (One real trap hit and fixed during the gate: stencil load/store ops must
  stay Undefined on a depth-only attachment.)
- Pipeline cache: exactly **3 pipelines** created for the 3 scene states,
  then cached hits only (keys printed in the log). One bug found+fixed
  pre-gate: uninitialized blend enums made the cache key nondeterministic;
  and the normal matrix was transposed (front-face N·L 0.71→0.16), dimming
  the box — fixed and re-verified.
- Screenshot (`t1.png`, read back + pixel-sampled with PIL):
  - **Box lit/textured**: NPOT 96×80 procedural checker+stripes via VBO
    `glDrawElements`, per-face tints, faces at clearly different brightness
    (brightest front cream texel sampled (225,218,204) ≈ texel×~0.9;
    top/side faces darker), mipmapped (LINEAR_MIPMAP_LINEAR), culling +
    depth correct.
  - **Alpha quad**: client-array `glDrawArrays`, alpha-tested cutout holes
    (box texels visible through holes), semi-transparent texels blended —
    sampled blend pixel (8,137,134) = 0.55·teal + 0.45·clear colour exactly.
  - **Decal**: polygon-offset (`glPolygonOffset(-2,-2)`, REPLACE env) quad
    on the front face; sampled exact texel colours (255,220,40) /
    (255,30,30) / (30,255,60) with clean edges, no z-fight speckle.
  - `t1_a.png` ≠ `t1_b.png` (slow yaw) — rAF loop alive.

## API coverage vs the T1 list

Implemented (`glwgpu.h`): context init/`glwBeginFrame`/`glwEndFrame` (host
plumbing; lazy render-pass begin so `glClear` at frame start works, clear-only
frames too), canvas-resize→surface+depth reconfigure, `glViewport` (+`glScissor`
bonus), `glClearColor`/`glClear` (colour+depth), caps `DEPTH_TEST, CULL_FACE,
TEXTURE_2D` (per-unit), `LIGHTING, LIGHT0..7, NORMALIZE` (uniform branch;
`RESCALE_NORMAL` aliased), `BLEND, ALPHA_TEST` (fragment discard per compare
func), `POLYGON_OFFSET_FILL` (→ `depthBias`/`depthBiasSlopeScale`);
`glFrontFace/glCullFace` (FRONT_AND_BACK → logged, BACK fallback),
`glDepthFunc/glDepthMask`, `glBlendFunc[Separate]` (ZERO/ONE/SRC_COLOR/
ONE_MINUS_SRC_COLOR/SRC_ALPHA/ONE_MINUS_SRC_ALPHA/DST_*/SRC_ALPHA_SATURATE/
CONSTANT_*), `glBlendEquation[Separate]` (ADD/SUBTRACT/REVERSE_SUBTRACT/MIN/MAX),
`glAlphaFunc`, `glColorMask`, `glShadeModel` SMOOTH; matrix stacks
MODELVIEW/PROJECTION/TEXTURE (single texture stack — see below) with
Push/Pop/LoadIdentity/LoadMatrixf/MultMatrixf/Frustum/Ortho/Rotatef/
Translatef/Scalef, CPU-side, uploaded as uniforms (GL projection remapped
z∈[-1,1]→[0,1] on upload; normals via CPU inverse-transpose; light positions
transformed by modelview at `glLightfv` time, GL-style eye space); lighting
`glLightfv` POSITION/DIFFUSE/AMBIENT (+SPECULAR), `glMaterialfv`
AMBIENT/DIFFUSE/SPECULAR/SHININESS/EMISSION, `glLightModelfv` AMBIENT,
`glColor4f/fv` (current colour = primary when no colour array; when lighting,
vertex colour replaces material diffuse per FF, COLOR_MATERIAL deferred);
textures: Gen/Delete/Bind, **2 units** via `glActiveTexture`, TexImage2D/
TexSubImage2D (RGBA8 + RGB8→pad α=255, NPOT native, CPU shadow levels,
256 B row padding on upload), TexParameteri WRAP/MAG/MIN incl. mipmap filters,
`glGenerateMipmap`/`glGenMipmaps` (CPU box-filter chain, uploaded per level),
`GL_GENERATE_MIPMAP` flag, `glPixelStorei(UNPACK_ALIGNMENT)` honoured on
upload; buffers Gen/Bind(ARRAY/ELEMENT)/BufferData/SubData/Delete with CPU
shadows + orphan-on-rewrite; vertex arrays EnableClientState + Vertex/Normal/
Color/TexCoord pointers from client memory **and** VBO capture-at-pointer-call
(with strides — interleaved proven), DrawArrays/DrawElements (UBYTE indices
promoted to Uint16), QUADS via generated index buffer; ONE parameterized WGSL
generator (per-vertex lighting unrolled over enabled lights ≤8, texture-matrix
uv transform, texenv MODULATE/REPLACE/DECAL/ADD/BLEND-env for units 0–1,
alpha-test discard) + pipeline cache keyed by shader state + formats + blend/
depth/cull/offset + vertex-layout signature; `glGetError` minimal + status
callback on every unsupported call.

Explicitly skipped/deferred in T1 (all log via the status callback + set a GL
error; none silently pass):

| Item | T1 behaviour | Why / T2 home |
|---|---|---|
| `GL_FLAT` shade model | logged, falls back SMOOTH | needs flat-interpolation check in Dawn WGSL; T2 |
| Fog, TexGen, NV combiners, `COLOR_MATERIAL`, light attenuation/spot, two-sided lighting | `glEnable`/params log unsupported | T2 (fog/TexGen/combiners), attenuation is T2-cheap (uniforms exist) |
| Stencil (clear/test/write) | clear logs error; no stencil attachment | T3 (shadow volumes) |
| `GL_FRONT_AND_BACK` cull | logged, BACK used | can't express in one WebGPU pipeline; needs two-pass or T2 decision |
| Per-unit texture matrices | one TEXTURE stack feeds both units' uv | per-unit stacks = state copy; T2 |
| TexEnv full semantics | MODULATE/REPLACE exact; DECAL/ADD/BLEND approximations (documented in code) | T2 full GL equations + pixeldiff vs gl4es |
| Immediate mode (`glBegin/glVertex…`) | not implemented | Ogre hot path is VBO/client arrays; T2 if runtime needs it |
| Interleaved *client* arrays span-copied whole | supported actually (span upload) but wasteful; distinct-buffer attribs need equal stride | perf pass T2/T5 |
| `UNPACK_ROW_LENGTH`, non-UBYTE texel types, alpha/luminance formats | error | T2 when Ogre runtime proves need |
| `glDrawElements` with `GL_TRIANGLE_FAN`, `POLYGON_OFFSET_LINE/POINT` | error/logged | topology variants; T2 |
| Point-size/line-width, `glDepthRange` | not stored | points/lines variants; depth range via proj remap — T2 |
| Per-draw uniform/bind-group buffers (no ring/dynamic offsets) | correct, some allocation churn | perf pass T5 |
| Global `gl*` names (no namespace) | header warns: don't mix with real GL headers | rename pass at T5 integration |

Also: `glClear` after draws have begun in a frame takes effect next frame
(pass begins lazily at first draw — matches Ogre's clear-first pattern).

## T2 (done) — full FF semantics + oracle gate

Build: `python .../build.py t2` → `out2/`; capture:
`node capture.cjs 18767 12000 t2` → `out2/t2.png` + `canvas_t2.png`;
oracle: `node oracle.cjs` → `out2/oracle.png`; probes:
`python probe_t2.py --write-json` → `out2/probe_results.json`.
T1 gate re-run after all T2 changes: 0 uncaptured errors, 3 pipelines, same image.

**Surface format (checked first):** `caps.formats[0]` was enum **27 =
BGRA8Unorm (non-sRGB)** all along (the T0 spike README mislabels 27 as sRGB;
sRGB is 28). Selection is now explicit-prefer `BGRA8Unorm` + logged. No
mid-tone shift vs the WebGL1 oracle (see table: interiors match to 0 LSB).

Implemented in T2: TexEnv **exact** GL equations for MODULATE/REPLACE/DECAL/
BLEND/ADD (the T1 DECAL/ADD/BLEND approximations replaced), **GL_COMBINE**
(COMBINE_RGB/ALPHA: REPLACE/MODULATE/ADD/ADD_SIGNED/INTERPOLATE/SUBTRACT/
DOT3_RGB/DOT3_RGBA; SOURCE0-2/OPERAND0-2; RGB/ALPHA SCALE+BIAS) on **4 units**
with **per-unit texture stacks**; TexGen (EYE/OBJECT_LINEAR planes, SPHERE_MAP,
NORMAL_MAP, REFLECTION_MAP; projective divide on Q) with per-unit
`GL_TEXTURE_GEN_*` enables; Fog (LINEAR exact, EXP/EXP2 via uniform branch,
fog color/alpha mixed after texenv, before alpha test); **COLOR_MATERIAL**
(AMBIENT/DIFFUSE/SPECULAR/EMISSION/AMBIENT_AND_DIFFUSE tracked → current color);
light attenuation (KC/KL/KQ) + spot (direction/cutoff/exponent, eye-space);
**GL_FLAT** via fragment derivative face normal (`cross(dpdy,dpdx)` in
y-down framebuffer coords, `front_facing` flip) with per-fragment lighting;
`glDrawRangeElements` (range validated, hint-only semantics).
Uniform block grew to 3072 B (texGen planes ×64 vec4 included).

**NV combiners — important correction:** Ogre 1.4.5 GL RS does **not** emit
NV register combiners in its fragment-blend path. `_setTextureBlendMode`
(`OgreGLRenderSystem.cpp:1959-2178`) uses GL_COMBINE TexEnv (e.g.
LBX_MODULATE_X2 → COMBINE_RGB=MODULATE, SOURCE0=TEXTURE, SOURCE1=PREVIOUS,
OPERAND*=SRC_COLOR, RGB_SCALE=2, lines 2143–2175). NV combiners appear only in
the nvparse shader path (`OgreGLGpuNvparseProgram.cpp`, `src/nvparse/*`). T2
therefore implements GL_COMBINE fully (gate region f = the exact Ogre
LBX_MODULATE_X2 config) **plus** an NV API subset: Input/Output/Final/
StageParameter/Parameterfv stored + generated for stage AB-product
(A×B, discard-aware final A×B, input mapping/bias/scale incl. BY_X). Deferred
with log+error at call time: CD output/dot/mux, AB dot, D–G inputs/E×F,
SECONDARY_COLOR, `GL_PRIMITIVE_RESTART_NV` (strip restart needs index
splitting). Region i gates the supported NV subset (TEX0×PRIMARY → SPARE0 →
final), analytic + oracle exact.

### Oracle gate results (WebGPU vs WebGL1 FF-emulation oracle; highp confirmed)

Per-region diff over eroded rects; "interior" excludes ±2 px bands around
checker cell boundaries (filtering edges, coordinates listed):

| Region | Feature | max diff (all) | %>1 | Interior max (excl. boundary bands) | Verdict |
|---|---|---|---|---|---|
| a | 2-unit MODULATE + tex-matrix | 99 | 19.9% | **0** | PASS (diffs only at cell edges, e.g. (48,44)) |
| b | DECAL | 1 | 0% | — | PASS |
| c | BLEND env | 1 | 0% | — | PASS |
| f | Ogre COMBINE_X2 | 138 | 19.9% | **0** | PASS (edge bands only, e.g. (628,204)) |
| i | NV subset | 1 | 0% | 1 | PASS |
| j | ADD | 1 | 0% | — | PASS |
| k | COMBINE INTERPOLATE | 0 | 0% | — | PASS |
| l | COMBINE DOT3_RGB | 0 | 0% | — | PASS |

Analytic probes (independent float64 GL equations, `probe_t2.py`): 24 probes,
**21 ≤1 LSB, 22 ≤2**; remaining: a tex(8,8) diff 2, f cream diff 4 (probe
point 0.07 texel off-center + prev quantization), i cream diff 13 (probe pixel
rounded 0.3px off texel center at a cell-edge texel → ~6% neighbour blend,
6%×196≈12 ✓ explained). Fog (e), spot pool (g, per-vertex nodes exact),
COLOR_MATERIAL (h: front/top/left faces diff ≤1 with raw inverse-transpose
normal semantics), TexGen+FLAT (d: faceted checker, 224 distinct facet
values) all analytic-pass. Two generator bugs found by the gate and fixed:
FLAT derivative-normal sign in y-down framebuffer, and `pow(0, shininess=0)`
NaN poisoning specular (now `select(0, pow, ndh>0)`).

**Pipelines: 12 created** for the 12 gate states, then all cache hits (zero
recreations over 600+ frames) — no variant explosion on this state set.
Shader-key now includes combine configs, texgen codes, fog/flat/CM/NV
fingerprints.

### Remaining gaps (honest list)

- NV combiners: subset only (above). If runtime profiling shows nvparse
  programs in use, that's a T4-style program-translation problem, not FF state.
- TexEnv COMBINE `GL_DOT3_RGBA` alpha and ADD_SIGNED alpha paths implemented
  but not probe-gated (RGB DOT3 gated; alpha unchecked in screenshots).
- Fog EXP/EXP2 implemented via uniform branch but gate-probed only LINEAR.
- SPHERE_MAP/NORMAL_MAP/REFLECTION_MAP formulas implemented (Mesa-style);
  gate uses EYE_LINEAR only — sphere/reflection need their own probes.
- `glDrawRangeElements` doesn't clamp-draw validation beyond start≤end.
- Point sprites (`GL_POINT_SPRITE`/`COORD_REPLACE`), two-sided lighting,
  `GL_LIGHT_MODEL_LOCAL_VIEWER` still log unsupported.
- Per-draw uniform/bind-group allocation (no ring buffer) — perf work T5.

## T3 (done) — framebuffers, stencil, readback

Build: `python .../build.py t3` → `out3/` (adds `-sASYNCIFY
-DGLW_READBACK_YIELD=1`); capture: `node capture.cjs 18790 25000 t3`;
gate: `python analyze_t3.py` (canvas screenshot analysis).

Implemented: FBO objects (`glGenFramebuffers/glBindFramebuffer` with separate
READ/DRAW bindings, `glFramebufferTexture2D` COLOR_ATTACHMENT0 / DEPTH[_STENCIL],
`glGenRenderbuffers/glRenderbufferStorage` RGBA8/DEPTH_COMPONENT16-24/DEPTH24_STENCIL8/
STENCIL_INDEX8, `glFramebufferRenderbuffer`, real `glCheckFramebufferStatus`,
same-size `glBlitFramebuffer` colour copy, `glCopyTexSubImage2D` from an FBO
source); stencil state (`glStencilFunc[Separate]`, `glStencilOp[Separate]`,
`glStencilMask[Separate]`, `glClearStencil`, STENCIL_TEST → pipeline
front/back stencil incl. INCR/DECR clamp vs INCR_WRAP/DECR_WRAP mapping,
dynamic stencil reference set per pass); `glReadPixels` (RGBA/UNSIGNED_BYTE,
GL bottom-left origin, BGRA→RGBA for the surface, PACK_ALIGNMENT).

Engine findings fixed while gating:
- **glViewport/glScissor are dynamic state**: they must be applied to the
  ACTIVE render pass, not only at pass begin (all later draws in a frame were
  clipped to the first viewport).
- **glClear applies to the framebuffer bound at call time**: the pass is now
  opened eagerly at clear, so a later target switch cannot steal the clear
  (previously a big FBO's depth stayed 0 and every depth-tested draw failed).
- **Pipeline target format**: FBO colour is RGBA8Unorm while the surface is
  BGRA8Unorm, so the colour-target format is part of the pipeline key.
- Depth attachment is depth24plus-stencil8 everywhere (same 24-bit depth
  precision as T1's Depth24Plus).
- The swap-chain texture must not be acquired until the frame's single
  surface pass: a mid-frame submit (readback) can recycle it. Surface
  acquisition is lazy now.

### Gate results (out3/canvas_t3.png, all assertions in analyze_t3.py)

| Check | Result |
|---|---|
| FBO round-trip (box → FBO → 1:1 NEAREST display vs direct draw) | **maxdiff 0**, 0% pixels >1 |
| Known-colour readback (0.2,0.4,0.6) | exact **(51,102,153)** |
| Stencil shadow volume vs analytic ray/box test (full-image, every ground pixel) | **50816/51020 = 99.60%**, mismatches only on the 1-px shadow boundary row |

### Known platform defect: in-browser glReadPixels

`copyTextureToBuffer` under emdawnwebgpu transfers only the FIRST texel of each
row (verified with a 16x16 read, a 64x64 read, a solid 380x20 region and an
uploaded (never-rendered) texture; reproduced on both SwiftShader and the real
GPU; buffer rows are at the requested stride with only 4 bytes written).
`wgpuBufferMapAsync` also only resolves if the wasm yields to the event loop,
hence `-sASYNCIFY` + `emscripten_sleep(0)` in the wait loop for the t3 build.
The translator's readback code is correct against the spec; the gate therefore
verifies rendering via the canvas screenshot. Revisit when the Dawn port is
updated.

## T3+ delta + updated effort (incl. Thrillville benchmark site)

T3 (FBOs + stencil shadow volumes) next per plan; unchanged ≈2–3 wks.
Per the plan note, **Thrillville** (`games/2007/2007L_-_Thrillville_park_(theme_park!)_V3.99-8.rbxl`,
28.6 MB) is now the designated perf site: the T5 gate (same camera path,
real GPU, median + 1%-low frame time, pipeline-creation counts, WebGPU vs
WebGL1) and the large-scene pixeldiff run there. T2's oracle results suggest
the FF core will be exact on interiors; the open T5 risks are (1) pipeline
count/cache behaviour on real Ogre material sets at Thrillville scale,
(2) per-draw allocation churn, (3) implicit-LOD divergence at grazing angles
(WebGPU vs WebGL1 derivative-based mip choice can differ by a mip level on
some slopes — watch in the large-scene pixeldiff, classify by region).
Full Option B remains 2–3 person-months; T5 estimate unchanged pending the
Thrillville measurement.
