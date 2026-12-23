// =============================================================================
// HumanoidStates1Leaves.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/HumanoidStates1Leaves.cpp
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
#include "util/Math.h"

namespace RBX
{
namespace HUMAN
{

Balancing::Balancing(Humanoid* humanoid, float kP, float kD)
    : HumanoidState(humanoid), kP(kP), kD(kD)
{
}

const char sRunning[] = "Running";
const char sLanded[] = "Landed";
const char sClimbing[] = "Climbing";

Running::Running(Humanoid* humanoid)
    : Base(humanoid)
{
    value0c = 0.25f;
}

Landed::Landed(Humanoid* humanoid)
    : Base(humanoid)
{
    value0c = 0.45f;
}

Climbing::Climbing(Humanoid* humanoid)
    : Base(humanoid)
{
}

}
template<> const Name& Named<HUMAN::RunningBase, HUMAN::sRunning>::getName() const { return Name::declare<HUMAN::sRunning>(); }
template<> const Name& Named<HUMAN::RunningBase, HUMAN::sLanded>::getName() const { return Name::declare<HUMAN::sLanded>(); }
template<> const Name& Named<HUMAN::RunningBase, HUMAN::sClimbing>::getName() const { return Name::declare<HUMAN::sClimbing>(); }
}

namespace RBX
{
namespace HUMAN
{
void RunningBase::onStep(float dt, Controller* controller)
{
    desiredAltitude = getDesiredAltitude();
    Velocity floor = getFloorVelocity(dt);
    floorVelocity = floor.linear;
    floorRotationalVelocity = floor.rotational.y;
    desiredVelocity = computeWalkVelocity();
    desiredYRotation = 0.0f;
    if (!desiredVelocity.isZero())
    {
        Humanoid* humanoid = getHumanoid();
        desiredYRotation = Math::radWrap(Math::getHeading(desiredVelocity) - humanoid->getTorsoHeading()) * 8.0f;
        if (floorFound)
        {
            float speed = desiredVelocity.length();
            desiredVelocity.x *= 0.7f;
            desiredVelocity.y = speed * 0.7f;
            desiredVelocity.z *= 0.7f;
        }
    }
}

void Running::onStep(float dt, Controller* controller)
{
    RunningBase::onStep(dt, controller);
    if (onFloorStep())
        value0c = 0.25f;
    if (speedSettled())
        Humanoid::event_Running.fire(getHumanoid(), desiredVelocity.length());
}

void Climbing::onStep(float dt, Controller* controller)
{
    RunningBase::onStep(dt, controller);
    if (speedSettled())
        Humanoid::event_Climbing.fire(getHumanoid(), desiredVelocity.length());
}
}
}
