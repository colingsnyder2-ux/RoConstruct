// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define Edge EdgeAlt
#define EdgeState EdgeStateAlt
#define UNDEFINED UNDEFINED_ALT
#define STEPPING STEPPING_ALT
#define SLEEPING SLEEPING_ALT
#define TOUCHING TOUCHING_ALT
#define TOUCHING_SLEEPING TOUCHING_SLEEPING_ALT
#define Joint JointAlt
#define RigidJoint RigidJointAlt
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
// 004b2b80 ?create@Creator@?$FactoryProduct@VRotate@RBX@@VJointInstance@2@$1?sRotate@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@: explicit template instantiation
#include "util/RunStateOwner.h"
#include "util/Object.inl"

namespace RBX
{
	Glue::Glue(Joint* joint) : DescribedCreatable<Glue, JointInstance, sGlue>(joint) {}

	Glue::Glue() : DescribedCreatable<Glue, JointInstance, sGlue>(new GlueJoint()) {}

	Rotate::Rotate(Joint* joint) : DescribedCreatable<Rotate, JointInstance, sRotate>(joint) {}

	Rotate::Rotate() : DescribedCreatable<Rotate, JointInstance, sRotate>(new RotateJoint()) {}

	Motor::Motor() : DescribedCreatable<Motor, JointInstance, sMotor>(new MotorJoint())
	{
		setName(sMotor);
	}

	RotateV::RotateV(Joint* joint) : DescribedCreatable<RotateV, JointInstance, sRotateV>(joint) {}

	RotateV::RotateV() : DescribedCreatable<RotateV, JointInstance, sRotateV>(static_cast<Joint*>(new RotateVJoint()))
	{
	}

	RotateP::RotateP(Joint* joint) : DescribedCreatable<RotateP, JointInstance, sRotateP>(joint) {}

	RotateP::RotateP() : DescribedCreatable<RotateP, JointInstance, sRotateP>(static_cast<Joint*>(new RotatePJoint()))
	{
	}
}

static RBX::Reflection::PropDescriptor<RBX::JointInstance, G3D::CoordinateFrame> prop_C1(
    "C1", "Data", &RBX::JointInstance::getC1, &RBX::JointInstance::setC1, RBX::Reflection::PropertyDescriptor::STANDARD);
static RBX::Reflection::PropDescriptor<RBX::JointInstance, G3D::CoordinateFrame> prop_C0(
    "C0", "Data", &RBX::JointInstance::getC0, &RBX::JointInstance::setC0, RBX::Reflection::PropertyDescriptor::STANDARD);

namespace RBX
{
	void JointInstance::setC0(const G3D::CoordinateFrame& value)
	{
		joint->setJointCoord(0, value);
		raisePropertyChanged(prop_C0);
	}

	void JointInstance::setC1(const G3D::CoordinateFrame& value)
	{
		joint->setJointCoord(1, value);
		raisePropertyChanged(prop_C1);
	}

	const G3D::CoordinateFrame& JointInstance::getC0() const
	{
		return joint->getJointCoord(0);
	}

	const G3D::CoordinateFrame& JointInstance::getC1() const
	{
		return joint->getJointCoord(1);
	}

	template RBX::DescribedCreatable<class RBX::Snap, class RBX::JointInstance, RBX::sSnap>::DescribedCreatable(Joint*);
}
