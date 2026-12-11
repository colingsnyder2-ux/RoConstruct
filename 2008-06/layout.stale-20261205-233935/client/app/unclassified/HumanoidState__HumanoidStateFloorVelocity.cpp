// =============================================================================
// HumanoidState__HumanoidStateFloorVelocity.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/HumanoidState__HumanoidStateFloorVelocity.cpp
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

#define NATIVE_HUMANOID2008_DONOR_CONNECTOR
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/PartInstance.h"
#include "humanoid/HumanoidState.h"
#include "humanoid/Humanoid2008.h"
#include "v8world/World.h"
#include "util/Velocity.h"

namespace RBX
{
namespace HUMAN
{

Velocity HumanoidState::getFloorVelocity(float dt)
{
    PartInstance* part = floorPart.get();
    Primitive* prim = part ? part->getPrimitive() : NULL;
    if (prim) {
        World* world = humanoid->getWorld();
        Velocity v = prim->getBody()->getPV().velocityAtPoint(floorTouchInWorld);
        float t = world->throttlePercentage;
        v.linear *= t; v.rotational *= t; return v;
    }
    return Velocity::zero();
}

}
}
