// =============================================================================
// AutoRecover_004d7810.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004d7810.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <typeinfo>
#include <new>

// INFERRED: this is a boost::function functor manager for an 8-byte functor
// stored in-place in the function buffer. typeid(F) is at 0x940c30 in the original.
struct Functor8 {
    int a;
    int b;
};

union FunctionBuffer {
    const std::type_info* type;
    const void* obj_ptr;
    Functor8 data;
};

extern "C" void fn_004d7810(const FunctionBuffer* in, FunctionBuffer* out, int op)
{
    if (op == 3) {
        // get_functor_type_tag
        out->type = &typeid(Functor8);
        return;
    }
    if (op == 0) {
        // clone_functor_tag
        new (&out->data) Functor8(in->data);
        return;
    }
    if (op == 1) {
        // INFERRED: trivially destructible functor, nothing to do
        return;
    }
    // check_functor_type_tag
    if (*out->type == typeid(Functor8))
        out->obj_ptr = in;
    else
        out->obj_ptr = 0;
}
