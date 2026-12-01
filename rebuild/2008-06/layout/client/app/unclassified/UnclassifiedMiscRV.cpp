// =============================================================================
// ViewG3D__CRobloxWndAttachG3DAdorn.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/ViewG3D__CRobloxWndAttachG3DAdorn.cpp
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

// the previous object. INFERRED: name attachG3DAdorn (CRobloxView.h); member form of AutoRecover_0045d850.cpp.
#include "CRobloxView.h"
#include "v8datamodel/DataModel.h"
#include "ViewG3D2008/ViewG3D2008.h"
#include "AppDraw/AdornG3D2008.h"

void CRobloxWnd::attachG3DAdorn()
{
    RBX::ViewBase* view = new RBX::ViewNew::ViewG3D(dataModelPtr);
    slot_b0.reset(view);

    RBX::Adorn* adorn = new RBX::AdornG3D(renderDevice.get());
    slot_b4.reset(adorn);
}
