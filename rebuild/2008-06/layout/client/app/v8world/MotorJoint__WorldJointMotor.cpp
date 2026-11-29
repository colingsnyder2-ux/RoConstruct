// =============================================================================
// MotorJoint__WorldJointMotor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/MotorJoint__WorldJointMotor.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8world/Joints2008.h"

namespace RBX
{
	MotorJoint::MotorJoint()
		: link(new RevoluteLink()),
		  currentAngle(0.0f),
		  maxVelocity(0.0f),
		  desiredAngle(0.0f)
	{
	}

	MotorJoint::~MotorJoint()
	{
		delete link;
	}

	void MotorJoint::setCurrentAngle(float value)
	{
		if (currentAngle != value)
		{
			currentAngle = value;
			if (getWorld())
				link->setJointAngle(value);
		}
	}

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
