// Ball.cpp
// Ball shape physics: inertia, volume, radius and ray hit test.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// Unit 00649130..006492bc (getMomentSolid, getGridVolume,
// onSetSize, hitTest).
#include "v8world/Ball2008.h"
#include "util/Math.h"
#include <G3D/Sphere.h>
#include <G3D/CollisionDetection.h>

namespace RBX
{
	// 005e7400

	// 00649130: the diagonal is written x, y, z from one product; Math::fromDiagonal 005ddbd0.
	G3D::Matrix3 Ball::getMomentSolid(float mass) const
	{
		G3D::Vector3 diagonal;
		diagonal.z = diagonal.y = diagonal.x = realRadius * realRadius * mass * 0.4f;
		return Math::fromDiagonal(diagonal);
	}

	// 00649170: radius = gridSize.x * 0.5f; radius^3 times 4/3 pi (one folded constant).
	float Ball::getGridVolume() const
	{
		float radius = gridSize.x * 0.5f;
		return radius * radius * radius * ((4.0f / 3.0f) * Math::pi());
	}

	// 00649190
	void Ball::onSetSize()
	{
		realRadius = gridSize.x * 0.5f;
	}

	// Ray tests the sphere and reports whether the ray starts inside it.
	// 006491a0
	bool Ball::hitTest(const G3D::Ray& rayInMe, G3D::Vector3& localHitPoint, bool& inside)
	{
		float distanceSquared = rayInMe.origin.squaredMagnitude();
		inside = distanceSquared <= realRadius * realRadius;

		G3D::Sphere sphere(G3D::Vector3::zero(), realRadius);
		return G3D::CollisionDetection::collisionTimeForMovingPointFixedSphere(
		           rayInMe.origin, rayInMe.direction, sphere, localHitPoint) != G3D::inf();
	}

	G3D::Matrix3 Ball::getMoment(float mass) const
	{
		return getMomentSolid(mass);
	}
}
