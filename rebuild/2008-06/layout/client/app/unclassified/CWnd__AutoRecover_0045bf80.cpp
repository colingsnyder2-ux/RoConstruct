// =============================================================================
// CWnd__AutoRecover_0045bf80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CWnd__AutoRecover_0045bf80.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CRobloxView.h"

// INFERRED: 0x006a0c68 is a thiscall helper (probably a base-class/MFC function) that is
extern "C" void __fastcall fn_006a0c68(CRobloxWnd* self);

extern "C" void __fastcall fn_0045bf80(CRobloxWnd* self, int unusedEdx)
{
    self->sub_0045beb0();
    fn_006a0c68(self);
}
