// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <AppDraw/HitTest.h>
#include "G3D/CollisionDetection.h"
#include "G3D/AABox.h"
#include "G3D/Capsule.h"
#include "G3D/Sphere.h"
#include <G3D/Vector3.h>

namespace RBX
{
	float HitTest::distanceToHandleRadius(const G3D::Vector3& a, const G3D::Vector3& b)
	{
		float distance = (a - b).magnitude();
		float result = 0.5f;
		if (distance > 28.66242027282715f)
			result = distance * 0.017444444820284843f;
		return result;
	}

	bool HitTest::hitTestBox(
	    const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		G3D::Vector3 halfRealSize = part.gridSize * gridToReal * 0.5;
		return G3D::CollisionDetection::collisionLocationForMovingPointFixedAABox(rayInPartCoords.origin,
		    rayInPartCoords.direction, G3D::AABox(-halfRealSize, halfRealSize), hitPointInPartCoords);
	}

	bool HitTest::hitTestBall(
	    const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		float radius = part.gridSize.x * gridToReal * 0.5;
		return G3D::CollisionDetection::collisionTimeForMovingPointFixedSphere(rayInPartCoords.origin,
		           rayInPartCoords.direction, G3D::Sphere(G3D::Vector3::ZERO3, radius),
		           hitPointInPartCoords) != G3D::inf();
	}

	bool HitTest::hitTestCylinder(
	    const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		float radius = part.gridSize.z * gridToReal * 0.5;
		G3D::Vector3 p0(part.gridSize.x * gridToReal * 0.5, 0, 0);
		return G3D::CollisionDetection::collisionTimeForMovingPointFixedCapsule(rayInPartCoords.origin,
		           rayInPartCoords.direction, G3D::Capsule(G3D::Vector3::ZERO3, p0, radius),
		           hitPointInPartCoords) != G3D::inf();
	}

	bool HitTest::hitTest(
	    const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		switch (part.type)
		{
		case Part::BALL_PART:
			return hitTestBall(part, rayInPartCoords, hitPointInPartCoords, gridToReal);

		case Part::BLOCK_PART:
			return hitTestBox(part, rayInPartCoords, hitPointInPartCoords, gridToReal);

		case Part::CYLINDER_PART:
			return hitTestCylinder(part, rayInPartCoords, hitPointInPartCoords, gridToReal);
		}

		return false;
	}

	inline float moveHandleRadius(const G3D::Vector3& origin, const G3D::Vector3& point)
	{
		float distance = (origin - point).magnitude();
		float radius = 0.5f;
		if (distance > 0.5f / (3.14f / 180.0f))
			radius = distance * (3.14f / 180.0f);
		return radius;
	}
}
