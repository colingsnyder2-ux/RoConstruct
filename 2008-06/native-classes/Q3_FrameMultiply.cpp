// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 native RBX::recoveredFrameMultiply 005989d0 (_mul 005137f0 into result.rotation, then the rotated translation).
#include "util/PV.h"
namespace RBX
{
	void recoveredFrameMultiply(const G3D::CoordinateFrame& a, const G3D::CoordinateFrame& b, G3D::CoordinateFrame& result)
	{
		result.rotation = a.rotation * b.rotation;
		result.translation = a.rotation * b.translation + a.translation;
	}
}
