// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define NATIVE_HUMANOID2008_DONOR_CONNECTOR
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/PartInstance.h"
#include "humanoid/HumanoidState.h"
#include "humanoid/Humanoid2008.h"
#include "v8world/World.h"
#include "util/Velocity.h"

namespace RBX
{
	namespace HUMAN
	{
		Velocity HumanoidState::getFloorVelocity(float dt)
		{
			PartInstance* part = floorPart.get();
			Primitive* prim = part ? part->getPrimitive() : NULL;
			if (prim) {
				World* world = humanoid->getWorld();
				Velocity v = prim->getBody()->getPV().velocityAtPoint(floorTouchInWorld);
				float t = world->throttlePercentage;
				v.linear *= t; v.rotational *= t; return v;
			}
			return Velocity::zero();
		}

	}
}
