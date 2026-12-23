// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/SpatialHash2008.h"
#include "util/Extents.h"
#include <G3D/AABox.h>
#include <G3D/Ray.h>
#include <G3D/CollisionDetection.h>
#include <cstdlib>
#include <cmath>
#include "v8world/Primitive2008.h"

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

namespace RBX
{
	SpatialTreeNode* SpatialHash::newTreeNode(int level, int hash, const Vector3int32& grid)
	{
		SpatialTreeNode* node = freeTreeNodes;
		if (node)
		{
			freeTreeNodes = node->next;
			node->refCount = 0;
			node->level = 0xffff;
			node->hashId = -1;
			node->next = NULL;
			node->childMask = 0;
			for (int i = 0; i < 8; ++i)
				node->children[i] = 0xffff;
		}
		else
		{
			node = new SpatialTreeNode;
			if (node)
			{
				node->gridId = Vector3int32(0, 0, 0);
				node->level = 0xffff;
				node->refCount = 0;
				node->hashId = -1;
				node->next = NULL;
				node->childMask = 0;
				for (int i = 0; i < 8; ++i)
					node->children[i] = 0xffff;
			}
			++field0;
		}
		node->refCount = 0;
		node->level = (unsigned short)level;
		node->hashId = hash;
		node->gridId = grid;
		node->next = levels[level][hash].treeNodes;
		levels[level][hash].treeNodes = node;
		return node;
	}
}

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
