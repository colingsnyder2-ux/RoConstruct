// HumanoidFloorFields.h
// Declares HUMAN, HumanoidFloorFields.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once
#include <boost/shared_ptr.hpp>
#include <G3D/CoordinateFrame.h>
#include <G3D/Vector3.h>

namespace RBX
{
class PartInstance;
namespace HUMAN
{
struct HumanoidFloorFields {
    bool active;
    boost::shared_ptr<PartInstance> floorPart;
    G3D::Vector3 floorTouchInWorld;
    float value38;
    float value3c;
    G3D::CoordinateFrame previous;
    G3D::CoordinateFrame current;
};
}
}
