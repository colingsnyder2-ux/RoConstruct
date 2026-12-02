// =============================================================================
// AutoRecover_004e7340.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e7340.cpp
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

// INFERRED: 8-byte functor payload; the binary copies two dwords. The real type_info lives at 0x941b50.
struct Functor8 {
    int a;
    int b;
};

// INFERRED: boost::function-style manager. op 0 = clone, 1 = destroy, 2 = check type, 3 = get type.
extern "C" void fn_004e7340(Functor8* in, void* out, int op)
{
    if (op == 3) {
        *(const std::type_info**)out = &typeid(Functor8);
        return;
    }
    if (op == 0) {
        Functor8* dst = (Functor8*)out;
        if (dst) {
            dst->a = in->a;
            dst->b = in->b;
        }
        return;
    }
    if (op == 1)
        return;
    const std::type_info** slot = (const std::type_info**)out;
    *slot = (**slot == typeid(Functor8)) ? (const std::type_info*)in : 0;
}
