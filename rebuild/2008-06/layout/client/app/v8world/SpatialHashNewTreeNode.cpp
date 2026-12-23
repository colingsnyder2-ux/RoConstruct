// =============================================================================
// SpatialHashNewTreeNode.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/SpatialHashNewTreeNode.cpp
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
