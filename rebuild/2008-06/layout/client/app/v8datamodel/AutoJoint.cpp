// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/JointInstance.h"

static RBX::Reflection::PropDescriptor<RBX::AutoJoint, G3D::CoordinateFrame> prop_C1(
	"C1",
	"Data",
	&RBX::AutoJoint::getC1,
	&RBX::AutoJoint::setC1,
	RBX::Reflection::PropertyDescriptor::STANDARD);
static RBX::Reflection::PropDescriptor<RBX::AutoJoint, G3D::CoordinateFrame> prop_C0(
	"C0",
	"Data",
	&RBX::AutoJoint::getC0,
	&RBX::AutoJoint::setC0,
	RBX::Reflection::PropertyDescriptor::STANDARD);

namespace RBX
{
	void AutoJoint::setC0(const G3D::CoordinateFrame& value)
	{
		joint->setJointCoord(0, value);
		raisePropertyChanged(prop_C0);
	}

	void AutoJoint::setC1(const G3D::CoordinateFrame& value)
	{
		joint->setJointCoord(1, value);
		raisePropertyChanged(prop_C1);
	}

	const G3D::CoordinateFrame& AutoJoint::getC0() const
	{
		return joint->getJointCoord(0);
	}

	const G3D::CoordinateFrame& AutoJoint::getC1() const
	{
		return joint->getJointCoord(1);
	}
}
