// ExtentsExpress.cpp
// Re-expresses a bounding box from one coordinate frame in another.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Extents.h"
#include "util/Math.h"

namespace RBX
{
	// INFERRED: shipped expands Extents::getCorner here.
	static inline G3D::Vector3 cornerOf(const G3D::Vector3* corners, int i)
	{
		return G3D::Vector3(corners[i / 4].x, corners[i / 2 % 2].y, corners[i % 2].z);
	}

	// Returns the box enclosing all eight corners as seen from the other frame.
	Extents Extents::express(const G3D::CoordinateFrame& myFrame, const G3D::CoordinateFrame& expressInFrame)
	{
		G3D::Vector3 minC(Math::inf(), Math::inf(), Math::inf());
		G3D::Vector3 maxC(-Math::inf(), -Math::inf(), -Math::inf());

		for (int i = 0; i < 8; ++i)
		{
			G3D::Vector3 world = myFrame.pointToWorldSpace(cornerOf(&low, i));
			G3D::Vector3 inOther = expressInFrame.pointToObjectSpace(world);

			minC = minC.min(inOther);
			maxC = maxC.max(inOther);
		}

		return vv(minC, maxC);
	}
}
