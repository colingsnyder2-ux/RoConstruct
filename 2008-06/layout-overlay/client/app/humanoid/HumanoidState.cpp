// =============================================================================
// HumanoidState.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/HumanoidState.cpp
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
#include "v8datamodel/PartInstance.h"
#include "humanoid/HumanoidState.h"
#include "humanoid/Humanoid2008.h"
#include "humanoid/HumanoidStates1.h"
#include "humanoid/HumanoidStates2.h"
#define NATIVE_SIMJOB_PENDING  // RunningNoPhysics / StrafingNoPhysics (humanoid/HumanoidStates3.h, v8world/SimJob.h)
#include "humanoid/HumanoidStates3.h"
#include "v8world/ContactManager.h"   // onFloorStep 006444f0: intersectingOthers 0060d630 (engine-world header)

namespace RBX
{
namespace HUMAN
{

HumanoidState::HumanoidState(Humanoid* humanoid)
	: humanoid(humanoid), value0c(0.0f), flag10(false), flag11(false),
      speed38(0.0f), speed3c(0.0f)
{
	humanoid->setJump(false);
	humanoid->setStrafe(false);
	setLimbFlag(false);
}

HumanoidState::~HumanoidState()
{
	setLimbFlag(false);
}

Humanoid* HumanoidState::getHumanoid() const
{
	return humanoid;
}

Primitive* HumanoidState::getFloorPrimitive() const
{
	PartInstance* part = floorPart.get();
	return part ? part->getPrimitive() : NULL;
}

bool HumanoidState::speedSettled() const
{
	return (speed38 < speed3c * 0.5f) || (speed38 > speed3c * 2.0f);
}

G3D::Vector3 HumanoidState::computeWalkVelocity()
{
	G3D::Vector3 velocity = humanoid->updateWalkDirection() * 16.0f;
	speed3c = speed38;
	speed38 = velocity.length();
	return velocity;
}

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

boost::shared_ptr<PartInstance> HumanoidState::floorPartFromRay(const G3D::Ray& ray, float maxDistance)
{
	float distance;
	Primitive* hit = humanoid->getWorld()->getContactManager().getHitLegacy(ray, NULL, this, floorTouchInWorld, distance, maxDistance);
	boost::shared_ptr<PartInstance> result;
	if (hit)
		result = shared_from(PartInstance::fromPrimitive(hit));
	return result;
}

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

HumanoidState* HumanoidState::createDefault(Humanoid* humanoid)
{
	return new Running(humanoid);
}

}
}
