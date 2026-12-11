// =============================================================================
// ToolsSurface__ResizeToolMove.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/tool/ToolsSurface__ResizeToolMove.cpp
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
#include "tool/ResizeTool.h"
#include "util/Math.h"
#include <cmath>
namespace RBX
{
static inline G3D::Vector3 directNormal(NormalId id, const G3D::CoordinateFrame& f) {
    const G3D::Matrix3& m = f.rotation;
    int c = id % 3;
    int sign = 1 - (id / 3) * 2;
    return sign * G3D::Vector3(m[0][c], m[1][c], m[2][c]);
}
void ResizeTool::onMouseMove(const UIEvent& event) {
    if (targetPV.expired()) return;
    G3D::Vector3 direction = directNormal(localNormalId, targetPV.lock()->getLocation());
    G3D::Ray axis = G3D::Ray::fromOriginAndDirection(hitPointGrid, direction);
    G3D::Ray mouse = getUnitMouseRay(event);
    G3D::Vector3 hit = Math::closestPointOnRay(axis, mouse);
    float dot = (hit - hitPointGrid).dot(axis.direction);
    float delta = dot - moveAxis;
    if (delta > 1.0f) {
        int steps = G3D::iRound((float)std::floor(delta));
        moveAxis += steps;
        capturedDrag(steps);
    }
    if (delta < -1.0f) {
        int steps = -G3D::iRound((float)std::floor(-delta));
        moveAxis += steps;
        capturedDrag(steps);
    }
}
}
