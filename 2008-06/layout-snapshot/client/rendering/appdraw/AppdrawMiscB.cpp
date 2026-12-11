// =============================================================================
// AdornRbxGfx__AutoRecover_0045b3a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/appdraw/AdornRbxGfx__AutoRecover_0045b3a0.cpp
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

// INFERRED: name; CRobloxView.h has no declaration yet, so it keeps the fn_<address> C name setDataModel links to.
#include "CRobloxView.h"
#include "v8datamodel/DataModel.h"
#include "RenderLib/ViewNew2008.h"
#include "RbxGraphics/AdornRbxGfx2008.h"

extern "C" void __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx)
{
    RBX::ViewBase* view = new RBX::ViewNew::ViewRbxGfx(self->dataModelPtr);
    self->slot_b0.reset(view);   // INFERRED: slot_b0/slot_b4 are std::auto_ptr in CRobloxView.h; reset() is the compare/delete/store sequence

    RBX::AdornRbxGfx* adorn = new RBX::AdornRbxGfx(self->visualEngine);
    self->slot_b4.reset(adorn);
}
