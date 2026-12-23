// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
