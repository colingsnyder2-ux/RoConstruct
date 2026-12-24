// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: the original translation unit saw Matrix3::_mul (a direct call to the out-of-line static, no operator* wrapper);
#define private public
#include "v8kernel/Link.h"
#undef private

namespace RBX
{
	void recoveredFrameMultiply(const G3D::CoordinateFrame& A, const G3D::CoordinateFrame& B, G3D::CoordinateFrame& out)
	{
		G3D::Matrix3::_mul(A.rotation, B.rotation, out.rotation);
		out.translation = A.pointToWorldSpace(B.translation);
	}
}
