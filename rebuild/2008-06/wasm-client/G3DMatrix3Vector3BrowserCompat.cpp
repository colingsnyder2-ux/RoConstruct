// G3D::Matrix3::operator*(const Vector3&) (matrix * column vector). The native G3DMatrix3.cpp unit recovers only the
// Matrix3*Matrix3 / scalar products, but the Matrix3.h in use declares this one out of line (noinline), so callers
// (e.g. the part-extents corner transform) reference it. Same body as the G3D 6.x Matrix3.cpp.
// Units that call it are built with native-headers/part-resize (out-of-line declaration); the generated g3d include
// defines it inline, so this TU takes the same header they do.
#include "../native-headers/variants/part-resize/G3D/Matrix3.h"   // was part-resize/ before the variants/ rename (9dce67d2af)

namespace G3D
{
	Vector3 Matrix3::operator* (const Vector3& rkPoint) const
	{
		Vector3 kProd;
		for (int iRow = 0; iRow < 3; iRow++)
		{
			kProd[iRow] = elt[iRow][0] * rkPoint[0] +
				elt[iRow][1] * rkPoint[1] +
				elt[iRow][2] * rkPoint[2];
		}
		return kProd;
	}
}
