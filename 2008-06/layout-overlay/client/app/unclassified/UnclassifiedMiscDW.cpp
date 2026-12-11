// =============================================================================
// AutoRecover_0061abe0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0061abe0.cpp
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

#include "reflection/property.h"

extern "C" int __fastcall fn_004ad060(void*, int);
extern "C" float __fastcall fn_004ad0c0(void*, int);
extern "C" double __fastcall fn_004adc90(void*, int);
extern "C" void fn_00612220(void*, int);
extern "C" void fn_006123f0(void*, int);
extern "C" void fn_00612200(void*, double);

// INFERRED: Partial recovery; not byte-exact. The original uses ESI for
// the Lua state, and the remaining branches are unresolved.
extern "C" void fn_0061abe0(RBX::Reflection::ConstProperty p, void* state)
{
    using RBX::Reflection::Type;

    if (&p.getDescriptor().type == &Type::singleton<int>())
    {
        fn_00612220(state, fn_004ad060(&p, 0));
        return;
    }
    if (&p.getDescriptor().type == &Type::singleton<bool>())
    {
        fn_006123f0(state, p.getValue<bool>());
        return;
    }
    if (&p.getDescriptor().type == &Type::singleton<float>())
    {
        fn_00612200(state, fn_004ad0c0(&p, 0));
        return;
    }
    if (&p.getDescriptor().type == &Type::singleton<double>())
    {
        fn_00612200(state, fn_004adc90(&p, 0));
        return;
    }
}
