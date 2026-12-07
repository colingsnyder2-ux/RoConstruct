// STOPGAP: functional rewrites of two wrong-analog functions (analog code right, constant data wrong), not exact
// native-flags: /I{headers}/_scratch_misc /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/_scratch_spatial
// 00659b60 RBX::sub_00659b60 (grid-level search, see SpatialHashSub00659b60.cpp): original data int at 009625b4 is 0x20 (analog had 0).
// 005ca3c0 NavKeys::leftRightASDW: original float at 0081c3b8 is -1.0f (analog had 0): [this+6] ? 1 : [this+7] ? -1 : 0.
#include "v8world/SpatialHash2008.h"
#include "v8world/Primitive2008.h"
#include "util/Extents.h"

namespace RBX
{
	int spatialHashAnchoredSize = 0x20; // 009625b4 INFERRED name; original initial value 0x20 (path_verify DATA_CONTENT)

	void sub_00659b60(int& level, Primitive* prim, const Extents& extents, Vector3int32& lo, Vector3int32& hi)
	{
		level = 0;
		SpatialHash::computeMinMax(0, extents, lo, hi);
		while ((hi.z - lo.z + 1) * (hi.y - lo.y + 1) * (hi.x - lo.x + 1) > 100)
		{
			int l = level;
			if (l >= spatialHashLevels - 1)
				break;
			if (prim->getAnchor() && (float)(SpatialHash::gridSize << l) == (float)spatialHashAnchoredSize)
				break;
			level = ++l;
			SpatialHash::computeMinMax(l, extents, lo, hi);
		}
	}

	struct NavKeys
	{
		float leftRightASDW() const;
	};
	static const float kNavLeft = -1.0f; // 0081c3b8 original data
	float NavKeys::leftRightASDW() const
	{
		if (((const unsigned char*)this)[6]) return 1.0f;
		if (((const unsigned char*)this)[7]) return kNavLeft;
		return 0.0f;
	}
}

float g_0081c3b8 = -1.0f; // original data at 0081c3b8
struct S { float f(); };
// dedup: S::f defined in V4_005ca3c0.obj
