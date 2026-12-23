// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/Ball2008.h"
#include "util/Math.h"

namespace RBX
{
	G3D::Matrix3 Ball::getMoment(float mass) const
	{
		return getMomentSolid(mass);
	}
}
