// 2008 pointer-forwarding getter bodies recovered in AutoJointFrames.cpp;
// JointInstance stores its Joint* at +0x150.
#include "v8datamodel/JointInstance.h"

namespace RBX
{
    const G3D::CoordinateFrame& JointInstance::getC0() const
    {
        return joint->getJointCoord(0);
    }

    const G3D::CoordinateFrame& JointInstance::getC1() const
    {
        return joint->getJointCoord(1);
    }
}
