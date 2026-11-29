// =============================================================================
// AutoRecover_00760990.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00760990.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <new>

// INFERRED: The object type is unknown.
class Local_00760990;

extern "C" int fn_00760650(int a1);

extern "C" Local_00760990* __fastcall fn_00760990(
    Local_00760990* self, int unusedEdx, unsigned int flags)
{
    // INFERRED: The call passes self in ECX despite the supplied cdecl declaration.
    reinterpret_cast<void (__fastcall *)(Local_00760990*)>(fn_00760650)(self);
    if (flags & 1)
        ::operator delete(self);
    return self;
}
