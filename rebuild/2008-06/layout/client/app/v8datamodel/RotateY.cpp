// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "G3D/CoordinateFrame.h"

namespace G3D
{
	const float CoordinateFrame::zLookDirection = -1;
}

void pan(G3D::CoordinateFrame& frame, float amount)
{
	G3D::Vector3 look = frame.lookVector();
	G3D::Vector3 side(look.z, look.y, -look.x);
	frame.lookAt(frame.translation + (look + amount * side));
}
