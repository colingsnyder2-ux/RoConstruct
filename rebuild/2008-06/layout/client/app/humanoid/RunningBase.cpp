// RunningBase.cpp
// Humanoid running: forces that keep the body upright, at hip height and moving.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "humanoid/HumanoidStates1.h"
#include "v8world/Primitive.h"
#include "humanoid/Humanoid.h"

namespace RBX
{
	namespace HUMAN
	{
		G3D::Vector3 maxMoveForce();
		G3D::Vector3 minMoveForce();
		float kRunBaseTurnTorqueScale = 7500.0f;

		static G3D::Vector3 clampMove(
		    const G3D::Vector3& low, const G3D::Vector3& high, const G3D::Vector3& value)
		{
			return value.clamp(low, high);
		}

		static void accumulateReaction(
		    SimBody* simBody, const G3D::Vector3& force, const G3D::Vector3& position)
		{
			if (simBody)
				simBody->accumulateForce(force, position);
		}

		RunningBase::RunningBase(Humanoid* humanoid)
		    : Balancing(humanoid, 300.0f, 50.0f),
		      floorVelocity(0.0f, 0.0f, 0.0f),
		      floorRotationalVelocity(0.0f),
		      desiredVelocity(0.0f, 0.0f, 0.0f),
		      desiredYRotation(0.0f),
		      desiredAltitude(0.0f)
		{
			Humanoid::event_Running.fire(humanoid, 0.0f);
		}

		RunningBase::~RunningBase() {}

		float RunningBase::getIntendedRotationAboutYAxis() const
		{
			return desiredYRotation;
		}

		// Applies turn torque, height support and walk force, scaled down on low-friction floors.
		void RunningBase::onComputeForce(float dt)
		{
			Balancing::onComputeForce(dt);
			Body* torso = getHumanoid()->getTorsoBody();
			if (!torso)
				return;
			Body* root = getHumanoid()->getRootBody();
			if (!root)
				return;
			const Velocity& vel = root->getVelocity();
			float walkRotation = getHumanoid()->getWalkRotationalVelocity();
			float turnTorque = ((walkRotation * 4.0f + desiredYRotation) + floorRotationalVelocity - vel.rotational.y) *
			    root->getBranchIBodyV3().y * kRunBaseTurnTorqueScale;
			turnTorque -= root->getBranchTorque().y;
			float maxTorque = root->getBranchIBodyV3().y * 160000.0f;
			turnTorque = G3D::clamp(turnTorque, -maxTorque, maxTorque);
			root->accumulateTorque(G3D::Vector3(0, turnTorque, 0));
			Primitive* floor = getFloorPrimitive();
			float moveMass;
			if (!floor)
				moveMass = root->getBranchMass();
			else
			{
				float floorMass = floor->getBody()->getRoot()->getBranchMass();
				moveMass = std::min(root->getBranchMass(), floorMass);
				if (desiredAltitude != 0.0f)
				{
					const G3D::CoordinateFrame& torsoFrame = torso->getCoordinateFrame();
					const Velocity& rootVelocity = root->getVelocity();
					float altitudeAcceleration =
					    (desiredAltitude - torsoFrame.translation.y) * 10000.0f - rootVelocity.linear.y * 1250.0f;
					if (altitudeAcceleration > 0.0f)
					{
						const float currentAcceleration = root->getBranchForce().y / root->getBranchMass();
						if (currentAcceleration < altitudeAcceleration)
						{
							float upwardForce =
							    std::min(altitudeAcceleration - currentAcceleration, maxMoveForce().y) * moveMass;
							root->accumulateForceAtBranchCofm(G3D::Vector3(0, upwardForce, 0));
							SimBody* floorSimBody = floor->getBody()->getRootSimBody();
							accumulateReaction(floorSimBody, G3D::Vector3(0, -upwardForce, 0), floorTouchInWorld);
						}
					}
				}
			}
			float desiredX = desiredVelocity.x + floorVelocity.x;
			float desiredZ = desiredVelocity.z + floorVelocity.z;
			const Velocity& branchVelocity = root->getBranchVelocity();
			G3D::Vector3 currentAcceleration = root->getBranchForce() / root->getBranchMass();
			float accelX = (desiredX - branchVelocity.linear.x) * 1250.0f;
			float accelY = desiredVelocity.y > 0.0f ? (desiredVelocity.y - branchVelocity.linear.y) * 1250.0f
			                                        : currentAcceleration.y;
			float accelZ = (desiredZ - branchVelocity.linear.z) * 1250.0f;
			G3D::Vector3 limitedAcceleration =
			    clampMove(minMoveForce(), maxMoveForce(), G3D::Vector3(accelX, accelY, accelZ) - currentAcceleration);
			G3D::Vector3 force = limitedAcceleration * moveMass;
			if (floor)
			{
				float friction = floor->getFriction();
				if (friction < 0.3f)
				{
					float scale = friction * friction;
					force.x *= scale;
					force.z *= scale;
				}
			}
			root->accumulateForceAtBranchCofm(force);
			if (floor)
			{
				SimBody* floorSimBody = floor->getBody()->getRootSimBody();
				accumulateReaction(floorSimBody, -force, floorTouchInWorld);
			}
		}

		// Reads floor motion and walk input, setting target velocity and heading for the next force pass.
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
				desiredYRotation =
				    Math::radWrap(Math::getHeading(desiredVelocity) - humanoid->getTorsoHeading()) * 8.0f;
				if (floorFound)
				{
					float speed = desiredVelocity.length();
					desiredVelocity.x *= 0.7f;
					desiredVelocity.y = speed * 0.7f;
					desiredVelocity.z *= 0.7f;
				}
			}
		}
	}
}

#include <math.h>
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	namespace HUMAN
	{
		// Computes a damped corrective torque from torso tilt and spin and applies it to the root body.
		void Balancing::onComputeForce(float)
		{
			// INFERRED: three unused locals.
			float unused0 = 0;
			float unused1 = 0;
			float unused2 = 0;
			Body* torso = getHumanoid()->getTorsoBody();
			if (!torso)
				return;
			Body* root = getHumanoid()->getRootBody();
			if (!root)
				return;
			G3D::Vector3 yAxis = torso->getCoordinateFrame().rotation.getColumn(1);
			G3D::Vector3 tilt = G3D::Vector3::unitY().cross(yAxis);
			G3D::Vector3 angularVelocity = torso->getVelocity().rotational;
			G3D::Vector3 torque = root->getBranchTorque();
			const G3D::CoordinateFrame& rootFrame = root->getCoordinateFrame();
			const G3D::Vector3 localTilt = rootFrame.vectorToObjectSpace(tilt);
			G3D::Vector3 localAngularVelocity = rootFrame.vectorToObjectSpace(angularVelocity);
			G3D::Vector3 localTorque = rootFrame.vectorToObjectSpace(torque);
			G3D::Vector3 desiredTorque = (-kP * root->getBranchIBody()) * localTilt;
			G3D::Vector3 totalTorque = localTorque + desiredTorque;
			G3D::Vector3 inertia = RBX::Math::toDiagonal(root->getBranchIBody());
			for (int i = 0; i < 3; i += 2)
			{
				if (fabs(desiredTorque[i] - localTorque[i]) < inertia[i] * 4000.0f)
					totalTorque[i] = desiredTorque[i];
			}
			totalTorque -= kD * inertia * localAngularVelocity;
			G3D::Vector3 torqueWorld = root->getPVUnsafe().position.vectorToWorldSpace(totalTorque);
			G3D::Vector3 addedTorque = torqueWorld;
			addedTorque -= torque;
			root->accumulateTorque(addedTorque);
		}
	}
}

// INFERRED: a separate file in the original; Jumping (00667c40, 00667a40) calls both of these small bodies instead of
// inlining them.
#include "humanoid/HumanoidStates2.h"

namespace RBX
{
	namespace HUMAN
	{
		const char sFlying[] = "Flying";

		Flying::Flying(Humanoid* humanoid) : Base(humanoid, 300.0f, 50.0f) {}

		void Flying::onComputeForce(float dt) {}
	}
}
