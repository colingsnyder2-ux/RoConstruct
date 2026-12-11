// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 native SpatialHash grid lookups 0065a6f0 and 0065a7d0 (inactive).
// INFERRED: the target inlines G3D::Array::append (recursive in the vendor header, so the compiler normally leaves it out of
// line; its recursive inner call is the separate instance 0059a190). Forcing the inline expansion reproduces 0065a6f0.
#define inline __forceinline
#include <G3D/Array.h>
#undef inline
#include "v8world/SpatialHash2008.h"
#include "v8world/Primitive2008.h"

namespace RBX
{
	// 0065a6f0
	void SpatialHash::getPrimitivesAtGrid(int level, const Vector3int32& grid, G3D::Array<Primitive*>& found)
	{
		int hash = getHash(level, grid);

		for (SpatialNode* node = levels[level][hash].nodes; node != NULL; node = node->nextHashLink)
		{
			if (node->gridId.x == grid.x && node->gridId.y == grid.y && node->gridId.z == grid.z)
				found.append(node->primitive);
		}
	}

	// 0065a7d0
	void SpatialHash::getPrimitivesAtAllLevels(const Vector3int32& grid, G3D::Array<Primitive*>& found)
	{
		Vector3int32 g = grid;

		for (int level = 0; level < spatialHashLevels; level++)
		{
			getPrimitivesAtGrid(level, g, found);
			g.x >>= 1;
			g.y >>= 1;
			g.z >>= 1;
		}
	}

	// 00659920 (`ret 8`; caller destroyNode 0065a080): clears the child bit (x + 2y + 4z of the original grid at each depth) in
	// the tree node of every level above `level` and releases tree nodes that end up unreferenced and childless, stopping at
	// the first one that is still in use. INFERRED name (the 2007 SpatialHash has no tree levels).
	// PARKED: 231 B vs 231 B, 96.1%: only the scheduling of the hash xor chain vs the pushes of the &parentGrid argument differs
	// (target pushes &parentGrid before finishing the hash). Rejected: hash in a local before the call, member-wise
	// parentGrid assignment.
	void SpatialHash::removeTreeChild(int level, const Vector3int32& grid)
	{
		for (int i = level + 1; i < spatialHashLevels; i++)
		{
			int shift = i - level;
			Vector3int32 parentGrid(grid.x >> shift, grid.y >> shift, grid.z >> shift);
			SpatialTreeNode* tree = findTreeNode(i, getHash(i, parentGrid), parentGrid);

			int child = ((grid.x >> (shift - 1)) & 1) + ((grid.y >> (shift - 1)) & 1) * 2 + ((grid.z >> (shift - 1)) & 1) * 4;
			tree->childMask &= ~(1 << child);
			tree->children[child] = 0xffff;

			if (tree->refCount != 0 || tree->childMask != 0)
				break;

			releaseTreeNode(tree);
		}
	}
}
