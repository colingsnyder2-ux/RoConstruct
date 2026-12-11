// =============================================================================
// AutoRecover_004e7220.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e7220.cpp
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

// INFERRED: boost::function-style functor manager for an 8-byte small functor.
// Op 0 = clone, 1 = no-op (trivial destroy), 3 = get type, other = check type.
// Original typeinfo lives at 0x941918; the real functor type is unknown.
struct Functor8 {
    void* a;
    void* b;
};

extern "C" void fn_004e7220(const Functor8* in, void* out, int op)
{
    switch (op) {
    case 3:
        *(const std::type_info**)out = &typeid(Functor8);
        return;
    case 0:
        if (out)
            *(Functor8*)out = *in;
        return;
    case 1:
        return;
    default: {
        const std::type_info*& req = *(const std::type_info**)out;
        req = (*req == typeid(Functor8)) ? (const std::type_info*)in : 0;
        return;
    }
    }
}
