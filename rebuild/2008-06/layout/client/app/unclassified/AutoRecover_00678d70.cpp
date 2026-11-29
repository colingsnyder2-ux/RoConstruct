// =============================================================================
// AutoRecover_00678d70.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00678d70.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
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
