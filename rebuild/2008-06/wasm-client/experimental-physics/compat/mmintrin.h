#pragma once
// BROWSER DEVIATION: 2016 SIMD includes this x86 MMX header but the SIMD
// implementation does not use MMX. Emscripten provides SSE compatibility
// headers, not a usable MMX header; keep this shim limited to the probe.
