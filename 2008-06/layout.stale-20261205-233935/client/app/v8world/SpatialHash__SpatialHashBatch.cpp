// =============================================================================
// SpatialHash__SpatialHashBatch.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/SpatialHash__SpatialHashBatch.cpp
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

// INFERRED: the target inlines G3D::Array::append (recursive in the vendor header, so the compiler normally leaves it out of
#define inline __forceinline
#include <G3D/Array.h>
#undef inline
#include "v8world/SpatialHash2008.h"
#include "v8world/Primitive2008.h"

namespace RBX
{
	void SpatialHash::getPrimitivesAtGrid(int level, const Vector3int32& grid, G3D::Array<Primitive*>& found)
	{
		int hash = getHash(level, grid);

		for (SpatialNode* node = levels[level][hash].nodes; node != NULL; node = node->nextHashLink)
		{
			if (node->gridId.x == grid.x && node->gridId.y == grid.y && node->gridId.z == grid.z)
				found.append(node->primitive);
		}
	}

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

	// the first one that is still in use. INFERRED name (the 2007 SpatialHash has no tree levels).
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
