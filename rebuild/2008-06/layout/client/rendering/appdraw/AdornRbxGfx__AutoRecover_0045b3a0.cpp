// =============================================================================
// AdornRbxGfx__AutoRecover_0045b3a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rendering/appdraw/AdornRbxGfx__AutoRecover_0045b3a0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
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
    RBX::ViewBase* oldView = static_cast<RBX::ViewBase*>(self->slot_b0);
    if (view != oldView)
        delete oldView;
    self->slot_b0 = view;

    RBX::AdornRbxGfx* adorn = new RBX::AdornRbxGfx(self->visualEngine);
    RBX::AdornRbxGfx* oldAdorn = static_cast<RBX::AdornRbxGfx*>(self->slot_b4);
    if (adorn != oldAdorn)
        delete oldAdorn;
    self->slot_b4 = adorn;
}
