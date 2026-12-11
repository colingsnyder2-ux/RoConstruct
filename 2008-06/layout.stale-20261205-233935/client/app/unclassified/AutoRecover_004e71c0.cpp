// =============================================================================
// AutoRecover_004e71c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e71c0.cpp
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

// INFERRED: this looks like a boost::function-style functor manager for a small
// 8-byte functor stored in-place in the function buffer.
// op 0 = clone, 1 = destroy (no-op), 3 = get_type, anything else = check_type.
struct FunctorBuf8 {
    int a;
    int b;
};

union FunctionBuffer {
    void* obj_ptr;
    const std::type_info* type;
    int data[2];
};

extern "C" void fn_004e71c0(const FunctionBuffer* in, FunctionBuffer* out, int op)
{
    if (op == 3) {
        out->type = &typeid(FunctorBuf8);
        return;
    }
    if (op == 0) {
        if (out) {
            out->data[0] = in->data[0];
            out->data[1] = in->data[1];
        }
        return;
    }
    if (op == 1)
        return;
    // check_type
    if (*out->type == typeid(FunctorBuf8))
        out->obj_ptr = const_cast<FunctionBuffer*>(in);
    else
        out->obj_ptr = 0;
}
