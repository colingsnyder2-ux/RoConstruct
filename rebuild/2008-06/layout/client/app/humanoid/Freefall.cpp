// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "util/NativeContentProvider.h"
#include "v8datamodel/PartInstance.h"
#include "v8kernel/Connector2008.h"

namespace RBX
{
	class Body;
}

#define NATIVE_HUMANOID_UNIT_CONNECTOR
#include "humanoid/Humanoid2008.h"
#include "humanoid/HumanoidStates2.h"
#include "AppUnit664/HumanoidForceLimits.h"
#include "v8world/ClumpStage2008.h"
#include "v8world/SleepStage2008.h"

namespace RBX
{
	namespace HUMAN
	{
		const char sFreefall[] = "Freefall";
		const char sFlying[] = "Flying";
		const char sJumping[] = "Jumping";
		const char sGettingUp[] = "GettingUp";

		Freefall::Freefall(Humanoid* humanoid) : Base(humanoid, 300.0f, 50.0f), torsoFriction(0.0f), headFriction(0.0f)
		{
			Humanoid::event_FreeFalling.fire(humanoid, true);
			if (humanoid->getHead())
			{
				headFriction = humanoid->getHead()->getFriction();
				humanoid->getHead()->setFriction(0.0f);
			}
			if (humanoid->getTorso())
			{
				torsoFriction = humanoid->getTorso()->getFriction();
				humanoid->getTorso()->setFriction(0.0f);
			}
		}

		Freefall::~Freefall()
		{
			Humanoid::event_FreeFalling.fire(getHumanoid(), false);
			if (getHumanoid()->getHead())
			{
				Humanoid* owner = getHumanoid();
				owner->getHead()->setFriction(headFriction);
			}
			if (getHumanoid()->getTorso())
			{
				Humanoid* owner = getHumanoid();
				owner->getTorso()->setFriction(torsoFriction);
			}
		}

		void Freefall::onStep(float dt, Controller* controller)
		{
			desiredYRotationalVelocity = controller->getValue(Controller::RIGHT_LEFT_INPUT) * 6.0f;
			desiredVelocity = computeWalkVelocity();
		}

		// Jumping's constructor 00667c40 calls 006674b0 and its onComputeForce 00667a40 calls 0070bdf0:
		// Flying was a separate translation unit in the original. noinline keeps that boundary here.
		__declspec(noinline) Flying::Flying(Humanoid* humanoid) : Base(humanoid, 300.0f, 50.0f) {}

		__declspec(noinline) void Flying::onComputeForce(float dt) {}

		Jumping::Jumping(Humanoid* humanoid) : Base(humanoid)
		{
			value0c = 0.5f;
			Humanoid::event_Jumping.fire(humanoid, true);
		}

		Jumping::~Jumping()
		{
			Humanoid::event_Jumping.fire(getHumanoid(), false);
		}

		__forceinline G3D::Vector3 clampAcceleration(
		    const G3D::Vector3& low, const G3D::Vector3& high, const G3D::Vector3& value)
		{
			return value.clamp(low, high);
		}

		void Freefall::onComputeForce(float dt)
		{
			Balancing::onComputeForce(dt);
			Body* body = getHumanoid()->getRootBody();
			if (body)
			{
				float torqueY;
				{
					G3D::Vector3 iBody = Math::toDiagonal(body->getBranchIBody());
					torqueY = (desiredYRotationalVelocity - body->getVelocity().rotational.y) * iBody.y * 7500.0f;
				}
				torqueY -= body->getBranchTorque().y;
				float maxTorqueY;
				{
					G3D::Vector3 iBody = Math::toDiagonal(body->getBranchIBody());
					maxTorqueY = iBody.y * 120000.0f;
				}
				torqueY = G3D::clamp(torqueY, -maxTorqueY, maxTorqueY);
				body->accumulateTorque(G3D::Vector3(0.0f, torqueY, 0.0f));
				G3D::Vector3 accel = (desiredVelocity - body->getBranchVelocity().linear) * 1250.0f;
				G3D::Vector3 clamped = clampAcceleration(minMoveForce(), maxMoveForce(), accel);
				G3D::Vector3 force = clamped * body->getBranchMass();
				force.y = 0.0f;
				body->accumulateForceAtBranchCofm(force);
			}
		}

		GettingUp::GettingUp(Humanoid* humanoid) : Base(humanoid, 5000.0f, 300.0f)
		{
			Humanoid::event_GettingUp.fire(getHumanoid(), true);
		}

		GettingUp::~GettingUp()
		{
			Humanoid::event_GettingUp.fire(getHumanoid(), false);
		}
	}

	template<>
	const Name& Named<HUMAN::Balancing, HUMAN::sFreefall>::getName() const
	{
		return Name::declare<HUMAN::sFreefall>();
	}

	template<>
	const Name& Named<HUMAN::Balancing, HUMAN::sFlying>::getName() const
	{
		return Name::declare<HUMAN::sFlying>();
	}

	template<>
	const Name& Named<HUMAN::Flying, HUMAN::sJumping>::getName() const
	{
		return Name::declare<HUMAN::sJumping>();
	}

	template<>
	const Name& Named<HUMAN::Balancing, HUMAN::sGettingUp>::getName() const
	{
		return Name::declare<HUMAN::sGettingUp>();
	}

	IStage::StageType ClumpStage::getStageType()
	{
		return CLUMP_STAGE;
	}

	IStage::StageType SleepStage::getStageType()
	{
		return SLEEP_STAGE;
	}
}

#pragma float_control(precise, off, push)

struct Vector3
{
	float x, y, z;
};

__forceinline const float& minimum(const float& a, const float& b)
{
	return b < a ? b : a;
}

struct ForceReceiver
{
	void apply(const Vector3*, const Vector3*);
};

struct BodyLink
{
	char reserved[0x2c];
	ForceReceiver* receiver;
};

struct MassSource
{
	float getMass();
};

struct Body
{
	char reserved0[0x10];
	BodyLink* link;
	char reserved1[0x14];
	MassSource* massSource;
	char reserved2[0x60];
	float mass;
	char reserved3[0x38];
	float height;

	const void* get();
	const Vector3* getVelocity();
	void apply(const Vector3*);
};

struct Owner
{
	Body* getBody();
};

struct BodyHolder
{
	char reserved[0x10];
	Body* body;
};

struct Character
{
	char reserved[0xa0];
	BodyHolder* holder;
};

struct Jumping
{
	char reserved0[0x11];
	unsigned char finished;
	char reserved1[0x1a];
	Vector3 position;

	void baseUpdate(float);
	Owner* getOwner();
	Character* getCharacter();
	void update(float);
};

void Jumping::update(float dt)
{
	baseUpdate(dt);
	if (finished)
		return;

	Body* body = getOwner()->getBody();
	float amount;
	if (!body)
		goto finish;

	body->get();
	amount = (50.0f - body->height) * 5000.0f;
	if (amount <= 0.0f)
	{
	finish:
		finished = 1;
		return;
	}

	if (!getCharacter())
		return;

	Body* other = getCharacter()->holder->body;
	dt = other->massSource ? other->massSource->getMass() : other->mass;

	float mass = body->massSource ? body->massSource->getMass() : body->mass;
	dt = minimum(mass, dt) * amount;

	const float& vertical = body->getVelocity()->y;
	if (dt > vertical)
	{
		dt -= vertical;
		Vector3 force;
		force.x = 0.0f;
		force.y = dt;
		force.z = 0.0f;
		body->apply(&force);

		ForceReceiver* receiver = other->link->receiver;
		force.x = 0.0f;
		force.y = -dt;
		force.z = 0.0f;
		if (receiver)
			receiver->apply(&force, &position);
	}
}
