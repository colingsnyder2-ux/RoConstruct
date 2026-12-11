// =============================================================================
// AutoRecover_00678d70.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/AutoRecover_00678d70.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: this is std::sort_heap<float*>(first, last).
// INFERRED: fn_00678780 is _Adjust_heap(first, hole, count, value). Only four dwords are
#include <intrin.h>

extern "C" int fn_00678780(float* first, int hole, int count, float value);

extern "C" void __fastcall fn_00678d70(void* self, int unusedEdx)
{
    float** args = (float**)_AddressOfReturnAddress() + 1;
    float* first = args[0];
    float* last = args[1];

    while ((last - first) > 1)
    {
        --last;
        float value = *last;
        *last = *first;
        fn_00678780(first, 0, (int)(last - first), value);
    }
}
