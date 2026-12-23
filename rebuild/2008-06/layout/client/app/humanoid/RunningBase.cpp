// =============================================================================
// RunningBase.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/RunningBase.cpp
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

#include "humanoid/HumanoidStates1.h"
#include "humanoid/Humanoid2008.h"

namespace RBX
{
namespace HUMAN
{

RunningBase::RunningBase(Humanoid* humanoid)
    : Balancing(humanoid, 300.0f, 50.0f),
      floorVelocity(0.0f, 0.0f, 0.0f), floorRotationalVelocity(0.0f),
      desiredVelocity(0.0f, 0.0f, 0.0f), desiredYRotation(0.0f), desiredAltitude(0.0f)
{
    Humanoid::event_Running.fire(humanoid, 0.0f);
}

RunningBase::~RunningBase()
{
}

float RunningBase::getIntendedRotationAboutYAxis() const
{
    return desiredYRotation;
}

}
}
