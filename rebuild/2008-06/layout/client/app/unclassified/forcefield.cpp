// =============================================================================
// AutoRecover_0045c3b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0045c3b0.cpp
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

// INFERRED: boost::function-style functor manager for a small functor stored in-place (8 bytes).
// INFERRED: the type_info at 0x00932958 is declared as an extern C symbol so the address resolves at link time.
extern "C" const std::type_info g_typeinfo_00932958;

struct FunctionBuffer {
    union {
        const std::type_info* type;
        void* obj_ptr;
        unsigned int words[2];
    };
};

extern "C" void fn_0045c3b0(const FunctionBuffer* in, FunctionBuffer* out, int op)
{
    if (op == 3) {
        out->type = &g_typeinfo_00932958;
        return;
    }
    if (op == 0) {
        if (out) {
            out->words[0] = in->words[0];
            out->words[1] = in->words[1];
        }
        return;
    }
    if (op == 1)
        return;

    // check-type / other op
    const std::type_info* t = out->type;
    out->obj_ptr = (*t == g_typeinfo_00932958) ? (void*)in : 0;
}
