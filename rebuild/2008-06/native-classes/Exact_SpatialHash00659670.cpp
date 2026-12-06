// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 native RBX::SpatialHash candidate (inactive): bucketed primitive-node lookup.
#include "v8world/SpatialHash2008.h"

namespace RBX
{
	// 00659670: header findTreeNode walks levels[level][hash].treeNodes (+4) via next (+0x28) comparing gridId (+0x1c..).
	// INFERRED: the earlier draft used pre-header names (SpatialPrimitiveNode/findNode); rewritten against SpatialHash2008.h.
	SpatialTreeNode* SpatialHash::findTreeNode(int level, int hash, const Vector3int32& grid)
	{
		SpatialTreeNode* node = levels[level][hash].treeNodes;
		while (node)
		{
			if (node->gridId == grid)
				return node;
			node = node->next;
		}
		return 0;
	}
}
