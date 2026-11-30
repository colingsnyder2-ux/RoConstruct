// =============================================================================
// AutoRecover_004e7280.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e7280.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <typeinfo>

// INFERRED: this is a boost::function functor manager for an 8-byte functor stored in the buffer.
extern "C" const std::type_info g_typeinfo_009419d8;

struct FunctionBuffer {
    union {
        struct {
            void* a;
            void* b;
        } words;
        const std::type_info* type;
        void* obj_ptr;
    };
};

extern "C" void fn_004e7280(const FunctionBuffer* in, FunctionBuffer* out, int op)
{
    if (op == 3) {
        out->type = &g_typeinfo_009419d8;
        return;
    }
    if (op == 0) {
        if (out) {
            out->words.a = in->words.a;
            out->words.b = in->words.b;
        }
        return;
    }
    if (op == 1)
        return;
    // check_functor_type
    if (*out->type == g_typeinfo_009419d8)
        out->obj_ptr = (void*)in;
    else
        out->obj_ptr = 0;
}
