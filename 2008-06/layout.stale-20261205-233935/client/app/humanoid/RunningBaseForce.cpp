// =============================================================================
// RunningBaseForce.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/RunningBaseForce.cpp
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

#include <G3D/Vector3.h>
#include <G3D/g3dmath.h>
#include <algorithm>
#include "util/Velocity.h"
#include "v8kernel/Body2008.h"
#include "v8world/Primitive2008.h"
#include "v8kernel/KernelIndex.h"
#include "humanoid/HumanoidStates1.h"
#include "humanoid/HumanoidStates2.h"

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
#include "AppUnit664/HumanoidForceLimits.h"

namespace RBX
{
namespace HUMAN
{

void Balancing::onComputeForce(float dt)
{
	Body* torsoBody = getHumanoid()->getTorsoBody();
	if (!torsoBody)
		return;
	Body* rootBody = getHumanoid()->getRootBody();
	if (!rootBody)
		return;

	G3D::Vector3 up = torsoBody->getCoordinateFrame().rotation.getColumn(1);
	G3D::Vector3 axis = G3D::Vector3::unitY().cross(up);
	G3D::Vector3 angVel = torsoBody->getVelocity().rotational;
	G3D::Vector3 oldTorque = rootBody->getBranchTorque();

	const G3D::CoordinateFrame& frame = rootBody->getCoordinateFrame();
	G3D::Vector3 axisBody = frame.vectorToObjectSpace(axis);
	G3D::Vector3 angVelBody = frame.vectorToObjectSpace(angVel);
	G3D::Vector3 torqueBody = frame.vectorToObjectSpace(oldTorque);

	G3D::Vector3 desiredTorque = (-kP * rootBody->getBranchIBody()) * axisBody;
	G3D::Vector3 newTorque = torqueBody + desiredTorque;
	G3D::Vector3 iBody = Math::toDiagonal(rootBody->getBranchIBody());
	for (int i = 0; i < 3; i += 2) {
		if (fabs(desiredTorque[i] - torqueBody[i]) < iBody[i] * 4000.0f)
			newTorque[i] = desiredTorque[i];
	}
	newTorque -= (iBody * kD) * angVelBody;

	rootBody->accumulateTorque(frame.vectorToWorldSpace(newTorque) - oldTorque);
}

void RunningBase::onComputeForce(float dt)
{
	Balancing::onComputeForce(dt);

	Body* torsoBody = getHumanoid()->getTorsoBody();
	if (!torsoBody)
		return;
	Body* rootBody = getHumanoid()->getRootBody();
	if (!rootBody)
		return;

	const Velocity& velocity = rootBody->getVelocity();
	float torqueY = (getHumanoid()->getWalkRotationalVelocity() * 4.0f + desiredYRotation + floorRotationalVelocity - velocity.rotational.y)
		* rootBody->getBranchIBodyV3().y * 7500.0f;
	torqueY -= rootBody->getBranchTorque().y;
	float maxTorqueY = rootBody->getBranchIBodyV3().y * 160000.0f;
	torqueY = G3D::clamp(torqueY, -maxTorqueY, maxTorqueY);
	rootBody->accumulateTorque(G3D::Vector3(0.0f, torqueY, 0.0f));

	Primitive* floorPrimitive = getFloorPrimitive();
	float mass;
	if (!floorPrimitive) {
		mass = rootBody->getBranchMass();
	} else {
		mass = std::min(rootBody->getBranchMass(), floorPrimitive->getBody()->getRoot()->getBranchMass());
		if (desiredAltitude != 0.0f) {
			float altitudeAccel = (desiredAltitude - torsoBody->getPos().y) * 10000.0f - rootBody->getVelocity().linear.y * 1250.0f;
			if (altitudeAccel > 0.0f) {
				float currentAccel = rootBody->getBranchForce().y / rootBody->getBranchMass();
				if (currentAccel < altitudeAccel) {
					float upForce = std::min(altitudeAccel - currentAccel, maxMoveForce().y) * mass;
					rootBody->accumulateForceAtBranchCofm(G3D::Vector3(0.0f, upForce, 0.0f));
					floorPrimitive->getBody()->accumulateForce(G3D::Vector3(0.0f, -upForce, 0.0f), floorTouchInWorld);
				}
			}
		}
	}

	G3D::Vector3 targetVelocity = floorVelocity + desiredVelocity;
	const Velocity& branchVelocity = rootBody->getBranchVelocity();
	G3D::Vector3 currentAccel = rootBody->getBranchForce() / rootBody->getBranchMass();
	G3D::Vector3 desiredAccel = (targetVelocity - branchVelocity.linear) * 1250.0f;
	desiredAccel.y = desiredVelocity.y > 0.0f ? (desiredVelocity.y - branchVelocity.linear.y) * 1250.0f : currentAccel.y;
	G3D::Vector3 deltaAccel = desiredAccel - currentAccel;
	G3D::Vector3 clampedAccel = deltaAccel.clamp(minMoveForce(), maxMoveForce());
	G3D::Vector3 force = clampedAccel * mass;
	if (floorPrimitive) {
		float friction = floorPrimitive->getFriction();
		if (friction < 0.3f) {
			float scale = friction * friction;
			force.x *= scale;
			force.z *= scale;
		}
	}
	rootBody->accumulateForceAtBranchCofm(force);
	if (floorPrimitive)
		floorPrimitive->getBody()->accumulateForce(-force, floorTouchInWorld);
}

void Jumping::onComputeForce(float dt)
{
	Flying::onComputeForce(dt);
	if (flag11)
		return;
	Body* body = getHumanoid()->getRootBody();
	if (!body) {
		flag11 = true;
		return;
	}
	float jumpForce = (50.0f - body->getVelocity().linear.y) * 5000.0f;
	if (jumpForce <= 0.0f) {
		flag11 = true;
		return;
	}
	if (getFloorPrimitive()) {
		Body* floorRoot = getFloorPrimitive()->getBody()->getRoot();
		float lift = std::min(body->getBranchMass(), floorRoot->getBranchMass()) * jumpForce;
		const float& currentY = body->getBranchForce().y;
		if (lift > currentY) {
			float delta = lift - currentY;
			body->accumulateForceAtBranchCofm(G3D::Vector3(0.0f, delta, 0.0f));
			floorRoot->accumulateForce(G3D::Vector3(0.0f, -delta, 0.0f), floorTouchInWorld);
		}
	}
}

}
}
