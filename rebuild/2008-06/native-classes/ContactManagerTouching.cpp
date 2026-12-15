// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/_scratch_cm /I{headers}/_scratch_spatial
// 2008-06 native ContactManager::getPrimitivesTouchingExtents 0060d140 (skeleton: mined analog src/2008-06/0060d140.cpp).
// ContactManager2008.h / SpatialHash2008.h are read-only; the copies under native-headers/_scratch_cm / _scratch_spatial add
// the `candidates` member (+0x8, the 0x14-byte object's G3D::Array) and the SpatialHash query (0065ac60) declarations.
#include "v8world/ContactManager2008.h"
#include "v8world/SpatialHash2008.h"
#include "v8world/Primitive2008.h"
#include "util/Extents.h"

namespace RBX
{
	void ContactManager::getPrimitivesTouchingExtents(const Extents& extents, const Primitive* ignore, G3D::Array<Primitive*>& found)
	{
		candidates.resize(0, false);
		spatialHash->getPrimitivesTouchingExtents(extents, ignore, candidates);

		for (int i = 0; i < candidates.size(); ++i)
		{
			const Extents& bounds = candidates[i]->getFastFuzzyExtents();
			if (!(extents.min().x > bounds.max().x) &&
				!(extents.min().y > bounds.max().y) &&
				!(extents.min().z > bounds.max().z) &&
				!(extents.max().y < bounds.min().y) &&
				!(extents.max().x < bounds.min().x) &&
				!(extents.max().z < bounds.min().z))
				found.append(candidates[i]);
		}
	}
}
