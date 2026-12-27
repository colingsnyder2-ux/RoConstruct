// Cofm.cpp
// Cached center of mass, total mass and inertia of a body and its children.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8kernel/Body2008.h"

namespace RBX
{
	Cofm::Cofm(Body* body) : body(body), dirty(true), cofmInBody(G3D::Vector3(0.0f, 0.0f, 0.0f)) {}

	const float Cofm::getMass() const
	{
		updateIfDirty();
		return mass;
	}

	// Recomputes mass and center of mass from the body and its children when dirty.
	void Cofm::updateIfDirty() const
	{
		if (dirty)
		{
			mass = body->getMass();
			float bodyMass = body->getMass();
			G3D::Vector3 point = body->getPV().position.translation * bodyMass;
			for (int i = 0; i < body->numChildren(); i++)
			{
				Body* child = body->getChild(i);
				mass = mass + child->getBranchMass();
				point += child->getBranchCofmPos() * child->getBranchMass();
			}
			point = point / mass;
			const PV& bodyPV = body->getPV();
			cofmInBody = (point - bodyPV.position.translation) * bodyPV.position.rotation;
			G3D::Matrix3 IWorld = body->getIWorldAtPoint(point);
			for (int i = 0; i < body->numChildren(); i++)
				IWorld = IWorld + body->getChild(i)->getBranchIWorldAtPoint(point);
			moment = Math::momentToObjectSpace(IWorld, body->getPV().position.rotation);
			dirty = false;
		}
	}

	const G3D::Vector3& Cofm::getCofmInBody() const
	{
		updateIfDirty();
		return cofmInBody;
	}

	const G3D::Matrix3& Cofm::getMoment() const
	{
		updateIfDirty();
		return moment;
	}
}
