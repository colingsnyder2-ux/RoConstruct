// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/_scratch_spatial
// STOPGAP, NOT BYTE-EXACT (never census): the level-free SpatialHash::realToHashGrid / hashGridToRealExtents statics the
// mined analog ContactManager objects (005e8a40.obj getFastHit etc.) call. The 2008 exe has no such out-of-line functions
// (hash grid cells are gridSize << level, inlined). Bodies follow donor tools/openrbx v8world/SpatialHash.cpp at level 0:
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
		return Vector3int32((int)std::floor(realPoint.x * recip), (int)std::floor(realPoint.y * recip), (int)std::floor(realPoint.z * recip));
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
