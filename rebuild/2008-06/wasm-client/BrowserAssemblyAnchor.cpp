// Browser bridge to the actual 2008 assembly type. In this build the donor
// Assembly pointer returned by Primitive::getAssembly is a 2008 Clump.
#include "v8world/Primitive2008.h"
#include "v8kernel/Body2008.h"
#include "v8world/Joints2008.h"
#define NATIVE_CLUMP_DECL
#include "v8world/AssemblyLayout.h"

// BROWSER DEVIATION: a root assembly may have no parent joint. The recovered
// traversal dereferences that null joint, even though children can have motors.
namespace RBX {
unsigned int Clump::numMotors() const
{
	unsigned int count = 0;
	Joint* joint = rootPrimitive ? getJointToParent(rootPrimitive) : NULL;
	if (joint && static_cast<Edge*>(joint)->getEdgeType() == Edge::JOINT &&
	    joint->getJointType() == Joint::MOTOR_JOINT)
		++count;
	for (unsigned int i = 0; i < children.size(); ++i)
		count += children[i]->numMotors();
	return count;
}

const MotorJoint* Clump::getMotorImp(unsigned int& index) const
{
	Joint* joint = rootPrimitive ? getJointToParent(rootPrimitive) : NULL;
	if (joint && static_cast<Edge*>(joint)->getEdgeType() == Edge::JOINT &&
	    joint->getJointType() == Joint::MOTOR_JOINT)
	{
		if (index == 0) return static_cast<MotorJoint*>(joint);
		--index;
	}
	for (unsigned int i = 0; i < children.size(); ++i)
	{
		const MotorJoint* motor = children[i]->getMotorImp(index);
		if (motor) return motor;
	}
	return NULL;
}

MotorJoint* Assembly::getMotor(unsigned int index)
{
	return const_cast<MotorJoint*>(getMotorImp(index));
}
}

extern "C" bool rbxBrowserAssemblyAnchored(const void* assembly)
{
	return static_cast<const RBX::Clump*>(assembly)->getAnchored();
}

extern "C" unsigned int rbxBrowserAssemblyMotorCount(const void* assembly)
{
	return static_cast<const RBX::Clump*>(assembly)->numMotors();
}

extern "C" void rbxBrowserAssemblySetMotor(void* assembly, unsigned int index, float angle)
{
	RBX::MotorJoint* motor = static_cast<RBX::Assembly*>(assembly)->getMotor(index);
	if (motor) motor->setCurrentAngle(angle);
}
