// Pair.cpp
// Contact geometry between body features: normal, contact point and overlap distance.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8kernel/Pair.h"
#include "v8kernel/Body.h"

namespace RBX
{
	// Adds a force at a world point, with the matching torque about the center.
	inline void SimBody::accumulateForce(const G3D::Vector3& _force, const G3D::Vector3& worldPos)
	{
		updateIfDirty();
		force += _force;
		torque += (worldPos - pv.position.translation).cross(_force);
	}
}

#include "v8kernel/Point.h"
namespace RBX
{
	// Starts with no bodies or offsets.
	GeoPair::GeoPair()
	{
		body0 = NULL;
		body1 = NULL;
		offset0 = NULL;
		offset1 = NULL;
	}

	// Splits the relative velocity at the contact into normal and sideways parts.
	void GeoPair::computeNormalPerpVel(float& normalVel, G3D::Vector3& perpVel, const PairParams& _params)
	{
		G3D::Vector3 body0Velocity = body0->getPVUnsafe().linearVelocityAtPoint(_params.position);
		G3D::Vector3 body1Velocity = body1->getPVUnsafe().linearVelocityAtPoint(_params.position);
		body1Velocity -= body0Velocity;

		float body1VelDot = _params.normal.dot(body1Velocity);
		normalVel = body1VelDot;
		G3D::Vector3 normalVelMul = _params.normal * body1VelDot;
		perpVel = body1Velocity - normalVelMul;
	}

	void GeoPair::forceToBodies(const G3D::Vector3& _force, const G3D::Vector3& _position)
	{
		body0->accumulateForce(-_force, _position);
		body1->accumulateForce(_force, _position);
	}

	// Computes contact data for two balls.
	void GeoPair::computeBallBall(PairParams& _params)
	{
		const PV& body0PV = body0->getPVUnsafe();
		const PV& body1PV = body1->getPVUnsafe();

		const G3D::Vector3& body0Trans = body0PV.position.translation;
		const G3D::Vector3& body1Trans = body1PV.position.translation;

		_params.normal = body1Trans - body0Trans;
		_params.length = _params.normal.unitize() - pairData.radiusSum;
		_params.position = _params.normal * pairData.radius0 + body0Trans;
	}

	// Computes contact data for a ball against a corner point.
	void GeoPair::computeBallPoint(PairParams& _params)
	{
		const G3D::Vector3& pos0 = body0->getPVUnsafe().position.translation;
		const G3D::CoordinateFrame& coord1 = body1->getPVUnsafe().position;

		_params.position = coord1.pointToWorldSpace(*offset1);
		_params.normal = _params.position - pos0;
		_params.length = _params.normal.unitize() - pairData.radius0;
	}

	// Computes contact data for a ball against an edge.
	void GeoPair::computeBallEdge(PairParams& _params)
	{
		const G3D::Vector3& pos0 = body0->getPVUnsafe().position.translation;
		const G3D::CoordinateFrame& coord1 = body1->getPVUnsafe().position;

		G3D::Vector3 edgePoint = coord1.pointToWorldSpace(*offset1);
		G3D::Vector3 edge = Math::getWorldNormal(pairData.normalID1, coord1);
		G3D::Vector3 delta = edgePoint - pos0;

		_params.normal = delta - edge * delta.dot(edge);
		_params.position = pos0 + _params.normal;
		_params.length = _params.normal.unitize() - pairData.radius0;
	}

	// Computes contact data for a ball against a face plane.
	void GeoPair::computeBallPlane(PairParams& _params)
	{
		const G3D::Vector3& pos0 = body0->getPVUnsafe().position.translation;
		const G3D::CoordinateFrame& coord1 = body1->getPVUnsafe().position;
		G3D::Vector3 planePoint = coord1.pointToWorldSpace(*offset1);

		_params.normal = -Math::getWorldNormal(pairData.normalID1, coord1);

		G3D::Vector3 delta = planePoint - pos0;
		G3D::Vector3 toPlane = _params.normal * delta.dot(_params.normal);

		_params.position = pos0 + toPlane;
		_params.length = toPlane.magnitude() - pairData.radius0;
	}

	// Computes contact data for a corner point against a face plane.
	void GeoPair::computePointPlane(RBX::PairParams& _params)
	{
		_params.position = body0->getPVUnsafe().position.pointToWorldSpace(*offset0);
		const G3D::CoordinateFrame& body1PV = body1->getPVUnsafe().position;
		G3D::Vector3 body1worldSpace = body1PV.pointToWorldSpace(*offset1);
		_params.normal = -Math::getWorldNormal(pairData.normalID1, body1PV);
		_params.length = _params.normal.dot(body1worldSpace - _params.position);
	}

	// Limits a value's magnitude while keeping its sign.
	__forceinline float clampMagnitude(float d, float max)
	{
		if (fabs(d) > max)
			return max * Math::sign(d);

		return d;
	}

	// Computes where an edge crosses another along a plane and how deep it is.
	void GeoPair::computeEdgeEdgePlane(RBX::PairParams& _params)
	{
		const G3D::CoordinateFrame& body0PV = body0->getPVUnsafe().position;
		const G3D::CoordinateFrame& body1PV = body1->getPVUnsafe().position;

		//world space defines
		G3D::Vector3 body0worldSpace = body0PV.pointToWorldSpace(*offset0);
		G3D::Vector3 body1worldSpace = body1PV.pointToWorldSpace(*offset1);
		//normals
		G3D::Vector3 body0Normal = Math::getWorldNormal(pairData.normalID0, body0PV);
		G3D::Vector3 body1Normal = Math::getWorldNormal(pairData.normalID1, body1PV);
		//calcs
		G3D::Vector3 bodyWorldSpaceDelta = body1worldSpace - body0worldSpace;
		float bodyNormalDot = body0Normal.dot(body1Normal);
		float compareResult = 1.0f - bodyNormalDot * bodyNormalDot;
		_params.normal = -Math::getWorldNormal(pairData.planeID, body1PV.rotation);
		if (compareResult > 0.00001)
		{
			float body1Dot = -bodyWorldSpaceDelta.dot(body1Normal);
			float body0Dot = bodyWorldSpaceDelta.dot(body0Normal);
			float theSinner = (body0Dot + (bodyNormalDot * body1Dot)) / compareResult;
			theSinner = clampMagnitude(theSinner, 6.0f);
			_params.position = body0Normal * theSinner + body0worldSpace;
			_params.length = _params.normal.dot(body1worldSpace - _params.position);
		}
		else
		{
			_params.position = body0worldSpace;
			_params.length = 0.0;
		}
	}

	// Computes contact data from the closest points of two edges.
	void GeoPair::computeEdgeEdge(RBX::PairParams& _params)
	{
		const G3D::CoordinateFrame& body0coord = body0->getPVUnsafe().position;
		const G3D::CoordinateFrame& body1coord = body1->getPVUnsafe().position;

		//world space defines
		G3D::Vector3 body0worldSpace = body0coord.pointToWorldSpace(*offset0);
		G3D::Vector3 body1worldSpace = body1coord.pointToWorldSpace(*offset1);
		//normals
		G3D::Vector3 body0Normal = Math::getWorldNormal(pairData.normalID0, body0coord);
		G3D::Vector3 body1Normal = Math::getWorldNormal(pairData.normalID1, body1coord);
		//calcs
		G3D::Vector3 bodyWorldSpaceDelta = body1worldSpace - body0worldSpace;
		float bodyNormalDot = body0Normal.dot(body1Normal);
		float body0Dot = bodyWorldSpaceDelta.dot(body0Normal);
		float body1Dot = -bodyWorldSpaceDelta.dot(body1Normal);
		float compareResult = 1.0f - bodyNormalDot * bodyNormalDot;
		if (compareResult > 0.000001f)
		{
			float bodyDotCalc1 = (body0Dot + body1Dot * bodyNormalDot) * (1.0f / compareResult);
			float bodyDotCalc2 = (body1Dot + body0Dot * bodyNormalDot) * (1.0f / compareResult);
			const G3D::Vector3 body0NormalDotCalc = body0worldSpace + (body0Normal * bodyDotCalc1);
			const G3D::Vector3 body1NormalDotCalc = body1worldSpace + (body1Normal * bodyDotCalc2);
			_params.position = (body1NormalDotCalc + body0NormalDotCalc) * 0.5f;
			_params.normal = body0NormalDotCalc - body1NormalDotCalc;
			_params.length = -_params.normal.unitize();
		}
		else
		{
			_params.position = body0worldSpace;
			_params.normal = body0Normal;
			_params.length = 0.0f;
		}
	}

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
				mass += child->getBranchMass();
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
