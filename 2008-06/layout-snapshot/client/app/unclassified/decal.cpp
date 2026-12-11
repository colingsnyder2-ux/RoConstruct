// =============================================================================
// AutoRecover_004e7100.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e7100.cpp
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

// INFERRED: boost::function-style functor manager for a small (8-byte)
// INFERRED: type_info of the functor lives at 0x00941700.
extern "C" const std::type_info fn_data_00941700;

union FunctionBufferLike {
    struct { unsigned int a; unsigned int b; } words;
    const std::type_info* type;
    void* obj_ptr;
};

extern "C" void fn_004e7100(const FunctionBufferLike* in, FunctionBufferLike* out, int op)
{
    switch (op) {
    case 3: // get type
        out->type = &fn_data_00941700;
        return;
    case 0: // clone
        if (out) {
            out->words.a = in->words.a;
            out->words.b = in->words.b;
        }
        return;
    case 1: // destroy (trivial)
        return;
    default: // check type tag
        if (*out->type == fn_data_00941700)
            out->obj_ptr = (void*)in;
        else
            out->obj_ptr = 0;
        return;
    }
}
