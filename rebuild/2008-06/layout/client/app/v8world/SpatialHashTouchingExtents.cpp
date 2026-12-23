// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/SpatialHash2008.h"
#include "v8world/Primitive2008.h"
#include "util/Extents.h"

namespace RBX
{
	void SpatialHash::getPrimitivesTouchingExtents(const Extents& extents, const Primitive* ignore, G3D::Array<Primitive*>& found)
	{
		Vector3int32 min;
		Vector3int32 max;
		G3D::Array<Primitive*> inCell;
		for (int level = 0; level < spatialHashLevels; ++level)
		{
			if (levels[level].size() == 0)
				continue;
			computeMinMax(level, extents, min, max);
			Vector3int32 grid;
			for (grid.x = min.x; grid.x <= max.x; ++grid.x)
			{
				for (grid.y = min.y; grid.y <= max.y; ++grid.y)
				{
					for (grid.z = min.z; grid.z <= max.z; ++grid.z)
					{
						inCell.resize(0, false);
						getPrimitivesAtGrid(level, grid, inCell);
						for (int i = 0; i < inCell.size(); ++i)
						{
							Primitive* p = inCell[i];
							if (p == ignore || found.contains(p))
								continue;
							const Extents& bounds = p->getFastFuzzyExtents();
							if (!(bounds.max().x < extents.min().x) &&
								!(bounds.max().y < extents.min().y) &&
								!(bounds.max().z < extents.min().z) &&
								!(bounds.min().y > extents.max().y) &&
								!(bounds.min().x > extents.max().x) &&
								!(bounds.min().z > extents.max().z))
								found.append(p);
						}
					}
				}
			}
		}
	}
}
