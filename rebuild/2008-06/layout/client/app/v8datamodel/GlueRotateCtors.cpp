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
