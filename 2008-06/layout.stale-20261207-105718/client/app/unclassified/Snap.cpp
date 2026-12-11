// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
#include "v8datamodel/JointInstance.h"
#include "v8world/SnapJoint.h"
#include "v8world/WeldJoint.h"

namespace RBX
{
// Template base follows the JointInstance.h declaration (binary RTTI binds DescribedCreatable<Snap, JointInstance, sSnap>).
Snap::Snap(Joint* joint) : DescribedCreatable<Snap, JointInstance, sSnap>(joint) { setName(sSnap); }

  // 005e44f0
Snap::Snap() : DescribedCreatable<Snap, JointInstance, sSnap>(new SnapJoint()) { setName(sSnap); }

}
