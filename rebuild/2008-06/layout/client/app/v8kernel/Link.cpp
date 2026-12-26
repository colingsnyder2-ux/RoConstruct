#define private public
#include <G3D/Matrix3.h>
#undef private
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8kernel/Body2008.h"

namespace RBX
{
	void recoveredFrameMultiply(const G3D::CoordinateFrame&, const G3D::CoordinateFrame&, G3D::CoordinateFrame&);

	Link::Link() : body(NULL)
	{
		stateIndex = Body::getNextStateIndex();
	}

	const G3D::CoordinateFrame& Link::getChildInParent() const
	{
		int index = body->getParent()->getStateIndex();

		if (stateIndex != index)
		{
			computeChildInParent(childInParent);
			stateIndex = index;
		}

		return childInParent;
	}

	void Link::reset(const G3D::CoordinateFrame& _parentCoord, const G3D::CoordinateFrame& _childCoord)
	{
		parentCoord = _parentCoord;
		childCoord = _childCoord;
		childCoordInverse = _childCoord.inverse();
	}

	void RevoluteLink::computeChildInParent(G3D::CoordinateFrame& answer) const
	{
		G3D::CoordinateFrame rotatedParentCoord(
		    Math::rotateAboutZ(parentCoord.rotation, jointAngle), parentCoord.translation);

		recoveredFrameMultiply(rotatedParentCoord, childCoordInverse, answer);
	}

	void Link::dirty()
	{
		if (body)
		{
			body->getRoot()->advanceStateIndex();
		}
	}

}

// ---- merged from FrameMultiply.cpp ----
namespace RBX
{
	void recoveredFrameMultiply(const G3D::CoordinateFrame& A, const G3D::CoordinateFrame& B, G3D::CoordinateFrame& out)
	{
		G3D::Matrix3::_mul(A.rotation, B.rotation, out.rotation);
		out.translation = A.pointToWorldSpace(B.translation);
	}
}

