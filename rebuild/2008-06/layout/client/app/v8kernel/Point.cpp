// Point.cpp
// A point fixed on a body that carries force from connectors.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8kernel/Point2008.h"

namespace RBX
{
	void Point::forceToBody()
	{
		body->accumulateForce(force, worldPos);
	}

	void Point::step()
	{
		worldPos = body->getPVUnsafe().position.pointToWorldSpace(localPos);
		force = G3D::Vector3::zero();
	}

	void Point::setWorldPos(const G3D::Vector3& _worldPos)
	{
		worldPos = _worldPos;
		localPos = body->getCoordinateFrame().pointToObjectSpace(worldPos);
	}

	Point::Point(Body* _body)
	    : numOwners(1),
	      body(_body ? _body : Body::getWorldBody()),
	      localPos(0, 0, 0),
	      worldPos(0, 0, 0),
	      force(0, 0, 0)
	{
	}
}
