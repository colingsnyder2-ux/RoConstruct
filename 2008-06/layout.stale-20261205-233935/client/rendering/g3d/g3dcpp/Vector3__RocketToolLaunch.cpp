// =============================================================================
// Vector3__RocketToolLaunch.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Vector3__RocketToolLaunch.cpp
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
#include "tool/ShootTools.h"
namespace RBX
{
PV RocketTool::launch(const UIEvent& event, const G3D::CoordinateFrame& frame) {
    G3D::Vector3 hit;
    G3D::Vector3 forward = getPart(event, 0, hit) ? (hit-frame.translation).direction() : frame.lookVector();
    G3D::CoordinateFrame result;
    result.lookAt(forward);
    G3D::Vector3 position;
    position = forward;
    position *= 5.0f;
    position += frame.translation;
    result.translation = position;
    return PV(result, Velocity::zero());
}
}
