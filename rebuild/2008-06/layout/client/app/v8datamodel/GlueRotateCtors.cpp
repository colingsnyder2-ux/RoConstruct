// =============================================================================
// JointInstance__GlueRotateCtors.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/GlueRotateCtors.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// dm 12-13: IJointOwner keeps its real name (original RTTI has only .?AVIJointOwner@RBX@@ at 00954ec8; the Donor
// rename emitted a second type descriptor / R1 / R3 for JointInstance's empty base).
#define Edge EdgeDonor
#define EdgeState EdgeStateDonor
#define UNDEFINED UNDEFINED_DONOR
#define STEPPING STEPPING_DONOR
#define SLEEPING SLEEPING_DONOR
#define TOUCHING TOUCHING_DONOR
#define TOUCHING_SLEEPING TOUCHING_SLEEPING_DONOR
#define Joint JointDonor
#define RigidJoint RigidJointDonor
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
Glue::Glue(Joint* joint) : DescribedCreatable<Glue, JointInstance, sGlue>(joint) { }
Glue::Glue() : DescribedCreatable<Glue, JointInstance, sGlue>(new GlueJoint()) { }
Rotate::Rotate(Joint* joint) : DescribedCreatable<Rotate, JointInstance, sRotate>(joint) { }
Rotate::Rotate() : DescribedCreatable<Rotate, JointInstance, sRotate>(new RotateJoint()) { }
RotateP::RotateP(Joint* joint)
	: DescribedCreatable<RotateP, JointInstance, sRotateP>(joint)
{
}
RotateP::RotateP() : DescribedCreatable<RotateP, JointInstance, sRotateP>(static_cast<Joint*>(new RotatePJoint()))
{
}
RotateV::RotateV(Joint* joint) : DescribedCreatable<RotateV, JointInstance, sRotateV>(joint)
{
}
RotateV::RotateV() : DescribedCreatable<RotateV, JointInstance, sRotateV>(static_cast<Joint*>(new RotateVJoint()))
{
}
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
