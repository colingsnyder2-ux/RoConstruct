# GL2GPU experiment (third-party WebGL→WebGPU translator) — findings

GL2GPU (github.com/yudshj/GL2GPU, WWW'25 paper, Peking University) is a JS-runtime
WebGL→WebGPU translator. We vendored `gl2gpu.js` (140 KB) + `shaders_info.json`
(156 KB) and wired a **Render mode** toggle in Settings > Shaders
(`rc2008.settings.renderMode`: `webgl` | `gl2gpu`). In `gl2gpu` mode the page
boot calls `GL2GPU.gl2gpuGetContext(canvas, 'shaders_info.json', ['webgl', attrs],
[1048576, 0])` and routes the engine's `canvas.getContext('webgl')` to the
returned proxy.

## Result (2026-12-11): does not drop in

- The proxy installs and the shimmed context is returned to Emscripten
  (`[gl2gpu] getContext("webgl") -> proxy` in the engine log).
- Ogre initialises, then fails: `WebGL context creation failed in
  BrowserWindow::create` (BrowserGL4ESSupport.cpp). Emscripten's
  `GL.registerContext` never reaches the proxy (no proxy method calls observed
  during registration), and this engine build does not contain the
  `preinitializedWebGLContext` module option (the string is absent from
  `roconstruct2008.js`), so the normal `getContext` path cannot be bypassed.
- Needed shims we added on the proxy: `WEBGL_debug_renderer_info` (gl4es
  requires it; GL2GPU returns `undefined` for unknown extensions where the
  spec says `null`), and WebGL1 version strings (GL2GPU reports WebGL 2.0 from
  its hidden context; gl4es is a WebGL1 client).
- GL2GPU is built around WebGL2 semantics and a per-shader GLSL→WGSL pipeline
  (`shaders_info.json` keyed by exact GLSL source). gl4es generates its shaders
  at runtime, so the shader map would miss them anyway unless GL2GPU's
  translation is generalized.

## Conclusion

Not usable as a drop-in for this engine without adapting GL2GPU itself.
Remaining value: architecture reference (state emulation, two-level cache,
uniform batching, render-bundle trie) for our own translator
(`webgpu-translator/`), and the settings toggle stays as an experiment hook
(graceful fallback to WebGL when init fails).
