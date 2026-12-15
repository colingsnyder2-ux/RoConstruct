// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// hand-written 00666290 Vector3ERA::pushAndGetAverage: body from AppUnit660_2008ERA.cpp as its own unit
#include "util/ExponentialRunningAverage.h"

namespace RBX
{
	G3D::Vector3 Vector3ERA::pushAndGetAverage(G3D::Vector3 value)   // 00666290
	{
		x = (value.x - x) * weight + x;
		y = (value.y - y) * weight + y;
		z = (value.z - z) * weight + z;
		return G3D::Vector3(x, y, z);
	}
}
