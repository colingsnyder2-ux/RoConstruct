// =============================================================================
// AxisMoveToolRender.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/unclassified/AxisMoveToolRender.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/MegaDragger.h"
#include "tool/AxisMoveTool.h"
#include "tool/AxisMoveGrid.h"
#include "v8datamodel/ICameraOwner.h"
#include "util/Extents.h"
#include "AppDraw/DrawAdorn.h"
namespace RBX
{
void AxisMoveTool::render2d(Adorn* adorn) {
    Extents box;
    if (bounds(box)) {
        G3D::CoordinateFrame frame(box.center());
        G3D::Vector3 size = box.size();
        DrawAdorn::handles2d(size, frame,
            workspace->getGCamera(), adorn, G3D::Color3::orange());
    }
}
void AxisMoveTool::render3dAdorn(Adorn* adorn) {
    Extents box;
    if (bounds(box)) {
        G3D::CoordinateFrame frame(box.center());
        G3D::Vector3 size = box.size();
        DrawAdorn::handles3d(size, frame, adorn, HANDLE_MOVE,
            workspace->getGCamera().getCoordinateFrame().translation);
    }
}
}
