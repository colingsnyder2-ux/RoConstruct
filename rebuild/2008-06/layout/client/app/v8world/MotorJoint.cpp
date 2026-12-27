// MotorJoint.cpp
// Motor joint: a revolute link driven toward a desired angle.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/Joints2008.h"
#include "v8world/Primitive2008.h"

#include "v8kernel/Body2008.h"

namespace RBX
{
	// True if both joint frames coincide in position and axis.
	bool MotorJoint::isAligned()
	{
		G3D::CoordinateFrame baseWorld = getPrimitive(0)->getCoordinateFrame() * jointCoord0;
		G3D::CoordinateFrame otherBaseWorld = getPrimitive(1)->getCoordinateFrame() * jointCoord1;

		if (Math::fuzzyEq(baseWorld.translation, otherBaseWorld.translation, 0.00001f))
		{
			if (Math::fuzzyEq(baseWorld.rotation.getColumn(2), otherBaseWorld.rotation.getColumn(2), 0.00001f))
				return true;
		}
		return false;
	}

	// Rebuilds the revolute link in the right parent-child order at the current angle.
	RBX::RevoluteLink* MotorJoint::resetLink()
	{
		int reversed = getPrimitive(1)->getBody()->getParent() != getPrimitive(0)->getBody();
		link->reset(reversed == 0 ? jointCoord0 : jointCoord1, reversed == 1 ? jointCoord0 : jointCoord1);
		link->setJointAngle(currentAngle);
		return link;
	}

	MotorJoint::MotorJoint() : link(new RevoluteLink()), currentAngle(0.0f), maxVelocity(0.0f), desiredAngle(0.0f) {}

	MotorJoint::~MotorJoint()
	{
		delete link;
	}

	// Sets the motor angle and updates the live link.
	void MotorJoint::setCurrentAngle(float value)
	{
		if (currentAngle != value)
		{
			currentAngle = value;
			if (getWorld())
				link->setJointAngle(value);
		}
	}

	// Turns toward the desired angle by at most the max velocity each step.
	void MotorJoint::stepUi(int uiStepId)
	{
		float velocity = fabs(maxVelocity);
		float delta = desiredAngle - currentAngle;
		if (fabs(delta) < velocity)
			setCurrentAngle(desiredAngle);
		else if (delta > 0.0f)
			setCurrentAngle(currentAngle + velocity);
		else
			setCurrentAngle(currentAngle - velocity);
	}
}
