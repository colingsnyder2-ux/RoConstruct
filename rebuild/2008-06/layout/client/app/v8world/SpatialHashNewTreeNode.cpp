// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
