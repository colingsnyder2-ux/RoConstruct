# WebGPU spike (slice 1) — Dawn textured lit box

Standalone Dawn/WebGPU (emdawnwebgpu) wasm app proving the plumbing for a
gl4es-style GL→WebGPU translator (Option B in `../WEBGPU_AUDIT.md`):
instance/adapter/device with error callbacks, canvas surface with preferred
format, resize handling, a WGSL shader *generated to mimic fixed-function
state* (`GL_MODULATE` texture × per-vertex color × per-vertex directional
diffuse+ambient lighting), depth buffer, procedural checker/stripe texture
via `queue.writeTexture`, slow orbit animation, rAF loop.

## Build (one line, from repo root)

```powershell
$env:EMSDK = "$PWD/tools/emsdk"; $env:EM_CONFIG = "$PWD/tools/emsdk/.emscripten"
python tools/emsdk/upstream/emscripten/em++.py --use-port=emdawnwebgpu -O2 `
  --shell-file=rebuild/2008-06/wasm-client/webgpu-spike/shell.html `
  rebuild/2008-06/wasm-client/webgpu-spike/main.cpp `
  -o rebuild/2008-06/wasm-client/webgpu-spike/out/index.html
```

or simply `python rebuild/2008-06/wasm-client/webgpu-spike/build.py`
(same command; deliberately does NOT override `EM_CACHE`, so the already
fetched port under `tools/emsdk/upstream/emscripten/cache/ports/` is reused).

Verified artifacts (2026-12-11): `out/index.html` 569 B, `out/index.js`
59,356 B, `out/index.wasm` 59,896 B. Serve `out/` with any static server
(`python -m http.server 8765 --directory .../webgpu-spike/out`).

## Screenshot verification

`node capture.cjs [port] [waitMs]` — serves `out/` itself, launches Edge
headless via Playwright (`--enable-unsafe-webgpu --use-vulkan=swiftshader`
etc.), waits for `#status` ready, saves `out/spike.png` (plus `spike_a.png`
at ready, `spike_b.png` +2.5 s, as animation evidence).

What `spike.png`/`spike_a.png` show (read back and inspected): a rotating
box on a dark-navy clear — procedural cream/orange checker + red stripes
sampled correctly, different per-face tints, faces at clearly different
brightness (per-vertex diffuse from one directional light, ambient floor on
unlit faces), depth ordering correct, back-face culling correct. Console:
clean except one benign warning (`powerPreference ignored on Windows`).

## Dawn API surprises vs classic webgpu.h (all hit or verified in this header)

Header read: `tools/emsdk/upstream/emscripten/cache/ports/emdawnwebgpu/emdawnwebgpu_pkg/webgpu/include/webgpu/webgpu.h`

1. `-sUSE_WEBGPU` is gone; `--use-port=emdawnwebgpu` + link with `em++.py` (C++).
2. No `wgpuSurfaceGetPreferredFormat` → `wgpuSurfaceGetCapabilities(surface, adapter, &caps)`, use `caps.formats[0]` (got enum 27 = BGRA8UnormSrgb, 3 formats offered), then `wgpuSurfaceCapabilitiesFreeMembers`.
3. No `wgpuDeviceSetUncapturedErrorCallback` → `WGPUDeviceDescriptor.uncapturedErrorCallbackInfo` / `deviceLostCallbackInfo` (with `mode`).
4. Async is future-based: requests return `WGPUFuture`, callbacks are `*_CallbackInfo{mode, callback(status, object, message:WGPUStringView, userdata1, userdata2)}`. Modes: `WaitAnyOnly` / `AllowProcessEvents` / `AllowSpontaneous`. We use `AllowSpontaneous` + `wgpuInstanceProcessEvents()` pumped in the rAF loop — no blocking `wgpuInstanceWaitAny` needed on web.
5. Shader source is a chained struct: `WGPUShaderSourceWGSL{chain{sType=WGPUSType_ShaderSourceWGSL}, code}` linked via `descriptor.nextInChain`.
6. Canvas surface: chained `WGPUEmscriptenSurfaceSourceCanvasHTMLSelector` (sType `0x40000`) with selector `"#canvas"`.
7. **`wgpuSurfacePresent()` aborts on web** ("unsupported (use requestAnimationFrame via html5.h instead)") — present is implicit at `queue.submit` when driven from `emscripten_set_main_loop`. Do not call it.
8. `WGPURenderPassColorAttachment.depthSlice` must be `WGPU_DEPTH_SLICE_UNDEFINED` (`UINT32_MAX`) for 2D attachments; `0` is a validation error that invalidates the whole command buffer (diagnosed via the uncaptured-error callback — diagnostics quality is good).
9. Unified `WGPUBindGroupEntry{buffer, sampler, textureView, offset, size}` (all fields coexist).
10. `WGPUStringView{data, WGPU_STRLEN}` sentinel works for labels/code.
11. `writeTexture` row alignment: our 64×RGBA row = 256 B sits exactly at the limit — real textures need 256 B row padding logic.

## Frame loop / resize

`emscripten_set_main_loop(frame, 0, 1)` (0 = rAF). Each frame:
`wgpuInstanceProcessEvents` → canvas size via `EM_JS` (client size × DPR,
clamped ≤2; writes back `canvas.width/height`) → if changed, re-`wgpuSurfaceConfigure`
+ recreate depth texture → `wgpuSurfaceGetCurrentTexture` (status
`Outdated`/`Lost` → reconfigure) → encode, submit. No present call (above).

## Next slice (Option B): draw one Ogre material through a GL→WebGPU translator

First ~15 GL entry points the translator must implement for one textured,
lit, fixed-function Ogre material draw:

1. `glViewport` → surface/pass viewport (canvas resize).
2. `glClearColor`/`glClear` (color+depth[+stencil]) → render-pass clear values.
3. `glEnable/glDisable` (DEPTH_TEST, CULL_FACE, BLEND, TEXTURE_2D, LIGHTING) → pipeline-state bits in the cache key.
4. `glMatrixMode/glLoadIdentity/glLoadMatrixf/glMultMatrixf/glPushMatrix/glPopMatrix` (MODELVIEW+PROJECTION stacks) → per-draw uniforms (MVP + model for eye-space lighting).
5. `glColor4f` (current color state) → uniform/vertex constant.
6. `glLightfv` (position direction, ambient/diffuse/specular) + `glMaterialfv` (ambient/diffuse/specular/shininess/emissive) → uniform light/material block.
7. `glTexEnvf/glTexEnvi` (MODULATE first; then REPLACE/DECAL/BLEND/ADD, NV combiners later) → fragment WGSL generation.
8. `glTexGen*` (S/T/R/Q + plane) → vertex-shader texcoord generation.
9. `glTexImage2D/glTexSubImage2D/glTexParameteri` → `wgpu` texture (NPOT native — kills the `LIBGL_NPOT` hack) + sampler; note usage flags are immutable at creation and 256 B row alignment.
10. `glGenBuffers/glBindBuffer/glBufferData/glBufferSubData/glDeleteBuffers` (ARRAY/ELEMENT) → `wgpu` buffers; gl4es orphan-on-rewrite → new buffer/ring.
11. `glEnableClientState` + `glVertexPointer/glNormalPointer/glTexCoordPointer/glColorPointer/glDrawArrays/glDrawElements` → vertex-buffer layout signature (attributes/strides) + draw; client arrays uploaded per-draw.
12. `glActiveTextureUnit/glBindTexture/glEnable(GL_TEXTURE_2D)` per unit → bind-group entries (one layout per unit-count, cached).
13. `glDepthMask/glDepthFunc` → `depthStencil` state; `glDepthRange` has no direct equivalent (matrix z-remap / depthBias).
14. `glPolygonOffset` → `depthBias/depthBiasSlopeScale` (the GL4ES_FIXES D3D9-bias semantics map here); `glPolygonMode` FILL only (LINE/POINT need topology variants).
15. `glBlendFunc/glBlendEquation` + `glAlphaFunc` (ALPHA_TEST) → blend state / `discard` in generated fragment.

Immediate mode (`glBegin/glVertex/glNormal/glTexCoord/glEnd`) and FBOs
(render targets, stencil shadow volumes) are slice 2 — Ogre's hot path is
the VBO/client-array path above.

### FF state → WGSL generation + pipeline cache (design)

- **State struct** (hashable): per-unit {enabled, env mode, sampler-filter bucket}, lighting {on, light count}, texgen modes, alpha-test on/off, fog. This struct is the program/pipeline cache key.
- **Generated vertex WGSL**: texcoord = texgen plane / texture-matrix transform; normal matrix; per-vertex lighting loop unrolled over lights (ambient+diffuse+specular like this spike's `vsMain`); fog factor varying.
- **Generated fragment WGSL**: per unit `tex = textureSample(...)`, apply env equation (`MODULATE: acc *= tex`, `REPLACE: acc = tex`, `DECAL: mix(prev, tex, tex.a)`, `BLEND: mix(prev, envColor, tex.rgb)`, `ADD`, NV combiner expression trees later), alpha-test `if (acc.a < ref) discard`, fog mix. Order must match GL: texenv consumes the per-vertex lit primary color (verify pixel-for-pixel against the current WebGL1/gl4es screenshot, incl. the GL4ES_FIXES bias cases).
- **Uniform block**: MVP, model (normal transform), lights[≤8] params, material, fog, per-unit tex matrices + env colors, current color. One canonical bind-group layout per texture-unit count (1..4 cached).
- **Pipeline cache key**: generated-WGSL hash + surface format + depth format + blend/depth/cull state + vertex-layout signature. Expected pain (per audit): state-space explosion — cache hit-rate on real Ogre material sets is the thing to measure in slice 1.
- **Validation debugging**: WebGPU will surface latent Ogre/gl4es state bugs WebGL1 tolerated; uncaptured-error callback (as used here) + error scopes are the main tool. Budget accordingly.

### Updated effort estimate

This spike (hardcoded one-state pipeline: device/surface/shader/buffers/
texture/loop/screenshot) took one session and hit only two real API traps —
Dawn-on-web plumbing is **not** the hard part. The parameterized
generator + cache + Ogre draw path is where the weeks are: state struct &
cache ~1 wk, MODULATE+1-light shader-gen ~1 wk, buffer/client-array path
~1–2 wks, pixel-match validation vs gl4es/WebGL1 ~1 wk → **≈4–5 weeks
for the draw-one-Ogre-material slice** (incl. the audit's 1–2 wk spike
allowance, now partially spent). FBO/stencil slice similar again. Full
Option B stays at the audit's 2–3 person-months; the spike de-risks the
toolchain, not the shader-generation core.
