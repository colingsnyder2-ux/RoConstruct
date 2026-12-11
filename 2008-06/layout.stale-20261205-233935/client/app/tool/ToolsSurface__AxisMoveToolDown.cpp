// =============================================================================
// ToolsSurface__AxisMoveToolDown.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/tool/ToolsSurface__AxisMoveToolDown.cpp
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

#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/MegaDragger.h"
#include "tool/AxisMoveTool.h"
#include "tool/AxisMoveGrid.h"
#include "tool/Dragger.h"
#include "util/Math.h"
#include "util/Extents.h"
namespace RBX
{
bool hitMoveHandles(const Extents&, const G3D::Ray&, G3D::Vector3&, NormalId&);
bool AxisMoveTool::hitHandle(const UIEvent& event, G3D::Vector3& point, NormalId& face) {
    Extents box;
    if (bounds(box)) {
        if (hitMoveHandles(box, getUnitMouseRay(event), point, face)) return true;
    }
    return false;
}
MouseCommand* AxisMoveTool::onMouseDown(const UIEvent& event) {
    G3D::Vector3 point;
    NormalId face;
    if (hitHandle(event, point, face)) {
        mouseDownView = event.mousePosition;
        axis = face % 3;
        dragPoint = Math::toGrid(point, axisMoveGrid());
        dragRay = G3D::Ray::fromOriginAndDirection(dragPoint, normalIdToVector3(face));
        capture();
        return this;
    }
    return ArrowToolBase::onMouseDown(event);
}
}
