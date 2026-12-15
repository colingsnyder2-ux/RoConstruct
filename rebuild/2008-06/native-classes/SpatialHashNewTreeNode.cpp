// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/_scratch_spatial
// NOT BYTE-EXACT (269 B vs 256 B; init order inside the free-list/new branches differs), same behaviour, never census.
// 2008-06 native RBX::SpatialHash::newTreeNode 006596d0 (thiscall, ret 0xc): pops a node off the tree free list (+0x74) or
// news 0x2c bytes (counting it in field0 +0), resets it (children and level 0xffff, mask 0, refCount 0, hashId -1, next
// null), then fills level / hashId / grid and pushes it on the bucket's tree chain (levels[level][hash] +4).
#include "v8world/SpatialHash2008.h"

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
