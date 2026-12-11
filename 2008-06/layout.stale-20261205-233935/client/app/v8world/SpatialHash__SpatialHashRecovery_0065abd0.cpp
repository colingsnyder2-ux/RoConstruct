// =============================================================================
// SpatialHash__SpatialHashRecovery_0065abd0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/SpatialHash__SpatialHashRecovery_0065abd0.cpp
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

#include "v8world/SpatialHash2008.h"
#include "v8world/Primitive2008.h"
#ifdef SPATIALHASH_HEADER_DECLARES_RELEASE_UNSHARED
#include "v8world/Contact2008.h"
#include "v8world/ContactManager2008.h"
#endif

namespace RBX
{
	void SpatialHash::onPrimitiveExtentsChanged(Primitive* p)
	{
		onPrimitiveExtentsChanged(p, p->getFastFuzzyExtents());
	}

#ifdef SPATIALHASH_HEADER_DECLARES_GRID_QUERIES

	void SpatialHash::getPrimitivesInGrid(int level, const Vector3int32& grid, G3D::Array<Primitive*>& found)
	{
		int hash = getHash(level, grid);
		SpatialNode* node = levels[level][hash].nodes;
		while (node)
		{
			if (node->gridId == grid)
				found.append(node->primitive);
			node = node->nextHashLink;
		}
	}

	// INFERRED: overload name from the donor getPrimitivesInGrid(grid, found) signature.
	void SpatialHash::getPrimitivesInGrid(const Vector3int32& grid, G3D::Array<Primitive*>& found)
	{
		Vector3int32 levelGrid = grid;
		for (int level = 0; level < spatialHashLevels; ++level)
		{
			getPrimitivesInGrid(level, levelGrid, found);
			levelGrid.x >>= 1;
			levelGrid.y >>= 1;
			levelGrid.z >>= 1;
		}
	}

	// INFERRED: the name (no symbol evidence).
	void SpatialHash::onPrimitivesExtentsChanged(const G3D::Array<Primitive*>& primitives)
	{
		for (int i = 0; i < primitives.size(); ++i)
		{
			Primitive* p = primitives[i];
			onPrimitiveExtentsChanged(p, p->fuzzyExtents);
		}
	}
#endif

#ifdef SPATIALHASH_HEADER_DECLARES_RELEASE_UNSHARED
	// collected, then contactManager (+8)->onReleasePair(p, other) 0060cc00 for each. INFERRED: the name.
	void SpatialHash::releaseUnsharedContacts(Primitive* p)
	{
		extraNodes.clear();
		Contact* contact = p->getFirstContact();
		while (contact)
		{
			Primitive* other = contact->otherPrimitive(p);
			contact = p->getNextContact(contact);
			if (!shareCommonGrid(p, other))
				extraNodes.append(other);
		}
		for (int i = 0; i < extraNodes.size(); ++i)
			contactManager->onReleasePair(p, extraNodes[i]);
	}
#endif

#ifdef SPATIALHASH_HEADER_DECLARES_DESTROY_NODE
	// (removeNodeFromHash 00659830, releaseTreeNode 006597d0, removeTreeChild 00659920). INFERRED: helper names.
	void SpatialHash::destroyNode(SpatialNode* destroy)
	{
		SpatialNode* nextPrimitiveLink = destroy->nextPrimitiveLink;
		SpatialNode* prevPrimitiveLink = destroy->prevPrimitiveLink;
		if (nextPrimitiveLink)
			nextPrimitiveLink->prevPrimitiveLink = prevPrimitiveLink;
		if (prevPrimitiveLink)
			prevPrimitiveLink->nextPrimitiveLink = nextPrimitiveLink;
		else
			destroy->primitive->spatialNodes = nextPrimitiveLink;

		removeNodeFromHash(destroy);

		int hash = destroy->hashId;
		Vector3int32 grid = destroy->gridId;
		int startLevel = destroy->level;
		int sharedCount = 0;
		bool sharedAbove = false;
		for (int level = startLevel; level < spatialHashLevels && !sharedAbove; ++level)
		{
			if (level > startLevel)
			{
				grid.x >>= 1;
				grid.y >>= 1;
				grid.z >>= 1;
				hash = getHash(level, grid);
			}
			for (SpatialNode* node = levels[level][hash].nodes; node; node = node->nextHashLink)
			{
				if (node->gridId == grid)
				{
					if (level != 0)
					{
						sharedAbove = true;
						break;
					}
					++sharedCount;
				}
			}
		}

		if (destroy->level > 0)
		{
			SpatialTreeNode* tree = static_cast<SpatialLevelNode*>(destroy)->treeNode;
			if (--tree->refCount == 0 && tree->childMask == 0)
			{
				releaseTreeNode(tree);
				removeTreeChild(tree->level, tree->gridId);
			}
		}
		else if (sharedCount == 0)
		{
			removeTreeChild(0, destroy->gridId);
		}

		if (destroy->level == 0)
		{
			destroy->nextHashLink = freeNodes;
			--nodesOut;
			freeNodes = destroy;
		}
		else
		{
			destroy->nextHashLink = freeNodes2;
			--nodesOut;
			freeNodes2 = destroy;
		}
	}
#endif
}
