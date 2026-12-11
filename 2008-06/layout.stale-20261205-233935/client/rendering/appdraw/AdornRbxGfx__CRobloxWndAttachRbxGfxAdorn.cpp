// =============================================================================
// AdornRbxGfx__CRobloxWndAttachRbxGfxAdorn.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/appdraw/AdornRbxGfx__CRobloxWndAttachRbxGfxAdorn.cpp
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

// INFERRED: name attachRbxGfxAdorn (CRobloxView.h); member form of AutoRecover_0045b3a0.cpp (was extern "C" fn_0045b3a0).
#include "CRobloxView.h"
#include "v8datamodel/DataModel.h"
#include "RenderLib/ViewNew2008.h"
#include "RbxGraphics/AdornRbxGfx2008.h"

void CRobloxWnd::attachRbxGfxAdorn()
{
    RBX::ViewBase* view = new RBX::ViewNew::ViewRbxGfx(dataModelPtr);
    slot_b0.reset(view);   // INFERRED: slot_b0/slot_b4 are std::auto_ptr in CRobloxView.h; reset() is the compare/delete/store sequence

    RBX::AdornRbxGfx* adorn = new RBX::AdornRbxGfx(visualEngine);
    slot_b4.reset(adorn);
}
