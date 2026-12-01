// =============================================================================
// ContactManager__SpatialHashHelpers_00659510.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/ContactManager__SpatialHashHelpers_00659510.cpp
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

	SpatialBox SpatialBox::unionOf(const SpatialBox& a, const SpatialBox& b)
	{
		return SpatialBox(vmin(a.low, b.low), vmax(a.high, b.high));
	}

	// (the x87 sequence floors z, y, x through MSVCR90 floor and fistp). INFERRED name; out of line (called from 00659510).
	__declspec(noinline) Vector3int32 floorCells(const G3D::Vector3& v)
	{
		return Vector3int32(G3D::iRound(std::floor(v.x)), G3D::iRound(std::floor(v.y)), G3D::iRound(std::floor(v.z)));
	}

	void __cdecl SpatialHash::computeMinMax(int level, const Extents& extents, Vector3int32& min, Vector3int32& max)
	{
		float scale = 1.0f / (float)(gridSize << level);
		G3D::Vector3 lo(extents.min().x * scale, extents.min().y * scale, extents.min().z * scale);
		Vector3int32 lowCell = floorCells(lo);
		min = lowCell;
		scale = 1.0f / (float)(gridSize << level);
		G3D::Vector3 hi(extents.max().x * scale, extents.max().y * scale, extents.max().z * scale);
		Vector3int32 highCell = floorCells(hi);
		max = highCell;
	}
}
