// PVFrameOps.h
// Shared declarations of PVFrameOps.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "util/PV.h"
namespace RBX {
void recoveredFrameMultiply(const G3D::CoordinateFrame&, const G3D::CoordinateFrame&, G3D::CoordinateFrame&);
void recoveredPVLocalFrame(const PV&, const G3D::CoordinateFrame&, PV&);
}
