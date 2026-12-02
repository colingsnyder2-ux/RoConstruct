// =============================================================================
// RotateV.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/RotateV.cpp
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
RotateV::RotateV(Joint* joint) : DescribedCreatable<RotateV, JointInstance, sRotateV>(joint)
{
}

// 005e4dd0: the 2008 default ctor news a native RotateVJoint (0xc8 bytes, channelValue at +0xc4 cleared inline),
// stores the proven 0083e17c vtable and forwards a Joint* to the proven DescribedCreatable base ctor 005e42b0.
RotateV::RotateV() : DescribedCreatable<RotateV, JointInstance, sRotateV>(static_cast<Joint*>(new RotateVJoint()))
{
}

}
