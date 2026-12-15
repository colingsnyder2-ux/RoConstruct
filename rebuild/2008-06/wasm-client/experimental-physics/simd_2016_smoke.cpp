// Compile the unmodified 2016 SIMD headers with Emscripten's SSE compatibility
// layer. This is only a portability probe, not a 2016 physics implementation.
#include <cassert>
#include <cmath>
#include <cstdio>
#include "simd/simd.h"

int main() {
    using namespace RBX::simd;
    float input[4] = {1.0f, 2.0f, -3.0f, 4.0f};
    float output[4] = {};
    const v4f a = loadUnaligned(input);
    const v4f b = splat(2.0f);
    storeUnaligned(output, a * b);
    for (int i = 0; i < 4; ++i) if (std::fabs(output[i] - 2.0f * input[i]) > 0.0001f) return 1;
    std::puts("2016 SIMD SSE operations ran on WebAssembly SIMD");
    return 0;
}
