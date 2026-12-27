// Balancing.cpp
// Humanoid balancing force: applies torque that keeps the torso upright.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define NATIVE_PRIMITIVE_NATIVE_BODY
#undef _RELEASEASSERT
#include <math.h>
#include "humanoid/HumanoidStates1.h"
#include "humanoid/Humanoid2008.h"
#include "v8datamodel/PartInstance.h"
#include "v8kernel/Body2008.h"

namespace RBX
{
	namespace HUMAN
	{
		// Computes a damped corrective torque from torso tilt and spin and applies it to the root body.
		void Balancing::onComputeForce(float)
		{
			// INFERRED: three unused locals the original frame needs to match.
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
