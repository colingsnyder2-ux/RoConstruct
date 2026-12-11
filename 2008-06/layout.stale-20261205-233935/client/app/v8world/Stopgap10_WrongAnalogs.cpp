// =============================================================================
// Stopgap10_WrongAnalogs.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/Stopgap10_WrongAnalogs.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
float S::f()
{
	if (((unsigned char*)this)[6]) return 1.0f;
	if (((unsigned char*)this)[7]) return g_0081c3b8;
	return 0.0f;
}
