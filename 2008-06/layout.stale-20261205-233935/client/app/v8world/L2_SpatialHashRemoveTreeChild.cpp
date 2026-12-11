// =============================================================================
// L2_SpatialHashRemoveTreeChild.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/L2_SpatialHashRemoveTreeChild.cpp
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

// 2008-06 native RBX::SpatialHash::removeTreeChild 00659920 (INFERRED name; header declares it, SpatialHash2008.h line 144).
#include "v8world/SpatialHash2008.h"
#include "v8world/Primitive2008.h"

namespace RBX
{
	void SpatialHash::removeTreeChild(int level, const Vector3int32& grid)
	{
		for (int l = level + 1; l < spatialHashLevels; l++)
		{
			int shift = l - level;
			Vector3int32 g(grid.x >> shift, grid.y >> shift, grid.z >> shift);
			SpatialTreeNode* tree = findTreeNode(l, getHash(l, g), g);
			if (!tree)
				continue;
			int bit = ((grid.x >> (shift - 1)) & 1) + 2 * ((grid.y >> (shift - 1)) & 1) + 4 * ((grid.z >> (shift - 1)) & 1);
			tree->childMask &= ~(1 << bit);
			tree->children[bit] = 0xffff;
			if (tree->refCount == 0 && tree->childMask == 0)
				releaseTreeNode(tree);
		}
	}
}
