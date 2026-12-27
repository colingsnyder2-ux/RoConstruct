// Freefall.cpp
// Humanoid airborne states: freefall, jumping and getting up.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "util/NativeContentProvider.h"
#include "v8datamodel/PartInstance.h"
#include "humanoid/Humanoid2008.h"
#include "humanoid/HumanoidStates2.h"
#include "AppUnit664/HumanoidForceLimits.h"
#include "v8world/ClumpStage2008.h"

namespace RBX
{
	class Body;

	namespace HUMAN
	{
		const char sFreefall[] = "Freefall";
		const char sJumping[] = "Jumping";
		const char sGettingUp[] = "GettingUp";

		// Fires FreeFalling and drops head and torso friction to zero.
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

		// Fires FreeFalling off and restores head and torso friction.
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

		static __forceinline void accumulateReaction(SimBody* simBody, const G3D::Vector3& force, const G3D::Vector3& position)
		{
			if (simBody)
				simBody->accumulateForce(force, position);
		}

		// Pushes the body upward off the floor until it reaches jump speed, with a reaction on the floor.
		void Jumping::onComputeForce(float dt)
		{
			Flying::onComputeForce(dt);
			if (flag11)
				return;

			Body* body = getHumanoid()->getRootBody();
			if (!body)
			{
				flag11 = true;
				return;
			}
			float upwardForce = (50.0f - body->getVelocity().linear.y) * 5000.0f;
			if (upwardForce <= 0.0f)
			{
				flag11 = true;
				return;
			}
			if (!getFloorPrimitive())
				return;
			Body* floorBody = getFloorPrimitive()->getBody()->getRoot();
			dt = floorBody->getBranchMass();
			float mass = body->getBranchMass();
			dt = std::min(mass, dt) * upwardForce;
			float& force = dt;
			const float& branchForce = body->getBranchForce().y;
			if (force > branchForce)
			{
				force -= branchForce;
				G3D::Vector3 lift(0.0f, force, 0.0f);
				body->accumulateForceAtBranchCofm(lift);
				SimBody* floorSimBody = floorBody->getRootSimBody();
				lift.x = 0.0f;
				lift.y = -force;
				lift.z = 0.0f;
				if (floorSimBody)
					floorSimBody->accumulateForce(lift, floorTouchInWorld);
			}
		}

		// Turns and steers the falling body toward the desired velocity, with clamped torque and force.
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
}
