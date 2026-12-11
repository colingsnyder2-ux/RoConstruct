// =============================================================================
// movingnophysicsbase__HumanoidStates3.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/movingnophysicsbase__HumanoidStates3.cpp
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

#define NATIVE_SIMJOB_PENDING
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "humanoid/HumanoidStates3.h"
#define NATIVE_HUMANOID2008_DONOR_CONNECTOR
#include "humanoid/Humanoid2008.h"
#include "v8datamodel/PhysicsService.h"
#include "v8world/SimJobStage2008.h" // SimJobStage::removeSimJob 0064d1f0 (MovingNoPhysicsBase::release 0066ed50)

namespace RBX
{
namespace HUMAN
{

const char sSeated[] = "Seated";
const char sDead[] = "Dead";
const char sFallingDown[] = "FallingDown";

Seated::Seated(Humanoid* humanoid)
    : Base(humanoid)
{
    Humanoid::event_Seated.fire(humanoid, true);
    setLimbFlag(true);
}

Dead::Dead(Humanoid* humanoid)
    : Base(humanoid)
{
    if (ModelInstance* character = Humanoid::getCharacterFromHumanoid(humanoid))
        character->breakJoints();
}

Seated::~Seated()
{
    Humanoid::event_Seated.fire(getHumanoid(), false);
}

FallingDown::FallingDown(Humanoid* humanoid)
    : Base(humanoid)
{
    Humanoid::event_FallingDown.fire(getHumanoid(), true);
    value0c = 3.0f;
}

FallingDown::~FallingDown()
{
    Humanoid::event_FallingDown.fire(getHumanoid(), false);
}

#ifdef NATIVE_SIMJOB_PENDING
const char sMovingNoPhysicsBase[] = "MovingNoPhysicsBase";
const char sRunningNoPhysics[] = "RunningNoPhysics";
const char sStrafingNoPhysics[] = "StrafingNoPhysics";

MovingNoPhysicsBase::~MovingNoPhysicsBase()
{
    if (torso.get())
        release();
}

__declspec(noinline) Assembly* MovingNoPhysicsBase::getTorsoAssembly()
{
    Primitive* primitive = getHumanoid()->getTorsoPrimitive();
    return primitive ? primitive->getAssembly() : 0;
}

Assembly* MovingNoPhysicsBase::getAssemblyConst()
{
    return getTorsoAssembly();
}

Assembly* MovingNoPhysicsBase::getAssembly()
{
    return getTorsoAssembly();
}

void MovingNoPhysicsBase::release()
{
    if (torso->getPrimitive())
        torso->getPrimitive()->setJointAnchored(false);
    connection.disconnect();
    getHumanoid()->getWorld()->getSimJobStage().removeSimJob(this);
    physicsService->onRemoved(torso.get());
    torso.reset();
}

MovingNoPhysicsBase::MovingNoPhysicsBase(Humanoid* humanoid)
    : Base(humanoid), physicsService(0)
{
    torso = shared_from(humanoid->getTorsoSlow());
    if (torso)
    {
        frame = torso->getCoordinateFrame();
        torso->getPrimitive()->setJointAnchored(true);
        connection = Instance::event_ancestryChanged.connect(torso.get(),
            boost::bind(&MovingNoPhysicsBase::onTorsoAncestryChanged, this), 10);
        physicsService = ServiceProvider::find<PhysicsService>(humanoid);
        physicsService->onAdded(torso.get());
        humanoid->getWorld()->getSimJobStage().addSimJob(this);
    }
    Humanoid::event_Running.fire(humanoid, 0.0f);
}

void MovingNoPhysicsBase::onTorsoAncestryChanged()
{
    PartInstance* current = getHumanoid()->getTorsoSlow();
    if (torso.get() != current)
        release();
}

#ifdef NATIVE_MOVING_NO_PHYSICS_ONSTEP_PENDING
void MovingNoPhysicsBase::applyFloorImpulse(float dt)
{
    Body* body = getHumanoid()->getRootBody();
    if (!body)
        return;
    Primitive* floor = getFloorPrimitive();
    if (!floor)
        return;
    float mass = std::min(body->getBranchMass(), floor->getBody()->getBranchMass());
    static const G3D::Vector3 kmsGravity(0.0f, -9.81f, 0.0f);
    G3D::Vector3 impulse(0.0f, Units::kmsAccelerationToRbx(kmsGravity).y * mass * dt * 0.5f, 0.0f);
    floor->getBody()->accumulateImpulse(impulse, floorTouchInWorld);
}

void MovingNoPhysicsBase::onStep(float dt, Controller* controller)
{
    Primitive* primitive = getHumanoid()->getTorsoPrimitive();
    if (!primitive)
        return;
    Velocity floorVelocity = getFloorVelocity(dt);
    G3D::Vector3 walk = computeWalkVelocity();
    float altitude = getDesiredAltitude() - 0.1f;
    G3D::Vector3 velocity = floorVelocity.linear + walk;
    float error = altitude - frame.translation.y;
    if (fabs(error) > 0.025f)
        velocity.y += G3D::sign(error);
    frame.translation += velocity * dt;
    if (getHumanoid()->getStrafe())
        Math::rotateAboutYLocal(frame, getHumanoid()->getWalkRotationalVelocity() * 16.0f * dt); // getter 005d7500 (Humanoid2008.h)
    else if (velocity.xz() != G3D::Vector2(0.0f, 0.0f))
    {
        Humanoid* humanoid = getHumanoid();
        Math::rotateAboutYLocal(frame, Math::radWrap(Math::getHeading(velocity) - humanoid->getTorsoHeading()) * 8.0f * dt);
    }
    primitive->setCoordinateFrame(frame);
    if (!velocity.isZero())
        primitive->setVelocity(Velocity(velocity));
    if (speedSettled())
        Humanoid::event_Running.fire(getHumanoid(), velocity.length());
    applyFloorImpulse(dt);
}
#endif

RunningNoPhysics::RunningNoPhysics(Humanoid* humanoid)
    : Base(humanoid)
{
    Humanoid::event_Running.fire(humanoid, 0.0f);
}

void RunningNoPhysics::onStep(float dt, Controller* controller)
{
    MovingNoPhysicsBase::onStep(dt, controller);
}

StrafingNoPhysics::StrafingNoPhysics(Humanoid* humanoid)
    : Base(humanoid)
{
    Humanoid::event_Strafing.fire(humanoid, false);
}

void StrafingNoPhysics::onStep(float dt, Controller* controller)
{
    MovingNoPhysicsBase::onStep(dt, controller);
}
#endif

}

#ifdef NATIVE_SIMJOB_PENDING
template<class Class> Class* ServiceProvider::find(const Instance* context)
{
    while (context)
    {
        if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(context))
            return provider->find<Class>();
        context = context->getParent();
    }
    return NULL;
}

template PhysicsService* ServiceProvider::find<PhysicsService>(const Instance* context);
#endif
template<> const Name& Named<HUMAN::HumanoidState, HUMAN::sSeated>::getName() const { return Name::declare<HUMAN::sSeated>(); }
template<> const Name& Named<HUMAN::HumanoidState, HUMAN::sDead>::getName() const { return Name::declare<HUMAN::sDead>(); }
template<> const Name& Named<HUMAN::HumanoidState, HUMAN::sFallingDown>::getName() const { return Name::declare<HUMAN::sFallingDown>(); }
#ifdef NATIVE_SIMJOB_PENDING
template<> const Name& Named<HUMAN::HumanoidState, HUMAN::sMovingNoPhysicsBase>::getName() const { return Name::declare<HUMAN::sMovingNoPhysicsBase>(); }
template<> const Name& Named<HUMAN::MovingNoPhysicsBase, HUMAN::sRunningNoPhysics>::getName() const { return Name::declare<HUMAN::sRunningNoPhysics>(); }
template<> const Name& Named<HUMAN::MovingNoPhysicsBase, HUMAN::sStrafingNoPhysics>::getName() const { return Name::declare<HUMAN::sStrafingNoPhysics>(); }
#endif
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template void RBX::Name::callDoDeclare<RBX::HUMAN::sFallingDown>();
template void RBX::Name::callDoDeclare<RBX::HUMAN::sSeated>();
template void RBX::Name::callDoDeclare<RBX::HUMAN::sStrafingNoPhysics>();
template void RBX::Name::callDoDeclare<RBX::HUMAN::sRunningNoPhysics>();
template void RBX::Name::callDoDeclare<RBX::HUMAN::sMovingNoPhysicsBase>();
