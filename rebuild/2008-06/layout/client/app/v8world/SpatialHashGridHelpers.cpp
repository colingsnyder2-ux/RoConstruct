// =============================================================================
// SpatialHashGridHelpers.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/SpatialHashGridHelpers.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// cell = floor(point / gridSize), extents = [cell * gridSize, (cell + 1) * gridSize]. INFERRED: gridSize << level.
#include "v8world/SpatialHash2008.h"
#include "util/Extents.h"
#include <G3D/Vector3.h>
#include <cmath>

namespace RBX
{
	Vector3int32 SpatialHash::realToHashGrid(int level, const G3D::Vector3& realPoint)
	{
		float recip = 1.0f / (float)(gridSize << level);
		return Vector3int32(
			(int)std::floor(realPoint.x * recip),
			(int)std::floor(realPoint.y * recip),
			(int)std::floor(realPoint.z * recip));
	}

	Extents SpatialHash::hashGridToRealExtents(int level, const G3D::Vector3& hashGrid)
	{
		float size = (float)(gridSize << level);
		return Extents(hashGrid * size, G3D::Vector3(hashGrid.x + 1.0f, hashGrid.y + 1.0f, hashGrid.z + 1.0f) * size);
	}

	// Level-free spellings used by some analog callers (level 0).
	Vector3int32 SpatialHash::realToHashGrid(const G3D::Vector3& realPoint)
	{
		return realToHashGrid(0, realPoint);
	}

	Extents SpatialHash::hashGridToRealExtents(const G3D::Vector3& hashGrid)
	{
		return hashGridToRealExtents(0, hashGrid);
	}
}
