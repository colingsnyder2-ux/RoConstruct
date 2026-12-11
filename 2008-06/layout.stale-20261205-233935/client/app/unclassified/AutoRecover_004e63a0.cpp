// =============================================================================
// AutoRecover_004e63a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e63a0.cpp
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

// INFERRED: boost::function-style manager(in, out, op): op 0 = clone 16 bytes, 1 = no-op, else = get-type query.
// INFERRED: 0x941678 is the type_info of the stored functor type.
extern "C" char fn_data_00941678[];

extern "C" void fn_004e63a0(void* in, void* out, int op)
{
    if (op == 0) {
        if (out) {
            unsigned* s = (unsigned*)in;
            unsigned* d = (unsigned*)out;
            d[0] = s[0];
            d[1] = s[1];
            d[2] = s[2];
            d[3] = s[3];
        }
    } else if (op != 1) {
        const std::type_info** slot = (const std::type_info**)out;
        const std::type_info& ti = *(const std::type_info*)fn_data_00941678;
        *slot = (**slot == ti) ? (const std::type_info*)in : (const std::type_info*)0;
    }
}
