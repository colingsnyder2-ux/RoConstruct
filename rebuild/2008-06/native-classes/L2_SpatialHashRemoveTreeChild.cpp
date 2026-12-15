// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// NOT BYTE-EXACT 231 (same size and instruction mix; register allocation / arg push order only, ~14 variants tried)
// 2008-06 native RBX::SpatialHash::removeTreeChild 00659920 (INFERRED name; header declares it, SpatialHash2008.h line 144).
// For each level above `level` the tree node that holds the cell loses the child bit of the cell below it; an unreferenced
// childless tree node is released (006597d0).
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
