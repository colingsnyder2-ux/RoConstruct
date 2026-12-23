// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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

#define Edge EdgeAlt
#define EdgeState EdgeStateAlt
#define UNDEFINED UNDEFINED_ALT
#define STEPPING STEPPING_ALT
#define SLEEPING SLEEPING_ALT
#define TOUCHING TOUCHING_ALT
#define TOUCHING_SLEEPING TOUCHING_SLEEPING_ALT
#define Joint JointAlt
#define RigidJoint RigidJointAlt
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

static RBX::Reflection::PropDescriptor<RBX::Motor, float> prop_MaxVelocity(
	"MaxVelocity",
	"Data",
	&RBX::Motor::getMaxVelocity,
	&RBX::Motor::setMaxVelocity,
	RBX::Reflection::PropertyDescriptor::STANDARD);

namespace RBX
{
	Motor::Motor(Joint* joint) : DescribedCreatable<Motor, JointInstance, sMotor>(joint) { }

	float Motor::getMaxVelocity() const
	{
		return static_cast<MotorJoint*>(joint)->maxVelocity;
	}

	void Motor::setMaxVelocity(float value)
	{
		if (value != getMaxVelocity())
		{
			static_cast<MotorJoint*>(joint)->maxVelocity = value;
			raisePropertyChanged(prop_MaxVelocity);
		}
	}
}
