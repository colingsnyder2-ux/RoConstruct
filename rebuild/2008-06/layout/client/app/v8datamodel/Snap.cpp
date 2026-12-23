// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/JointInstance.h"
#include "v8world/SnapJoint.h"
#include "v8world/WeldJoint.h"

namespace RBX
{
	Snap::Snap(Joint* joint) : DescribedCreatable<Snap, JointInstance, sSnap>(joint) { setName(sSnap); }

	Snap::Snap() : DescribedCreatable<Snap, JointInstance, sSnap>(new SnapJoint()) { setName(sSnap); }

}
