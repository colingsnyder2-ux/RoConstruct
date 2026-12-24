// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Extents.h"
#include <G3D/Ray.h>
#include <G3D/Sphere.h>
#include <G3D/CollisionDetection.h>
#include <G3D/Vector3.h>

namespace RBX
{
	float moveHandleRadius(const G3D::Vector3&, const G3D::Vector3&);

	bool hitMoveHandlesInFrame(const Extents& box, const G3D::CoordinateFrame& frame, const G3D::Ray& ray,
	    G3D::Vector3& result, NormalId& face)
	{
		for (int i = 0; i < 6; ++i)
		{
			G3D::Vector3 center = box.faceCenter(static_cast<NormalId>(i));
			center += normalIdToVector3(static_cast<NormalId>(i)) * 3.f;
			G3D::Vector3 point = frame.pointToWorldSpace(center);
			float radius = moveHandleRadius(ray.origin, point);
			G3D::Vector3 hit;
			bool found = G3D::CollisionDetection::collisionTimeForMovingPointFixedSphere(
			                 ray.origin, ray.direction, G3D::Sphere(point, radius), hit) != G3D::inf();
			if (found)
			{
				face = static_cast<NormalId>(i);
				result = point;
				return true;
			}
		}
		return false;
	}

	bool hitMoveHandles(const Extents& box, const G3D::Ray& ray, G3D::Vector3& point, NormalId& face)
	{
		G3D::CoordinateFrame frame(box.center());
		Extents local = Extents::fromCenterCorner(G3D::Vector3::zero(), box.size() * 0.5f);
		return hitMoveHandlesInFrame(local, frame, ray, point, face);
	}

	// ---- END MoveHandleHit.cpp ----

	float moveHandleRadius(const G3D::Vector3& origin, const G3D::Vector3& point)
	{
		float distance = (origin - point).magnitude();
		float radius = 0.5f;
		if (distance > 0.5f / (3.14f / 180.0f))
			radius = distance * (3.14f / 180.0f);
		return radius;
	}
}

// ---- END MoveHandleRadius.cpp ----
