// =============================================================================
// Motor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Motor.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#define Edge EdgeAlt
#define EdgeState EdgeStateAlt
#define UNDEFINED UNDEFINED_ALT
#define STEPPING STEPPING_ALT
#define SLEEPING SLEEPING_ALT
#define TOUCHING TOUCHING_ALT
#define TOUCHING_SLEEPING TOUCHING_SLEEPING_ALT
#define Joint JointAlt
#define RigidJoint RigidJointAlt
#include "v8world/Joint.h"
#include "v8world/RigidJoint.h"
#undef RigidJoint
#undef Edge
#undef EdgeState
#undef UNDEFINED
#undef STEPPING
#undef SLEEPING
#undef TOUCHING
#undef TOUCHING_SLEEPING
#undef Joint

#define NATIVE_IPIPELINED2008_DONOR
#include "v8world/Joints2008.h"
#include "v8datamodel/JointInstance.h"

extern "C" void _ReadWriteBarrier();
extern "C" double __cdecl fabs(double);

// INFERRED: the descriptor addresses 0097aae0 / 0097ab58 are the two PropDescriptor<Motor,float>
const float toleranceBase = 1.0f;   // INFERRED: binary constant at 00827494
extern const float toleranceScale;  // INFERRED: binary constant at 0083f6d4 (root_ref_bind)

namespace RBX
{

	float Motor::getCurrentAngle() const
	{
		return static_cast<MotorJoint*>(joint)->getCurrentAngle();
	}

	float Motor::getDesiredAngle() const
	{
		return static_cast<MotorJoint*>(joint)->desiredAngle;
	}

	static Reflection::PropDescriptor<Motor, float> prop_CurrentAngle(
		"CurrentAngle",
		"Data",
		&Motor::getCurrentAngle,
		&Motor::setCurrentAngle,
		Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<Motor, float> prop_DesiredAngle(
		"DesiredAngle",
		"Data",
		&Motor::getDesiredAngle,
		&Motor::setDesiredAngle,
		Reflection::PropertyDescriptor::STANDARD);

	void Motor::setCurrentAngle(float value)
	{
		MotorJoint* mj = static_cast<MotorJoint*>(joint);
		if (value != mj->getCurrentAngle())
		{
			mj->setCurrentAngle(value);
			raisePropertyChanged(prop_CurrentAngle);
		}
	}

	void Motor::setDesiredAngle(float value)
	{
		MotorJoint* mj = static_cast<MotorJoint*>(joint);
		float previous = mj->desiredAngle;
		_ReadWriteBarrier();
		if (value != previous && !(fabs(value - previous) <= (fabs(value) + toleranceBase) * toleranceScale))
		{
			mj->desiredAngle = value;
			raisePropertyChanged(prop_DesiredAngle);
		}
	}

} // namespace RBX
