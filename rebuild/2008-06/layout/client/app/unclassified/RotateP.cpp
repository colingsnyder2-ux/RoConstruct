// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
#define IJointOwner IJointOwnerDonor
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

namespace RBX
{
RotateP::RotateP(Joint* joint)
    : DescribedCreatable<RotateP, JointInstance, sRotateP>(joint)
{
}

// 005e4c60 (registry placeholder func_005e4c60; caller 004b2db4): the RotateP twin of RotateV() 005e4dd0: news a native
// RotatePJoint (0xc8 bytes; DynamicRotateJoint base ctor 00645a70, channel value +0xc4 cleared inline, vtable 0083e13c)
// and forwards it to the DescribedCreatable<RotateP> base ctor 005e41d0, then the RotateP vtables (0083f4dc ...).
RotateP::RotateP() : DescribedCreatable<RotateP, JointInstance, sRotateP>(static_cast<Joint*>(new RotatePJoint()))
{
}

}
