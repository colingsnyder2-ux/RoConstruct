// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/_scratch_spatial
// STOPGAP, NOT BYTE-EXACT (never census): RBX::SpatialHash::getNextGrid 00659c20 (829 B). Body after the donor
// tools/openrbx v8world/SpatialHash.cpp getNextGrid at level 0: the 26 neighbouring cells ordered by Manhattan distance 1..3
// on the ray's octant, first one the ray enters within (maxDistance + 2 * gridSize) is returned. The exe asm has the same
// sign tests (fcom against direction, 009625ac gridSize doubled).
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

	// STOPGAP NO-OP: donor SpatialHash::onAllPrimitivesMoved re-notifies every awake primitive's extents; the 2008 exe has no such
	// function (World::step 005e9fd0 walks primitives itself), so mined analog callers get a defined symbol that does nothing.
	// World::primitives is private here. NOT a recovery of any exe function.
	void SpatialHash::onAllPrimitivesMoved()
	{
	}
}
