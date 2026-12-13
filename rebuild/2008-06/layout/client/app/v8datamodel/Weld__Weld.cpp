// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
#include "v8datamodel/JointInstance.h"
#include "v8world/SnapJoint.h"
#include "v8world/WeldJoint.h"

namespace RBX
{
    // 005e4600
Weld::Weld(Joint* joint) : DescribedCreatable<Weld, JointInstance, sWeld>(joint) { setName(sWeld); }

  // 005e4710
Weld::Weld() : DescribedCreatable<Weld, JointInstance, sWeld>(new WeldJoint()) { setName(sWeld); }

}
