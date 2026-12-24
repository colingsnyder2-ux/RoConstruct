// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "humanoid/HumanoidStates1.h"
#include "humanoid/Humanoid2008.h"
#include <G3D/Vector3.h>
#include <G3D/g3dmath.h>
#include <algorithm>
#include "util/Velocity.h"
#include "v8world/Primitive2008.h"
#include "v8kernel/KernelIndex.h"
#include "humanoid/HumanoidStates2.h"
#include "AppUnit664/HumanoidForceLimits.h"

namespace RBX
{
	namespace HUMAN
	{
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

	}
}

namespace RBX
{
	class Body;

}

#define NATIVE_HUMANOID_UNIT_CONNECTOR

namespace RBX
{
	namespace HUMAN
	{
		// 0066e6a0

		// 00666550

	}
}
