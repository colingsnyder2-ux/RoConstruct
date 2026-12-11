// =============================================================================
// AutoRecover_004e72e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e72e0.cpp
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

#include <typeinfo>

// INFERRED: this is a boost::function functor manager for an 8-byte functor stored in-place.
// The functor type's typeinfo is at 0x941a90 in the original.
struct Fn004e72e0Functor {
    int a;
    int b;
};

// INFERRED: op 0 = clone, 1 = destroy (nothing to do), 2 = check type, 3 = get type
extern "C" void fn_004e72e0(const void* in, void* out, int op)
{
    if (op == 3) {
        *(const std::type_info**)out = &typeid(Fn004e72e0Functor);
        return;
    }
    if (op == 0) {
        if (out) {
            const int* src = (const int*)in;
            int* dst = (int*)out;
            dst[0] = src[0];
            dst[1] = src[1];
        }
        return;
    }
    if (op == 1)
        return;

    const std::type_info* ti = *(const std::type_info**)out;
    *(const void**)out = (*ti == typeid(Fn004e72e0Functor)) ? in : 0;
}
