// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 native RBX::SpatialHash candidate (inactive): bucketed primitive-node lookup.
#include "v8world/SpatialHash2008.h"

namespace RBX
{
	// 00659670
	SpatialPrimitiveNode* SpatialHash::findNode(unsigned int level, unsigned int index, const Vector3int32& grid)
	{
		SpatialPrimitiveNode* node = levels[level][index].primitives;
		while (node)
		{
			if (node->gridMin[0] == grid.x && node->gridMin[1] == grid.y && node->gridMin[2] == grid.z)
				return node;
			node = node->nextPrimitiveLink;
		}
		return 0;
	}
}
