# WebGPU renderer audit (2026-12-11)

Question: convert the game renderer to WebGPU — either (A) write an Ogre
WebGPU RenderSystem, or (B) a gl4es-style GL→WebGPU translator on Dawn.
This audit measures the actual surface we'd have to cover.

## Current stack (measured)

- Engine renderer: **Ogre 1.4.5 GL RenderSystem, compiled unmodified**
  (`tools/libs/ogre-1.4.5/ogrenew/RenderSystems/GL`), desktop GL supplied by
  **gl4es** (ptitSeb/gl4es @ 8b1a3da) on a **WebGL1** context
  (`BrowserGL4ESSupport.cpp:49`, `majorVersion = 1`, GLES2 backend).
  Build/patch driver: `build_gl4es_ogre.py` (442 lines; `GL4ES_FIXES`
  ~258 lines across buffers/enable/gles/texture-FBO: D3D9 depth-bias
  semantics, polygon-offset-point shadowing, buffer-orphan perf).
- Static scan of Ogre GL RS sources: **220 distinct `gl*` entry points**.
  Fixed-function dominates: `glTexEnvi` 175 sites, NV register combiners
  (`glCombinerInputNV` 48, `glCombinerOutputNV` 27, `glFinalCombinerInputNV`
  14), `glTexGeni`, `glMatrixMode`, fixed lights. FBO ext used (5 gen sites),
  stencil mentioned 75× (shadow volumes). Real GLSL program path is tiny
  (5 `glCreateShader` sites) and 2008 Roblox materials ride the
  fixed-function/combiner semantics, not custom shaders.
- gl4es upstream: 73,170 lines / 161 files implementing desktop GL 1.5/2.1
  fixed-function on GLES2 — including the fixed-function→shader generation
  that is the hard core of any translator.

## Toolchain (measured)

- emcc **7.0.0**: `-sUSE_WEBGPU` is **removed** ("No longer supported;
  replaced by `--use-port=emdawnwebgpu`"). The port downloads Dawn
  (`emdawnwebgpu_pkg-v20260423`) on demand, exposes a **newer, incompatible
  `webgpu.h`**, and requires C++ linking. Probe with
  `em++.py --use-port=emdawnwebgpu` compiles+links (85 KB wasm). So Dawn is
  available; no vendoring needed.

## Option A — Ogre WebGPU RenderSystem

Implement the Ogre 1.4.5 `RenderSystem`/`RenderWindow`/hardware-buffer/
texture surface used by the 2008 client directly on wgpu, generating WGSL
for Ogre's state semantics (fixed-function texture blending, NV combiner
 equivalents, TexGen, lights, stencil shadow volumes, FBO render targets).

- Pro: no GL state machine to emulate; semantics scoped to what Ogre asks.
- Con: Ogre's RS interface is large (~150 virtuals; the used subset maybe
  60%); every material-state combination becomes WGSL generation +
  pipeline caching (WebGPU pipeline creation is ~ms — cache is essential).
- Estimate: **2–4 person-months** to visual parity incl. shadows/particles.

## Option B — GL→WebGPU translator (gl4es retarget)

Fork gl4es' structure/state tracking; replace GLES2 emission with wgpu
calls and retarget its fixed-function shader generator from GLSL ES to WGSL.

- Pro: reuses the architecture that already produces correct 2008 output;
  all accumulated WebGL1 workarounds have a known home.
- Con: gl4es' immediate-mode emulation + program generation must be
  re-derived against WebGPU's explicit, validated model (usage flags,
  alignment, capture-at-draw state). GL4ES_FIXES behaviors (orphaning,
  bias scaling) translate conceptually but not mechanically.
- Estimate: **2–3 person-months** for the used subset (maybe 15–25k lines
  new/changed of gl4es' 73k), dominated by shader-gen + validation debugging.

## Shared risks

- Shader-per-state explosion: fixed-function state space → WGSL variants;
  pipeline/program cache quality decides frame hitches.
- WebGPU strict validation will surface latent Ogre/gl4es state bugs that
  WebGL1 silently tolerated.
- Wins vs today: NPOT textures native (kills `LIBGL_NPOT` hack), no
  WebGL1-era limits, compute available for postfx. Perf gain for this
  content is uncertain — current WebGL1 path is already tuned.
- Browser coverage: WebGPU (Chrome/Edge/Firefox/Safari recent) still needs
  a WebGL fallback path maintained.

## Recommendation

Neither option is a quick win. If pursued: **time-boxed spike (1–2 weeks)**
on Option B — a minimal translator slice drawing one textured, lit,
fixed-function triangle + one FBO/stencil pass through Dawn, measuring
pipeline-cache and validation pain. Gate the full effort on that evidence.
Option A only if the spike shows gl4es' architecture fights WebGPU harder
than a clean Ogre-scoped RS would.
