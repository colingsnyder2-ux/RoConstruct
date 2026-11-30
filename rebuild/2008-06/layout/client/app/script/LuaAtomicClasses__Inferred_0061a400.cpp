// =============================================================================
// LuaAtomicClasses__Inferred_0061a400.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/script/LuaAtomicClasses__Inferred_0061a400.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: sub_0061a400 (placeholder name for 0061a400 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"

namespace RBX
{

struct InletArg;

bool __fastcall sub_0061a400(void** self, int /*edx*/, int first, int* argument)
{
    if (argument[2] != ((int*)self)[6])
        return false;
    typedef bool (__thiscall *DispatchFn)(void*, int, int);
    return ((DispatchFn)(*(void***)self)[15])(self, first, argument[3]);
}

}
