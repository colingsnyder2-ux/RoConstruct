// =============================================================================
// ContactManager__L1_ComputeMinMax_00659510.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/ContactManager__L1_ComputeMinMax_00659510.cpp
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

// INFERRED: the free-function form and argument order (level, extents, min&, max&) from the asm (shift in [esp+0x24], extents
#include "util/Vector3int32.h"
#include "util/Extents.h"
#include "v8world/SpatialHash2008.h"

namespace RBX
{

static inline Vector3int32 cellOf(int shift, const G3D::Vector3& value)
{
	double scale = 1.0 / (double)(SpatialHash::gridSize << shift);
	G3D::Vector3 scaled;
	scaled.x = (float)(value.x * scale);
	scaled.y = (float)(value.y * scale);
	scaled.z = (float)(value.z * scale);
	return Vector3int32::floor(scaled);
}

void __cdecl L1_computeMinMax_00659510(int level, const Extents& extents, Vector3int32& min, Vector3int32& max)
{
	min = cellOf(level, extents.min());
	max = cellOf(level, extents.max());
}

}
