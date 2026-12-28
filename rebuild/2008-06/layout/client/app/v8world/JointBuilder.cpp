// JointBuilder.cpp
// Decides which kind of joint two touching parts should form.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/JointBuilder2008.h"
#include "v8world/Joints2008.h"
#include "util/Math.h"
#include "v8world/Primitive2008.h"

namespace RBX
{
	// Compares the parts' facing surfaces and returns a suitable new joint, or null.
	Joint* JointBuilder::canJoin(Primitive* p0, Primitive* p1)
	{
		const Extents& extents0 = p0->getFastFuzzyExtents();
		const Extents& extents1 = p1->getFastFuzzyExtents();

		if (extents0.separatedByMoreThan(extents1, 0.05f))
		{
			return NULL;
		}

		const G3D::CoordinateFrame& c0 = p0->getCoordinateFrame();
		const G3D::CoordinateFrame& c1 = p1->getCoordinateFrame();

		for (int i = 0; i < 6; i++)
		{
			int axis = i % 3;
			G3D::Vector3 faceNormal;
			faceNormal.x = c0.rotation[0][axis];
			faceNormal.y = c0.rotation[1][axis];
			faceNormal.z = c0.rotation[2][axis];
			faceNormal *= ((i / 3) * -2 + 1);

			NormalId nId1 = Math::getClosestObjectNormalId(-faceNormal, c1.rotation);
			Joint* joint = RotateJoint::canBuildJoint(p0, p1, (NormalId)i, nId1);

			if (joint)
				return joint;

			joint = WeldJoint::canBuildJoint(p0, p1, (NormalId)i, nId1);

			if (joint)
				return joint;

			joint = SnapJoint::canBuildJoint(p0, p1, (NormalId)i, nId1);

			if (joint)
				return joint;

			joint = GlueJoint::canBuildJoint(p0, p1, (NormalId)i, nId1);

			if (joint)
				return joint;
		}
		return NULL;
	}
}
