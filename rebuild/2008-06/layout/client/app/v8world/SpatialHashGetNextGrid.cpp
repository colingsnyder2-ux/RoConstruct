// =============================================================================
// SpatialHashGetNextGrid.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/SpatialHashGetNextGrid.cpp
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

#include "v8world/SpatialHash2008.h"
#include "util/Extents.h"
#include <G3D/AABox.h>
#include <G3D/Ray.h>
#include <G3D/CollisionDetection.h>
#include <cstdlib>
#include <cmath>

namespace RBX
{
	bool SpatialHash::getNextGrid(Vector3int32& grid, const G3D::Ray& unitRay, float maxDistance)
	{
		int low[3];
		int high[3];
		for (int a = 0; a < 3; a++)
		{
			low[a] = unitRay.direction[a] < 0.0f ? -1 : 0;
			high[a] = unitRay.direction[a] > 0.0f ? 1 : 0;
		}

		G3D::Vector3 gridF((float)grid.x, (float)grid.y, (float)grid.z);
		float maxCheck = maxDistance + 2.0f * (float)gridSize;
		float maxDistanceSquared = maxCheck * maxCheck;

		for (int nz = 1; nz <= 3; nz++)
			for (int i = low[0]; i <= high[0]; i++)
				for (int j = low[1]; j <= high[1]; j++)
					for (int k = low[2]; k <= high[2]; k++)
						if (abs(i) + abs(j) + abs(k) == nz)
						{
							G3D::Vector3 offset((float)i, (float)j, (float)k);
							Extents extents = hashGridToRealExtents(0, gridF + offset);
							G3D::AABox box(extents.min(), extents.max());
							G3D::Vector3 location;
							if (G3D::CollisionDetection::collisionLocationForMovingPointFixedAABox(unitRay.origin, unitRay.direction, box, location))
								if ((location - unitRay.origin).squaredLength() < maxDistanceSquared)
								{
									G3D::Vector3 cell = gridF + offset;
									grid = Vector3int32((int)std::floor(cell.x), (int)std::floor(cell.y), (int)std::floor(cell.z));
									return true;
								}
						}
		return false;
	}

	void SpatialHash::onAllPrimitivesMoved()
	{
	}
}
