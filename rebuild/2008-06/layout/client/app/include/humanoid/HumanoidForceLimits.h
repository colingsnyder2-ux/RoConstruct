// HumanoidForceLimits.h
// Shared declarations of HumanoidForceLimits.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <G3D/Vector3.h>

namespace RBX
{
	namespace HUMAN
	{
		G3D::Vector3 maxMoveForce();   // 00666350 (analog name): (1000, 10000, 1000)
		G3D::Vector3 minMoveForce();   // 006663a0 (analog name): (-1000, 0, -1000)
	}
}
