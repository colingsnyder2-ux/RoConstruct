// =============================================================================
// CMainFrameColorSelection.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/CMainFrameColorSelection.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CMainFrame.h"
#include "CRobloxControlColorSelector.h"
#include "v8datamodel/ToolsPart.h"
#include "v8datamodel/DataModel.h"
#include "v8tree/Verb.h"
#include <G3D/Color3uint8.h>

boost::shared_ptr<RBX::DataModel> getActiveDataModel();

void CMainFrame::handle_431260(NMHDR* notification, LRESULT* result)
{
    CRobloxControlColorSelector* control = static_cast<CRobloxControlColorSelector*>(
        reinterpret_cast<NMXTPCONTROL*>(notification)->pControl);
    G3D::Color3uint8 color;
    color.r = GetRValue(control->GetColor());
    color.g = GetGValue(control->GetColor());
    color.b = GetBValue(control->GetColor());
    RBX::FillTool::color.set(RBX::BrickColor::closest(color));
    if (getActiveDataModel()) {
        RBX::DataModel::Lock lock(getActiveDataModel());
        RBX::Verb* verb = getActiveDataModel()->getVerb("FillTool");
        verb->doIt(getActiveDataModel().get());
    }
    *result = TRUE;
}
