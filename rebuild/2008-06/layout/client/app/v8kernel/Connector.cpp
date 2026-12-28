// Connector.cpp
// Physics connectors: spring, rotation, contact and breakable joint forces.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8kernel/Connector2008.h"

namespace RBX
{
	// Applies spring force between two points and breaks past the force limit.
	void PointToPointBreakConnector::computeForce(const float dt, bool throttling)
	{
		if (!broken)
		{
			const G3D::Vector3& force = (point1->getWorldPos() - point0->getWorldPos()) * -k;
			broken = Math::taxiCabMagnitude(force) > breakForce;
			point0->accumulateForce(-force);
			point1->accumulateForce(force);
		}
	}

	bool ContactConnector::isGeoPairWithinTolerance()
	{
		return geoPair.isWithinPointPlaneTolerance();
	}

	// Computes the hinge axis, current angle and angular speed between the two bodies.
	void RotateConnector::computeParams(G3D::Vector3& normal, float& rotation, float& rotVel)
	{
		G3D::Vector3 ray0base0_delta = ray0->getWorldPos() - base0->getWorldPos();
		normal = ray0base0_delta;
		normal.unitize();
		G3D::Vector3 ref0base0_delta = ref0->getWorldPos() - base0->getWorldPos();
		G3D::Vector3 ref1base0_delta = ref1->getWorldPos() - base0->getWorldPos();

		float funnyCalculation1 = normal.dot(ref0base0_delta);
		float funnyCalculation2 = normal.dot(ref1base0_delta);

		G3D::Vector3 ref0base0_delta_funny = ref0base0_delta - (normal * funnyCalculation1);
		G3D::Vector3 ref1base0_delta_funny = ref1base0_delta - (normal * funnyCalculation2);

		int oldWindings = windings;

		float tripleProdThing = ref0base0_delta_funny.cross(ref1base0_delta_funny).dot(normal);
		float dotThing = ref1base0_delta_funny.dot(ref0base0_delta_funny);

		float result = atan2(tripleProdThing, dotThing);

		if (lastRotation > G3D::halfPi())
		{
			if (result < -G3D::halfPi())
				windings = oldWindings + 1;
		}
		else if (lastRotation < -G3D::halfPi())
		{
			if (result > G3D::halfPi())
				windings = oldWindings - 1;
		}

		rotation = windings * Math::twoPi() + result;
		rotVel = rotation - (Math::twoPi() * oldWindings + lastRotation);
		lastRotation = result;
	}

	// Applies motor torque toward the goal angle.
	void RotateConnector::computeForce(const float dt, bool throttling)
	{
		G3D::Vector3 normal;
		float rotation;
		float rotVel;
		computeParams(normal, rotation, rotVel);

		float currentGoal = kernelInput.setGoal(rotation);

		float torqueMagnitude = (currentGoal - rotation) * k;
		G3D::Vector3 torque = normal * torqueMagnitude;

		ref0->getBody()->accumulateTorque(-torque);
		ref1->getBody()->accumulateTorque(torque);
	}

	int ContactConnector::numActiveConnectors;
	int ContactConnector::numInactiveConnectors;

	// Returns the share of contact connectors in use and resets the counters.
	float ContactConnector::percentConnectorsActive()
	{
		int sum = numActiveConnectors + numInactiveConnectors;
		float answer = (sum == 0) ? -1.0f : (float)numActiveConnectors / sum;
		numActiveConnectors = 0;
		numInactiveConnectors = 0;
		return answer;
	}

	// Computes contact spring and friction forces when the two shapes overlap.
	void ContactConnector::computeForce(const float dt, bool throttling)
	{
		PairParams params;
		geoPair.computeLengthNormalPosition(params);

		if (params.length < 0.0f)
		{
			numActiveConnectors++;
			float normalVel;
			G3D::Vector3 perpVel;
			geoPair.computeNormalPerpVel(normalVel, perpVel, params);
			frictionOffset += dt * perpVel;

			float frictionSpring = k * 0.2f;
			float mag = frictionOffset.magnitude() * frictionSpring;
			float maxFriction = kFriction * forceMagLast;

			if (maxFriction < mag && mag > 0.00000001)
				frictionOffset *= (maxFriction / mag);

			frictionOffset -= params.normal * frictionOffset.dot(params.normal);

			float newThreshold;
			if (threshold != 0)
			{
				newThreshold = (threshold + 0.01f) * 0.999f - 0.01f;
			}
			else
			{
				if (firstApproach == 0)
					newThreshold = 0;
				else
					newThreshold = params.length;
			}
			threshold = newThreshold;

			float newFirstApproach;
			if (firstApproach != 0)
				newFirstApproach = (firstApproach + 0.01f) * 0.999f - 0.01f;
			else
				newFirstApproach = params.length;
			firstApproach = newFirstApproach;

			float kApplied = normalVel < 0 ? k : kNeg;
			float springForce = (firstApproach - params.length) * kApplied;
			forceMagLast = springForce;
			forceMagLast = params.length <= threshold ? forceMagLast : 0.0f;

			G3D::Vector3 frictionForce = frictionOffset * frictionSpring;
			G3D::Vector3 force = (forceMagLast * params.normal) - frictionForce;
			geoPair.forceToBodies(force, params.position);
		}
		else
		{
			numInactiveConnectors++;
			firstApproach = 0;
			threshold = 0;
			forceMagLast = 0;
		}
	}

	bool ContactConnector::canThrottle() const
	{
		return geoPair.getBody(0)->getCanThrottle() && geoPair.getBody(1)->getCanThrottle();
	}

	// Body::getCanThrottle (+0x30) of both bodies.

	// Sets contact stiffness and friction values and clears history.
	ContactConnector::ContactConnector(float _k, float _kNeg, float _kFriction) : geoPair()
	{
		k = _k;
		kNeg = _kNeg;
		kFriction = _kFriction;
		frictionOffset = G3D::Vector3::zero();
		firstApproach = 0;
		threshold = 0;
		forceMagLast = 0;
	}

	// Applies spring force and breaks when pulled apart along the face normal too hard.
	void NormalBreakConnector::computeForce(const float dt, bool throttling)
	{
		if (!broken)
		{
			const G3D::Vector3& worldNormal = Math::getWorldNormal(normalIdBody0, point0->getBody()->getPV().position);
			const G3D::Vector3& force = -k * (point1->getWorldPos() - point0->getWorldPos());
			float forceDot = force.dot(worldNormal);
			broken = -forceDot > breakForce;
			forceToPoints(force);
		}
	}

	Body* PointToPointBreakConnector::getBody(int i)
	{
		return i == 0 ? point0->getBody() : point1->getBody();
	}

	RotateConnector::RotateConnector(Point* base0, Point* ray0, Point* ref0, Point* ref1, float kValue, float armLength)
	    : k(kValue * armLength * armLength),
	      base0(base0),
	      ray0(ray0),
	      ref0(ref0),
	      ref1(ref1),
	      lastRotation(0.0f),
	      windings(0)
	{
	}

	Body* RotateConnector::getBody(int i)
	{
		return i == 0 ? ref0->getBody() : ref1->getBody();
	}

	// Spring energy 0.5 * k * |p1 - p0|^2.
	float PointToPointBreakConnector::potentialEnergy()
	{
		float distance = (point1->getWorldPos() - point0->getWorldPos()).length();
		return k * distance * distance * 0.5f;
	}

	// True if a point-plane pair is still within 0.02 of touching.
	bool GeoPair::isWithinPointPlaneTolerance()
	{
		if (geoPairType == POINT_PLANE_PAIR)
		{
			PairParams params;
			computePointPlane(params);
			return params.length < 0.02f;
		}
		return true;
	}
}
