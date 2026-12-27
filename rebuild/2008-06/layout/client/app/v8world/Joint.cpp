// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/Joint.h"
#include "util/Face.h"

namespace RBX
{
	class Primitive
	{
	public:
		__declspec(noinline) const G3D::CoordinateFrame& getCoordinateFrame() const; // 005e82c0
		Face getFaceInWorld(NormalId objectFace);                                    // 005e81b0
	};

	// 006cb020
	IJointOwner* Joint::getJointOwner() const
	{
		return jointOwner;
	}

	// 006454b0: Math::fuzzyAxisAligned 005defa0, Face::hasOverlap 00649e90 (0.35f at 0084ad38),
	// Face::overlapWithinPlanes 0064a200.
	bool Joint::canBuildJoint(
	    Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1, float angleMax, float planarMax)
	{
		if (!Math::fuzzyAxisAligned(p0->getCoordinateFrame().rotation, p1->getCoordinateFrame().rotation, angleMax))
			return false;

		Face f0 = p0->getFaceInWorld(nId0);
		Face f1 = p1->getFaceInWorld(nId1);
		if (!Face::hasOverlap(f0, f1, 0.35f))
			return false;

		if (!Face::overlapWithinPlanes(f0, f1, planarMax))
			return false;

		return true;
	}

	// 006454a0
	void Joint::setJointOwner(IJointOwner* value)
	{
		jointOwner = value;
	}
}
