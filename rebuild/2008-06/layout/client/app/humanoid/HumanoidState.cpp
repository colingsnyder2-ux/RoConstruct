// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define NATIVE_HUMANOID2008_DONOR_CONNECTOR
#include "v8datamodel/PartInstance.h"
#include "humanoid/HumanoidState.h"
#include "humanoid/Humanoid2008.h"
// The state factories 00643660 / 00643280 construct every leaf state (constructors out of line in their own units).
#include "humanoid/HumanoidStates1.h"
#include "humanoid/HumanoidStates2.h"
#define NATIVE_SIMJOB_PENDING  // RunningNoPhysics / StrafingNoPhysics (humanoid/HumanoidStates3.h, v8world/SimJob.h)
#include "humanoid/HumanoidStates3.h"
#include "v8world/ContactManager2008.h"   // onFloorStep 006444f0: intersectingOthers 0060d630 (engine-world header)
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/GameSettings.h"
#include "Replicator.h"
#include "util/Name.h"

namespace RBX {
namespace HUMAN {
// 00643e00: setJump 005dc270(false), setStrafe 005dc230(false) (bit 4 of +0x1e8), setLimbFlag(false).
HumanoidState::HumanoidState(Humanoid* humanoid)
    : humanoid(humanoid), value0c(0.0f), flag10(false), flag11(false),
      speed38(0.0f), speed3c(0.0f)
{
    humanoid->setJump(false);
    humanoid->setStrafe(false);
    setLimbFlag(false);
}

// 006435c0
HumanoidState::~HumanoidState()
{
    setLimbFlag(false);
}

// 00793d50 (identical-code-folded getter)
Humanoid* HumanoidState::getHumanoid() const
{
    return humanoid;
}

// 00643d30
Primitive* HumanoidState::getFloorPrimitive() const
{
    PartInstance* part = floorPart.get();
    return part ? part->getPrimitive() : NULL;
}

// 00643330
bool HumanoidState::speedSettled() const
{
    return (speed38 < speed3c * 0.5f) || (speed38 > speed3c * 2.0f);
}

// 00643b60
G3D::Vector3 HumanoidState::computeWalkVelocity()
{
    G3D::Vector3 velocity = humanoid->updateWalkDirection() * 16.0f;
    speed3c = speed38;
    speed38 = velocity.length();
    return velocity;
}

// 00643bc0 (Primitive::setCanSleep 005e75e0 stores the inverted flag at +0xab)
void HumanoidState::setLegsFlag(bool value)
{
    if (humanoid->getLeftLegPrimitive()) {
        Humanoid* owner = humanoid;
        bool disabled = !value;
        owner->getLeftLegPrimitive()->setCanSleep(disabled);
    }
    if (humanoid->getRightLegPrimitive()) {
        Humanoid* owner = humanoid;
        bool disabled = !value;
        owner->getRightLegPrimitive()->setCanSleep(disabled);
    }
}

// 00643c20 (Primitive::setCanSleep 005e75e0 stores the inverted flag at +0xab)
void HumanoidState::setArmsFlag(bool value)
{
    if (humanoid->getLeftArmPrimitive()) {
        Humanoid* owner = humanoid;
        bool disabled = !value;
        owner->getLeftArmPrimitive()->setCanSleep(disabled);
    }
    if (humanoid->getRightArmPrimitive()) {
        Humanoid* owner = humanoid;
        bool disabled = !value;
        owner->getRightArmPrimitive()->setCanSleep(disabled);
    }
}

// 00643c80 (Primitive::setCanSleep 005e75e0 stores the inverted flag at +0xab)
void HumanoidState::setTorsoHeadFlag(bool value)
{
    if (humanoid->getTorsoPrimitive()) {
        Humanoid* owner = humanoid;
        bool disabled = !value;
        owner->getTorsoPrimitive()->setCanSleep(disabled);
    }
    if (humanoid->getHeadPrimitive()) {
        Humanoid* owner = humanoid;
        bool disabled = !value;
        owner->getHeadPrimitive()->setCanSleep(disabled);
    }
}

// 00643f10
boost::shared_ptr<PartInstance> HumanoidState::floorPartFromRay(const G3D::Ray& ray, float maxDistance)
{
	float distance;
	Primitive* hit = humanoid->getWorld()->getContactManager().getHitLegacy(ray, NULL, this, floorTouchInWorld, distance, maxDistance);
	boost::shared_ptr<PartInstance> result;
	if (hit)
		result = shared_from(PartInstance::fromPrimitive(hit));
	return result;
}

// 006444f0
bool HumanoidState::onFloorStep()
{
    if (World* world = humanoid->getWorld())
    {
        std::vector<Primitive*> primitives;
        humanoid->getPrimitives(primitives);
        std::set<Primitive*> ignore(primitives.begin(), primitives.end());
        if (humanoid->getTorsoPrimitive()
            && world->getContactManager().intersectingOthers(humanoid->getTorsoPrimitive(), ignore, 0.0f))
            return true;
        if (humanoid->getHeadPrimitive()
            && world->getContactManager().intersectingOthers(humanoid->getHeadPrimitive(), ignore, 0.0f))
            return true;
    }
    return false;
}

// 006451c0
void HumanoidState::preStep(float dt)
{
    PartInstance* oldFloor = floorPart.get();
    floorFound = false;
    floorPart.reset();
    floorTouchInWorld = G3D::Vector3::inf();
    value0c -= dt;

    setArmsFlag(query3());
    setLegsFlag(query4());
    setTorsoHeadFlag(query5());

    if (transitionTable[getStateType()][10] != 13 || transitionTable[getStateType()][11] != 13)
    {
        findFloor();
        if (floorPart)
        {
            humanoid->getWorld()->ticklePrimitive(floorPart->getPrimitive(), 0);
            if (oldFloor == floorPart.get())
            {
                previous = current;
                current = getFloorPrimitive()->getCoordinateFrame();
            }
            else
            {
                previous = getFloorPrimitive()->getCoordinateFrame();
                current = getFloorPrimitive()->getCoordinateFrame();
            }
        }
    }

    if (transitionTable[getStateType()][8] != 13 || transitionTable[getStateType()][9] != 13)
        floorFound = findClimbable(NULL);
}

// 00643660
HumanoidState* HumanoidState::create(int stateType, Humanoid* humanoid)
{
    switch (stateType)
    {
    case 0:  return new FallingDown(humanoid);          // 0xa0, 00666e30
    case 1:  return new GettingUp(humanoid);            // 0xa8, 00667e20
    case 2:  return new Jumping(humanoid);              // 0xa8, 00667c40
    case 3:  return new Freefall(humanoid);             // 0xc0, 00667810
    case 4:  return new Flying(humanoid);               // 0xa8, 006674b0
    case 5:  return new Landed(humanoid);               // 0xcc, 00643550
    case 6:  return new Running(humanoid);              // 0xcc, 00666ac0
    case 7:  return new RunningNoPhysics(humanoid);     // 0x114, 00667370
    case 8:  return new StrafingNoPhysics(humanoid);    // 0x114, 00667210
    case 9:  return new Climbing(humanoid);             // 0xcc, 006435a0
    case 10: return new Seated(humanoid);               // 0xa0, 00667010
    case 11: return new Dead(humanoid);                 // 0xa0, 00666d30
    default: return new Running(humanoid);              // 0xcc, 00666ac0
    }
}

// 00643280
HumanoidState* HumanoidState::createDefault(Humanoid* humanoid)
{
    return new Running(humanoid);
}

}
}
struct __declspec(novtable) Thunk_0066ea90 : RBX::HUMAN::HumanoidState { ~Thunk_0066ea90(); };
Thunk_0066ea90::~Thunk_0066ea90() {}

namespace RBX
{
namespace HUMAN
{
bool HumanoidState::tipped() const
{
    if (getRatio() < 0.85f)
        return true;
    return false;
}

bool HumanoidState::upright() const
{
    if (getRatio() > 0.9f)
        return true;
    return false;
}

}
}

bool RBX::HUMAN::HumanoidState::hasCharacterPart() const
{
	return RBX::Humanoid::getCharacterFromHumanoid(humanoid)->findFirstChildOfType<RBX::PartInstance>() != NULL;
}

#define NATIVE_HUMANOID2008_DONOR_CONNECTOR

#define NATIVE_SIMJOB_PENDING  // RunningNoPhysics / StrafingNoPhysics (humanoid/HumanoidStates3.h, v8world/SimJob.h)

#define NATIVE_HUMANOID2008_DONOR_CONNECTOR

namespace RBX
{
	namespace HUMAN
	{
		void HumanoidState::transition(std::auto_ptr<HumanoidState>& state, float dt)
		{
			int current = state->getStateType();
			for (int i = 0; i < 17; ++i)
			{
				int next;
				if (GameSettings::singleton().funnyPhysics)
					next = 7;
				else
				{
					next = transitionTable[current][i];
					if (next == 13)
						continue;
				}
				if (next != current && state->canTransition(i))
				{
					Humanoid* owner = state->humanoid;
					state.reset();
					HumanoidState* created = create(next, owner);
					state.reset(created);
					created->preStep(dt);
					return;
				}
			}
		}

		void HumanoidState::stepState(std::auto_ptr<HumanoidState>& state, float dt, Controller* controller)
		{
			state->preStep(dt);
			transition(state, dt);
			state->onStep(dt, controller);
		}

	}
}
