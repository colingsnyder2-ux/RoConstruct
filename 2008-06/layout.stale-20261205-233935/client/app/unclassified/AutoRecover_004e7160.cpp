// =============================================================================
// AutoRecover_004e7160.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e7160.cpp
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

// INFERRED: 8-byte small functor payload, copied by value for op 0 (boost::function-style manager)
struct Functor { int a; int b; };

extern "C" void fn_004e7160(const Functor* in, void* out, int op)
{
    if (op == 3) {
        *(const std::type_info**)out = &typeid(Functor);
    } else if (op == 0) {
        if (out)
            *(Functor*)out = *in;
    } else if (op != 1) {
        const std::type_info** p = (const std::type_info**)out;
        *p = (*(const std::type_info*)*p == typeid(Functor)) ? (const std::type_info*)in : 0;
    }
}
