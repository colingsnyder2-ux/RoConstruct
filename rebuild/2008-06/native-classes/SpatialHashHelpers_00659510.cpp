// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/_scratch_spatial
// 2008-06 native RBX::helpers of SpatialHash::onPrimitiveExtentsChanged: unionOf 006595d0, floorCells 006592b0, computeMinMax 00659510 (skeletons: mined analogs src/2008-06/0065a950.cpp / 0065a5d0.cpp / 006595d0.cpp).
// SpatialHash2008.h is read-only and lacks SpatialBox / changeMinMax / computeMinMax, so this unit includes the copy in
// native-headers/_scratch_spatial (original plus those declarations); drop the /I flag when the owner adds them.
#include "v8world/SpatialHash2008.h"
#include "v8world/Primitive2008.h"
#include "v8world/Contact2008.h"
#include "v8world/ContactManager2008.h"
#include "util/Extents.h"
#include <algorithm>
#include <cmath>
#include <G3D/g3dmath.h>

namespace RBX
{
	static __forceinline Vector3int32 vmin(const Vector3int32& a, const Vector3int32& b)
	{
		return Vector3int32(std::min(b.x, a.x), std::min(b.y, a.y), std::min(b.z, a.z));
	}
	static __forceinline Vector3int32 vmax(const Vector3int32& a, const Vector3int32& b)
	{
		return Vector3int32(std::max(b.x, a.x), std::max(b.y, a.y), std::max(b.z, a.z));
	}

	// dedup: RBX::SpatialBox::unionOf defined in client_app_v8world_V8worldMiscC.cpp.obj




	// 006592b0 (cdecl, hidden result first): the cell index of a scaled point: floor of each component to int, z evaluated first
	// (the x87 sequence floors z, y, x through MSVCR90 floor and fistp). INFERRED name; out of line (called from 00659510).
	__declspec(noinline) Vector3int32 floorCells(const G3D::Vector3& v)
	{
		return Vector3int32(G3D::iRound(std::floor(v.x)), G3D::iRound(std::floor(v.y)), G3D::iRound(std::floor(v.z)));
	}

	// 00659510 (cdecl): the extents' min / max scaled by 1 / (gridSize << level) and floored to int cells.
	// dedup: RBX::SpatialHash::computeMinMax defined in client_app_v8world_V8worldMiscC.cpp.obj










}
