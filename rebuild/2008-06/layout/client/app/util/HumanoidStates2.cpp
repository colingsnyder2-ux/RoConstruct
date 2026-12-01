// =============================================================================
// Name__HumanoidStates2.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Name__HumanoidStates2.cpp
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

#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "util/NativeContentProvider.h"
#include "v8datamodel/PartInstance.h"
#include "v8kernel/KernelIndex.h"

namespace RBX
{
	class Body;

	class Connector : public KernelIndex
	{
	public:
		Connector() {}
		__declspec(noinline) int& getKernelIndex() { return kernelIndex; }
		virtual ~Connector() {}                                         // slot 0 (??_G 006062c0)
		virtual void computeForce(const float dt, bool throttling) = 0; // slot 1
		virtual bool canThrottle() const                                // slot 2 (00565950)
		{
			return true;
		}
		virtual bool getBroken()                                        // slot 3 (0060a2f0)
		{
			return false;
		}
		virtual Body* getBody(int i) = 0;                               // slot 4 (analog name)
		virtual float potentialEnergy()                                 // slot 5 (005e72c0)
		{
			return 0;
		}
	};
}
#define NATIVE_HUMANOID_UNIT_CONNECTOR
#include "humanoid/Humanoid2008.h"
#include "humanoid/HumanoidStates2.h"
#include "v8world/Controller.h"
#include "AppUnit664/HumanoidForceLimits.h"
#include <G3D/g3dmath.h>

namespace RBX
{
namespace HUMAN
{

const char sFreefall[] = "Freefall";
const char sFlying[] = "Flying";
const char sJumping[] = "Jumping";
const char sGettingUp[] = "GettingUp";

Freefall::Freefall(Humanoid* humanoid)
	: Base(humanoid, 300.0f, 50.0f), torsoFriction(0.0f), headFriction(0.0f)
{
	Humanoid::event_FreeFalling.fire(humanoid, true);
	if (humanoid->getHead()) {
		headFriction = humanoid->getHead()->getFriction();
		humanoid->getHead()->setFriction(0.0f);
	}
	if (humanoid->getTorso()) {
		torsoFriction = humanoid->getTorso()->getFriction();
		humanoid->getTorso()->setFriction(0.0f);
	}
}

Freefall::~Freefall()
{
	Humanoid::event_FreeFalling.fire(getHumanoid(), false);
	if (getHumanoid()->getHead()) {
		Humanoid* owner = getHumanoid();
		owner->getHead()->setFriction(headFriction);
	}
	if (getHumanoid()->getTorso()) {
		Humanoid* owner = getHumanoid();
		owner->getTorso()->setFriction(torsoFriction);
	}
}

void Freefall::onStep(float dt, Controller* controller)
{
	desiredYRotationalVelocity = controller->getValue(Controller::RIGHT_LEFT_INPUT) * 6.0f;
	desiredVelocity = computeWalkVelocity();
}

__declspec(noinline) Flying::Flying(Humanoid* humanoid)
	: Base(humanoid, 300.0f, 50.0f)
{
}

__declspec(noinline) void Flying::onComputeForce(float dt)
{
}

Jumping::Jumping(Humanoid* humanoid)
	: Base(humanoid)
{
	value0c = 0.5f;
	Humanoid::event_Jumping.fire(humanoid, true);
}

Jumping::~Jumping()
{
	Humanoid::event_Jumping.fire(getHumanoid(), false);
}

extern float freefallYawLimitGain;                       // 00962aa8 (analog name)

void Freefall::onComputeForce(float dt)
{
	Balancing::onComputeForce(dt);
	Body* body = getHumanoid()->getRootBody();
	if (!body)
		return;
	float torqueY;
	{
		G3D::Vector3 iBody = Math::toDiagonal(body->getBranchIBody());
		torqueY = (desiredYRotationalVelocity - body->getVelocity().rotational.y) * iBody.y * 7500.0f;
	}
	torqueY -= body->getBranchTorque().y;
	float maxTorqueY;
	{
		G3D::Vector3 iBody = Math::toDiagonal(body->getBranchIBody());
		maxTorqueY = iBody.y * freefallYawLimitGain;
	}
	body->accumulateTorque(G3D::Vector3(0.0f, G3D::clamp(torqueY, -maxTorqueY, maxTorqueY), 0.0f));
	G3D::Vector3 accel = (desiredVelocity - body->getBranchVelocity().linear) * 1250.0f;
	G3D::Vector3 clamped = accel.clamp(minMoveForce(), maxMoveForce());
	float mass = body->getBranchMass();
	body->accumulateForceAtBranchCofm(G3D::Vector3(clamped.x * mass, 0.0f, clamped.z * mass));
}

GettingUp::GettingUp(Humanoid* humanoid)
	: Base(humanoid, 5000.0f, 300.0f)
{
	Humanoid::event_GettingUp.fire(getHumanoid(), true);
}

GettingUp::~GettingUp()
{
	Humanoid::event_GettingUp.fire(getHumanoid(), false);
}

}
template<> const Name& Named<HUMAN::Balancing, HUMAN::sFreefall>::getName() const { return Name::declare<HUMAN::sFreefall>(); }
template<> const Name& Named<HUMAN::Balancing, HUMAN::sFlying>::getName() const { return Name::declare<HUMAN::sFlying>(); }
template<> const Name& Named<HUMAN::Flying, HUMAN::sJumping>::getName() const { return Name::declare<HUMAN::sJumping>(); }
template<> const Name& Named<HUMAN::Balancing, HUMAN::sGettingUp>::getName() const { return Name::declare<HUMAN::sGettingUp>(); }
}

template class RBX::Reflection::SignalDescImpl<1,void __cdecl(bool)>;

template void RBX::Name::callDoDeclare<RBX::HUMAN::sFlying>();
template void RBX::Name::callDoDeclare<RBX::HUMAN::sFreefall>();
template void RBX::Name::callDoDeclare<RBX::HUMAN::sJumping>();
template void RBX::Name::callDoDeclare<RBX::HUMAN::sGettingUp>();
