// =============================================================================
// MouseCommand__MouseCommandDistance.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/MouseCommand__MouseCommandDistance.cpp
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

#include "v8datamodel/MouseCommand.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "humanoid/Humanoid.h"
namespace RBX
{
float MouseCommand::distanceFromCharacter(const G3D::Vector3& point) const
{
    PartInstance* head = Humanoid::getLocalHeadFromContext(workspace);
    if (head) return (head->getCoordinateFrame().translation - point).magnitude();
    return 0.0f;
}
bool MouseCommand::characterCanReach(const G3D::Vector3& point) const
{
    return Humanoid::getLocalHeadFromContext(workspace) && distanceFromCharacter(point) < 60.0;
}
}
