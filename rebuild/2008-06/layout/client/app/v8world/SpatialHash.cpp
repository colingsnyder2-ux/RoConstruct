// =============================================================================
// SpatialHash.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/SpatialHash.cpp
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
#include "v8world/Primitive2008.h"
#ifdef SPATIALHASH_HEADER_DECLARES_RELEASE_UNSHARED
#include "v8world/Contact2008.h"
#include "v8world/ContactManager2008.h"
#include <string.h>
#include <algorithm>
#include <G3D/System.h>
#include <utility>
#include "util/Extents.h"
#include <cmath>
#include <G3D/g3dmath.h>
#include <G3D/Vector3.h>
#include "AppUnit658/Edge.h"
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

	inline SpatialHash::~SpatialHash()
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

	// 00659f90 (INFERRED name, `ret 0xc`; callers addNode 0065a220): a level-0 node comes from the free list +0x6c or a
	SpatialNode* SpatialHash::newNode(int level, int hash, const Vector3int32& grid)
	{
		if (level == 0)
		{
			if (freeNodes)
			{
				SpatialNode* node = freeNodes;
				freeNodes = node->nextHashLink;
				node->hashId = hash;
				node->gridId = grid;
				return node;
			}
			return new SpatialNode();
		}

		SpatialLevelNode* node;
		if (freeNodes2)
		{
			node = static_cast<SpatialLevelNode*>(freeNodes2);
			freeNodes2 = node->nextHashLink;
			node->level = (unsigned short)level;
		}
		else
		{
			node = new SpatialLevelNode((unsigned short)level);
		}

		node->hashId = hash;
		node->gridId = grid;
		node->treeNode = findTreeNode(level, hash, grid);
		if (!node->treeNode)
			node->treeNode = newTreeNode(level, hash, grid);
		node->treeNode->refCount++;
		return node;
	}

	// 00659a10 (INFERRED name, `ret 8`; callers addNode 0065a220 and itself): for every child cell present in the tree node
	void SpatialHash::addTreePairs(SpatialTreeNode* tree, Primitive* p)
	{
		Vector3int32 base(tree->gridId.x * 2, tree->gridId.y * 2, tree->gridId.z * 2);
		for (int child = 0; child < 8; child++)
		{
			if (tree->childMask & (unsigned char)(1 << child))
			{
				Vector3int32 grid;
				grid.x = base.x + (child & 1);
				grid.y = base.y + ((child >> 1) & 1);
				grid.z = base.z + ((child >> 2) & 1);
				for (SpatialNode* node = levels[tree->level - 1][tree->children[child]].nodes; node; node = node->nextHashLink)
				{
					Primitive* other = node->primitive;
					if (other != p && node->gridId == grid)
					{
						if (!Primitive::getContact(p, other))
							contactManager->onNewPair(p, other);
					}
				}
				if (tree->level > 1)
				{
					SpatialTreeNode* childTree = findTreeNode(tree->level - 1, tree->children[child], grid);
					addTreePairs(childTree, p);
				}
			}
		}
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

	void ContactManager::onPrimitivesExtentsChanged(const G3D::Array<Primitive*>& primitives)
	{
		spatialHash->onPrimitivesExtentsChanged(primitives);
	}

	void SpatialHash::onPrimitivesExtentsChanged(const G3D::Array<Primitive*>& primitives)
	{
		for (int i = 0; i < primitives.size(); i++)
			onPrimitiveExtentsChanged(primitives[i], primitives[i]->fuzzyExtents);
	}

	void SpatialHash::onPrimitiveExtentsChanged(Primitive* p, const Extents& fuzzyExtents)
	{
		int level = p->spatialNodes->level;
		Vector3int32 newMin;
		Vector3int32 newMax;
		computeMinMax(level, fuzzyExtents, newMin, newMax);
		if (newMin != p->oldSpatialMin || newMax != p->oldSpatialMax) {
			SpatialBox oldBox = *reinterpret_cast<const SpatialBox*>(&p->oldSpatialMin);
			p->oldSpatialMin = newMin;
			p->oldSpatialMax = newMax;
			const SpatialBox& newBox = *reinterpret_cast<const SpatialBox*>(&p->oldSpatialMin);
			if (oldBox.overlapsOrTouches(newBox)) {
				SpatialBox unionBox = SpatialBox::unionOf(oldBox, newBox);
				changeMinMax(level, p, unionBox, oldBox, newBox);
				releaseUnsharedContacts(p);
			} else {
				changeMinMax(level, p, oldBox, oldBox, newBox);
				releaseUnsharedContacts(p);
				changeMinMax(level, p, newBox, oldBox, newBox);
			}
		}
	}

}

extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: checked-iterator vector<8-byte element>::erase(first, last); layout from disassembly.
struct Elem { unsigned a, b; };
struct Iter { void* cont; Elem* ptr; };
struct Vec8 {
	void* proxy;
	unsigned pad[2];
	Elem* first;
	Elem* last;
};

extern "C" Iter* __fastcall fn_0065aee0(Vec8* self, int unusedEdx, Iter* out,
	void* firstCont, Elem* firstPtr,
	void* lastCont, Elem* lastPtr)
{
	out->cont = 0;
	if (!self || firstPtr < self->first || firstPtr > self->last)
		_invalid_parameter_noinfo();
	out->cont = self->proxy;
	out->ptr = firstPtr;
	if (self->first > lastPtr || lastPtr > self->last)
		_invalid_parameter_noinfo();
	if (!out->cont || out->cont != self->proxy)
		_invalid_parameter_noinfo();
	if (out->ptr != lastPtr) {
		Elem* end = self->last;
		Elem* newEnd = out->ptr + (end - lastPtr);
		for (Elem* p = lastPtr; p != end; ++p)
			p[out->ptr - lastPtr] = *p;
		self->last = newEnd;
	}
	return out;
}

// INFERRED: std::_Copy_backward_opt for a vector of 8-byte POD elements, with a cdecl-style signature (first, last, destEnd).
struct E { int v[2]; };

extern "C" E* fn_0065a830(E* first, E* last, E* dest)
{
	E* result = dest - (last - first);
	for (; first != last; )
		*--dest = *--last;
	return result;
}

// ---- merged from SpatialHash_computeLevelAndBounds.cpp ----
namespace RBX
{
	int spatialHashAnchoredSize = 0x20; // 009625b4 INFERRED name; original initial value 0x20 (path_verify DATA_CONTENT)

	void sub_00659b60(int& level, Primitive* prim, const Extents& extents, Vector3int32& lo, Vector3int32& hi)
	{
		level = 0;
		SpatialHash::computeMinMax(0, extents, lo, hi);
		while ((hi.z - lo.z + 1) * (hi.y - lo.y + 1) * (hi.x - lo.x + 1) > 100)
		{
			int l = level;
			if (l >= spatialHashLevels - 1)
				break;
			if (prim->getAnchor() && (float)(SpatialHash::gridSize << l) == (float)spatialHashAnchoredSize)
				break;
			level = ++l;
			SpatialHash::computeMinMax(l, extents, lo, hi);
		}
	}

	struct NavKeys
	{
		float leftRightASDW() const;
	};
	static const float kNavLeft = -1.0f; // 0081c3b8 original data
	float NavKeys::leftRightASDW() const
	{
		if (((const unsigned char*)this)[6]) return 1.0f;
		if (((const unsigned char*)this)[7]) return kNavLeft;
		return 0.0f;
	}
}

float g_0081c3b8 = -1.0f; // original data at 0081c3b8
struct S { float f(); };

// ---- merged from SpatialHash_changeMinMax.cpp ----
namespace RBX
{
	void SpatialHash::changeMinMax(int level, Primitive* p, const SpatialBox& change, const SpatialBox& oldBox, const SpatialBox& newBox)
	{
		for (int i = change.low.x; i <= change.high.x; ++i) {
			for (int j = change.low.y; j <= change.high.y; ++j) {
				for (int k = change.low.z; k <= change.high.z; ++k) {
					Vector3int32 grid(i, j, k);
					bool inNew = newBox.contains(grid);
					bool inOld = oldBox.contains(grid);
					if (inNew) {
						if (!inOld)
							addNode(level, p, grid);
					} else if (inOld) {
						destroyNode(findNode(p, grid));
					}
				}
			}
		}
	}
}

namespace RBX
{
	void SpatialHash::onPrimitiveRemoved(Primitive* p)
	{
		while (p->spatialNodes != NULL)
			destroyNode(p->spatialNodes);
	}
}

namespace RBX
{
	void SpatialHash::getPrimitivesAtGrid(int level, const Vector3int32& grid, G3D::Array<Primitive*>& found)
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

	void SpatialHash::getPrimitivesAtAllLevels(const Vector3int32& grid, G3D::Array<Primitive*>& found)
	{
		Vector3int32 levelGrid = grid;
		for (int level = 0; level < spatialHashLevels; ++level)
		{
			getPrimitivesAtGrid(level, levelGrid, found);
			levelGrid.x >>= 1;
			levelGrid.y >>= 1;
			levelGrid.z >>= 1;
		}
	}

}

namespace RBX
{
	Vector3int32 SpatialHash::realToHashGrid(int level, const G3D::Vector3& realPoint)
	{
		float recip = 1.0f / (float)(gridSize << level);
		return Vector3int32(
			(int)std::floor(realPoint.x * recip),
			(int)std::floor(realPoint.y * recip),
			(int)std::floor(realPoint.z * recip));
	}

	Extents SpatialHash::hashGridToRealExtents(int level, const G3D::Vector3& hashGrid)
	{
		float size = (float)(gridSize << level);
		return Extents(hashGrid * size, G3D::Vector3(hashGrid.x + 1.0f, hashGrid.y + 1.0f, hashGrid.z + 1.0f) * size);
	}

	// Level-free spellings used by some analog callers (level 0).
	Vector3int32 SpatialHash::realToHashGrid(const G3D::Vector3& realPoint)
	{
		return realToHashGrid(0, realPoint);
	}

	Extents SpatialHash::hashGridToRealExtents(const G3D::Vector3& hashGrid)
	{
		return hashGridToRealExtents(0, hashGrid);
	}
}

namespace RBX
{
	Edge::Edge(Primitive* prim0, Primitive* prim1)
		: edgeState(Sim::UNDEFINED),
		  prim0(prim0),
		  prim1(prim1),
		  index0(-1),
		  index1(-1),
		  inEdgeList(false)
	{
	}

	void Edge::setPrimitive(int i, Primitive* p)
	{
		if (i == 0)
			prim0 = p;
		else
			prim1 = p;
	}
}

#ifdef SPATIALHASH_HEADER_DECLARES_NODE_HELPERS

namespace RBX
{
	void SpatialHash::releaseTreeNode(SpatialTreeNode* node)
	{
		SpatialTreeNode** temp = &levels[node->level][node->hashId].treeNodes;
		while (*temp != node)
			temp = &(*temp)->next;
		*temp = node->next;
		node->next = freeTreeNodes;
		freeTreeNodes = node;
	}

	void SpatialHash::removeNodeFromHash(SpatialNode* remove)
	{
		SpatialNode** temp = &levels[remove->level][remove->hashId].nodes;
		while (*temp != remove)
			temp = &(*temp)->nextHashLink;
		*temp = remove->nextHashLink;
	}

	SpatialNode* SpatialHash::findNode(Primitive* p, const Vector3int32& grid)
	{
		int level = p->spatialNodes->level;
		int hash = getHash(level, grid);
		SpatialNode* result = levels[level][hash].nodes;
		while (result->primitive != p || result->gridId != grid)
		{
			result = result->nextHashLink;
			if (!result)
				break;
		}
		return result;
	}
}
#endif
