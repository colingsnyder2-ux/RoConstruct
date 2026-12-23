// =============================================================================
// SpatialHashTouchingExtents.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/SpatialHashTouchingExtents.cpp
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
