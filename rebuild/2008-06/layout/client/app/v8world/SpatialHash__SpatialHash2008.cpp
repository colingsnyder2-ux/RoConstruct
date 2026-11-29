// =============================================================================
// SpatialHash__SpatialHash2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/SpatialHash__SpatialHash2008.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8world/SpatialHash2008.h"
#include "v8world/Primitive2008.h"
#include "v8world/ContactManager2008.h"
#include <string.h>
#include <algorithm>
#include <G3D/System.h>
#include <utility>

namespace RBX
{
	SpatialHash::SpatialHash(World* world, ContactManager* contactManager)
		: field0(0), world(world), contactManager(contactManager),
		  freeNodes(0), freeNodes2(0), freeTreeNodes(0), nodesOut(0), maxBucket(0)
	{
		for (int i = 0; i < spatialHashLevels; i++)
		{
			levels[i].resize(0x10000 >> i);
			memset(&levels[i][0], 0, levels[i].size() * sizeof(SpatialBucket));
		}
	}

	SpatialHash::~SpatialHash()
	{
		for (int i = 0; i < spatialHashLevels; i++)
		{
			if (levels[i].size())
			{
				for (unsigned int b = 0; b < (unsigned int)(0x10000 >> i); b++)
				{
					while (levels[i][b].nodes)
					{
						SpatialNode* node = levels[i][b].nodes;
						levels[i][b].nodes = levels[i][b].nodes->nextHashLink;
						delete node;
						nodesOut--;
					}
					while (levels[i][b].treeNodes)
					{
						SpatialTreeNode* node = levels[i][b].treeNodes;
						levels[i][b].treeNodes = levels[i][b].treeNodes->next;
						delete node;
					}
				}
			}
		}
		while (freeNodes)
		{
			SpatialNode* node = freeNodes;
			freeNodes = node->nextHashLink;
			delete node;
		}
		while (freeNodes2)
		{
			SpatialNode* node = freeNodes2;
			freeNodes2 = node->nextHashLink;
			delete node;
		}
		while (freeTreeNodes)
		{
			SpatialTreeNode* node = freeTreeNodes;
			freeTreeNodes = node->next;
			delete node;
		}
	}

	SpatialTreeNode* SpatialHash::findTreeNode(int level, int hash, const Vector3int32& grid)
	{
		SpatialTreeNode* node = levels[level][hash].treeNodes;
		while (node)
		{
			if (node->gridId == grid)
				return node;
			node = node->next;
		}
		return NULL;
	}

	void SpatialHash::addNode(int level, Primitive* p, const Vector3int32& grid)
	{
		int hash = getHash(level, grid);

		++nodesOut;
		SpatialNode* node = newNode(level, hash, grid);

		node->primitive = p;
		node->gridId = grid;
		node->hashId = hash;

		SpatialNode* oldNodes = p->spatialNodes;
		p->spatialNodes = node;
		node->nextPrimitiveLink = oldNodes;
		node->prevPrimitiveLink = NULL;
		if (oldNodes)
			oldNodes->prevPrimitiveLink = node;

		SpatialNode* linkedNode = levels[level][hash].nodes;
		node->nextHashLink = linkedNode;
		levels[level][hash].nodes = node;

		int numNodes = 1;
		Vector3int32 levelGrid = grid;
		int childHash = -1;
		bool linkTree = true;

		for (int i = level; i < spatialHashLevels; i++)
		{
			if (i > level)
			{
				levelGrid.x >>= 1;
				levelGrid.y >>= 1;
				levelGrid.z >>= 1;
				hash = getHash(i, levelGrid);
				linkedNode = levels[i][hash].nodes;
			}

			for (; linkedNode; linkedNode = linkedNode->nextHashLink)
			{
				++numNodes;

				Primitive* linkedP = linkedNode->primitive;
				if (linkedP != p && linkedNode->gridId == levelGrid)
				{
					if (!Primitive::getContact(p, linkedP))
						contactManager->onNewPair(p, linkedP);
				}
			}

			if (i > level && linkTree)
			{
				SpatialTreeNode* tree = findTreeNode(i, hash, levelGrid);
				if (!tree)
					tree = newTreeNode(i, hash, levelGrid);

				int shift = i - level - 1;
				int child = ((grid.x >> shift) & 1) + 2 * (((grid.y >> shift) & 1) + 2 * ((grid.z >> shift) & 1));
				unsigned char bit = (unsigned char)(1 << child);
				if (tree->childMask & bit)
				{
					linkTree = false;
				}
				else
				{
					tree->childMask |= bit;
					tree->children[child] = (unsigned short)childHash;
				}
			}
			childHash = hash;
		}

		if (node->level > 0)
			addTreePairs(static_cast<SpatialLevelNode*>(node)->treeNode, p);

		maxBucket = std::max(maxBucket, numNodes);
	}

	std::pair<Vector3int32, Vector3int32> __cdecl sub_00659370(
		int fromLevel,
		int toLevel,
		const std::pair<Vector3int32, Vector3int32>& source);

	// (009625a8) the level grows (with an early stop through 005e5f00 / gridSize 009625ac). INFERRED: placeholder name
	void __cdecl sub_00659b60(int& level, Primitive* p, const Extents& extents, Vector3int32& min, Vector3int32& max);
}

bool __cdecl intersects(const RBX::Vector3int32* a, const RBX::Vector3int32* b);

namespace RBX
{
	// max) directly, otherwise the box of the lower-level primitive is shifted up to the higher level first. INFERRED:
	bool SpatialHash::shareCommonGrid(Primitive* me, Primitive* other)
	{
		if (!me->spatialNodes || !other->spatialNodes)
			return false;

		int meLevel = me->spatialNodes->level;
		int otherLevel = other->spatialNodes->level;

		if (meLevel == otherLevel)
			return intersects(&me->oldSpatialMin, &other->oldSpatialMin);

		Primitive* high = meLevel > otherLevel ? me : other;
		Primitive* low = high == me ? other : me;

		std::pair<Vector3int32, Vector3int32> lowBox = sub_00659370(low->spatialNodes->level, high->spatialNodes->level,
			*reinterpret_cast<const std::pair<Vector3int32, Vector3int32>*>(&low->oldSpatialMin));

		return intersects(&high->oldSpatialMin, &lowBox.first);
	}

	void SpatialHash::onPrimitiveAdded(Primitive* p)
	{
		Vector3int32 newMin;
		Vector3int32 newMax;
		int level;
		sub_00659b60(level, p, p->getFastFuzzyExtents(), newMin, newMax);

		p->oldSpatialMin = newMin;
		p->oldSpatialMax = newMax;

		for (int i = newMin.x; i <= newMax.x; i++)
		{
			for (int j = newMin.y; j <= newMax.y; j++)
			{
				for (int k = newMin.z; k <= newMax.z; k++)
					addNode(level, p, Vector3int32(i, j, k));
			}
		}
	}
}
