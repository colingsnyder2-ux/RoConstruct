// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
#include "v8world/Joints2008.h"
#include "v8world/SimJobStage2008.h"
#include "v8kernel/Kernel2008.h"
#include <G3D/AABox.h>
#include <G3D/CollisionDetection.h>
#endif

namespace RBX
{
	void SpatialHash::onPrimitiveExtentsChanged(Primitive* p)
	{
		onPrimitiveExtentsChanged(p, p->getFastFuzzyExtents());
	}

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
	    : field0(0),
	      world(world),
	      contactManager(contactManager),
	      freeNodes(0),
	      freeNodes2(0),
	      freeTreeNodes(0),
	      nodesOut(0),
	      maxBucket(0)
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
				for (SpatialNode* node = levels[tree->level - 1][tree->children[child]].nodes; node;
				    node = node->nextHashLink)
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
	    int fromLevel, int toLevel, const std::pair<Vector3int32, Vector3int32>& source);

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
		if (newMin != p->oldSpatialMin || newMax != p->oldSpatialMax)
		{
			SpatialBox oldBox = *reinterpret_cast<const SpatialBox*>(&p->oldSpatialMin);
			p->oldSpatialMin = newMin;
			p->oldSpatialMax = newMax;
			const SpatialBox& newBox = *reinterpret_cast<const SpatialBox*>(&p->oldSpatialMin);
			if (oldBox.overlapsOrTouches(newBox))
			{
				SpatialBox unionBox = SpatialBox::unionOf(oldBox, newBox);
				changeMinMax(level, p, unionBox, oldBox, newBox);
				releaseUnsharedContacts(p);
			}
			else
			{
				changeMinMax(level, p, oldBox, oldBox, newBox);
				releaseUnsharedContacts(p);
				changeMinMax(level, p, newBox, oldBox, newBox);
			}
		}
	}

}

extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: checked-iterator vector<8-byte element>::erase(first, last); layout from disassembly.
struct Elem
{
	unsigned a, b;
};

struct Iter
{
	void* cont;
	Elem* ptr;
};

struct Vec8
{
	void* proxy;
	unsigned pad[2];
	Elem* first;
	Elem* last;
};

extern "C" Iter* __fastcall fn_0065aee0(
    Vec8* self, int unusedEdx, Iter* out, void* firstCont, Elem* firstPtr, void* lastCont, Elem* lastPtr)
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
	if (out->ptr != lastPtr)
	{
		Elem* end = self->last;
		Elem* newEnd = out->ptr + (end - lastPtr);
		for (Elem* p = lastPtr; p != end; ++p)
			p[out->ptr - lastPtr] = *p;
		self->last = newEnd;
	}
	return out;
}

// INFERRED: std::_Copy_backward_opt for a vector of 8-byte POD elements, with a cdecl-style signature (first, last, destEnd).
struct E
{
	int v[2];
};

extern "C" E* fn_0065a830(E* first, E* last, E* dest)
{
	E* result = dest - (last - first);
	for (; first != last;)
		*--dest = *--last;
	return result;
}

namespace RBX
{
	int spatialHashAnchoredSize =
	    0x20; // 009625b4 INFERRED name; original initial value 0x20 (path_verify DATA_CONTENT)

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
}

struct S
{
	float f();
};

namespace RBX
{
	void SpatialHash::changeMinMax(
	    int level, Primitive* p, const SpatialBox& change, const SpatialBox& oldBox, const SpatialBox& newBox)
	{
		for (int i = change.low.x; i <= change.high.x; ++i)
		{
			for (int j = change.low.y; j <= change.high.y; ++j)
			{
				for (int k = change.low.z; k <= change.high.z; ++k)
				{
					Vector3int32 grid(i, j, k);
					bool inNew = newBox.contains(grid);
					bool inOld = oldBox.contains(grid);
					if (inNew)
					{
						if (!inOld)
							addNode(level, p, grid);
					}
					else if (inOld)
					{
						destroyNode(findNode(p, grid));
					}
				}
			}
		}
	}

	void SpatialHash::onPrimitiveRemoved(Primitive* p)
	{
		while (p->spatialNodes != NULL)
			destroyNode(p->spatialNodes);

		// 0065aac0: the box becomes empty and every pair the primitive still has is released
		p->oldSpatialMin = Vector3int32(0x7fffffff, 0x7fffffff, 0x7fffffff);
		p->oldSpatialMax = Vector3int32(-0x7fffffff, -0x7fffffff, -0x7fffffff);

		extraNodes.clear();
		Contact* contact = p->getFirstContact();
		while (contact)
		{
			Primitive* other = contact->otherPrimitive(p);
			contact = p->getNextContact(contact);
			extraNodes.append(other);
		}
		for (int i = 0; i < extraNodes.size(); ++i)
			contactManager->onReleasePair(p, extraNodes[i]);
	}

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

	Vector3int32 SpatialHash::realToHashGrid(int level, const G3D::Vector3& realPoint)
	{
		float recip = 1.0f / (float)(gridSize << level);
		return Vector3int32((int)std::floor(realPoint.x * recip), (int)std::floor(realPoint.y * recip),
		    (int)std::floor(realPoint.z * recip));
	}

	Extents SpatialHash::hashGridToRealExtents(int level, const G3D::Vector3& hashGrid)
	{
		float size = (float)(gridSize << level);
		return Extents(hashGrid * size, G3D::Vector3(hashGrid.x + 1.0f, hashGrid.y + 1.0f, hashGrid.z + 1.0f) * size);
	}

	Vector3int32 SpatialHash::realToHashGrid(const G3D::Vector3& realPoint)
	{
		return realToHashGrid(0, realPoint);
	}

	Extents SpatialHash::hashGridToRealExtents(const G3D::Vector3& hashGrid)
	{
		return hashGridToRealExtents(0, hashGrid);
	}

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

namespace RBX
{
	static __forceinline Vector3int32 vmin(const Vector3int32& a, const Vector3int32& b)
	{
		return Vector3int32(std::min(b.x, a.x), std::min(b.y, a.y), std::min(b.z, a.z));
	}

	static __forceinline Vector3int32 vmax(const Vector3int32& a, const Vector3int32& b)
	{
		return Vector3int32(std::max(b.x, a.x), std::max(b.y, a.y), std::max(b.z, a.z));
	}

	SpatialBox SpatialBox::unionOf(const SpatialBox& a, const SpatialBox& b)
	{
		return SpatialBox(vmin(a.low, b.low), vmax(a.high, b.high));
	}

	// 006592b0 (cdecl, hidden result first): the cell index of a scaled point: floor of each component to int, z evaluated first
	// (the x87 sequence floors z, y, x through MSVCR90 floor and fistp). INFERRED name; out of line (called from 00659510).
	__declspec(noinline) Vector3int32 floorCells(const G3D::Vector3& v)
	{
		return Vector3int32(G3D::iRound(std::floor(v.x)), G3D::iRound(std::floor(v.y)), G3D::iRound(std::floor(v.z)));
	}

	// 00659510
	void __cdecl SpatialHash::computeMinMax(int level, const Extents& extents, Vector3int32& min, Vector3int32& max)
	{
		float scale = 1.0f / (float)(gridSize << level);
		G3D::Vector3 lo(extents.min().x * scale, extents.min().y * scale, extents.min().z * scale);
		Vector3int32 lowCell = floorCells(lo);
		min = lowCell;
		scale = 1.0f / (float)(gridSize << level);
		G3D::Vector3 hi(extents.max().x * scale, extents.max().y * scale, extents.max().z * scale);
		Vector3int32 highCell = floorCells(hi);
		max = highCell;
	}
}

#undef _RELEASEASSERT

namespace RBX
{
	// 005e7ce0
	Joint* Primitive::getJoint(Primitive* p0, Primitive* p1)
	{
		Primitive* smaller = p0->joints.edges.size() < p1->joints.edges.size() ? p0 : p1;
		Primitive* other = smaller == p0 ? p1 : p0;
		for (int i = 0; i < smaller->joints.edges.size(); ++i)
		{
			if (smaller->joints.otherPrimitives[i] == other)
				return static_cast<Joint*>(smaller->joints.edges[i]);
		}
		return NULL;
	}
}

//: the constructor 0064d300 and the scalar deleting destructor
// 0064d380 (the destructor is inline; vtable 0084b174 is emitted here).

namespace RBX
{
	// 0064d300
	SimJobStage::SimJobStage(IStage* upstream, World* world) : IWorldStage(upstream, new Kernel(this), world) {}
}

template class std::_Container_base_aux_alloc_real<std::allocator<RBX::SimJob*> >;
template class std::allocator<RBX::SimJob*>;
template class std::allocator<std::_List_nod<RBX::SimJob*, std::allocator<RBX::SimJob*> >::_Node*>;
template class std::allocator<std::_List_nod<RBX::SimJob*, std::allocator<RBX::SimJob*> >::_Node>;

// ---- merged from GridAndRakNetStatics.cpp ----
struct SystemAddress
{
	unsigned int binaryAddress;
	unsigned short port;
};

extern const SystemAddress UNASSIGNED_SYSTEM_ADDRESS;
const SystemAddress UNASSIGNED_SYSTEM_ADDRESS = {0xFFFFFFFF, 0xFFFF};

namespace RBX
{
	// INFERRED: scalar analog of sub_00659460's per-axis math; the caller (ExSpatialHash::computeMinMax) has no recovered source.
	int exToGrid(float value, int level)
	{
		double scale = 1.0 / (double)(SpatialHash::gridSize << level);
		return (int)floor((float)(value * scale));
	}
}

namespace RBX
{
	bool SpatialHash::getNextGrid(Vector3int32& grid, const G3D::Ray& unitRay, float maxDistance)
	{
		int low[3];
		int high[3];
		for (int a = 0; a < 3; a++)
		{
			low[a] = unitRay.direction[a] < 0.0f ? -1 : 0;
			high[a] = unitRay.direction[a] > 0.0f ? 1 : 0;
		}

		G3D::Vector3 gridF((float)grid.x, (float)grid.y, (float)grid.z);
		float maxCheck = maxDistance + 2.0f * (float)gridSize;
		float maxDistanceSquared = maxCheck * maxCheck;

		for (int nz = 1; nz <= 3; nz++)
			for (int i = low[0]; i <= high[0]; i++)
				for (int j = low[1]; j <= high[1]; j++)
					for (int k = low[2]; k <= high[2]; k++)
						if (abs(i) + abs(j) + abs(k) == nz)
						{
							G3D::Vector3 offset((float)i, (float)j, (float)k);
							Extents extents = hashGridToRealExtents(0, gridF + offset);
							G3D::AABox box(extents.min(), extents.max());
							G3D::Vector3 location;
							if (G3D::CollisionDetection::collisionLocationForMovingPointFixedAABox(
							        unitRay.origin, unitRay.direction, box, location))
								if ((location - unitRay.origin).squaredLength() < maxDistanceSquared)
								{
									G3D::Vector3 cell = gridF + offset;
									grid = Vector3int32(
									    (int)std::floor(cell.x), (int)std::floor(cell.y), (int)std::floor(cell.z));
									return true;
								}
						}
		return false;
	}

	void SpatialHash::onAllPrimitivesMoved() {}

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

	void SpatialHash::getPrimitivesTouchingExtents(
	    const Extents& extents, const Primitive* ignore, G3D::Array<Primitive*>& found)
	{
		Vector3int32 min;
		Vector3int32 max;
		G3D::Array<Primitive*> inCell;
		for (int level = 0; level < spatialHashLevels; ++level)
		{
			if (levels[level].size() == 0)
				continue;
			computeMinMax(level, extents, min, max);
			Vector3int32 grid;
			for (grid.x = min.x; grid.x <= max.x; ++grid.x)
			{
				for (grid.y = min.y; grid.y <= max.y; ++grid.y)
				{
					for (grid.z = min.z; grid.z <= max.z; ++grid.z)
					{
						inCell.resize(0, false);
						getPrimitivesAtGrid(level, grid, inCell);
						for (int i = 0; i < inCell.size(); ++i)
						{
							Primitive* p = inCell[i];
							if (p == ignore || found.contains(p))
								continue;
							const Extents& bounds = p->getFastFuzzyExtents();
							if (!(bounds.max().x < extents.min().x) && !(bounds.max().y < extents.min().y) &&
							    !(bounds.max().z < extents.min().z) && !(bounds.min().y > extents.max().y) &&
							    !(bounds.min().x > extents.max().x) && !(bounds.min().z > extents.max().z))
								found.append(p);
						}
					}
				}
			}
		}
	}
}

namespace RBX
{
	std::pair<Vector3int32, Vector3int32> __cdecl sub_00659370(
	    int fromLevel, int toLevel, const std::pair<Vector3int32, Vector3int32>& source)
	{
		int shift = toLevel - fromLevel;

		Vector3int32 second;
		second.x = source.second.x >> shift;
		second.y = source.second.y >> shift;
		second.z = source.second.z >> shift;

		Vector3int32 first;
		first.x = source.first.x >> shift;
		first.y = source.first.y >> shift;
		first.z = source.first.z >> shift;

		return std::pair<Vector3int32, Vector3int32>(first, second);
	}

}

// ---- merged from Intersects.cpp ----
namespace RBX {
void SpatialHash::removeTreeChild(int level, const Vector3int32& grid)
	{
		for (int i = level + 1; i < spatialHashLevels; i++)
		{
			int shift = i - level;
			Vector3int32 parentGrid(grid.x >> shift, grid.y >> shift, grid.z >> shift);
			SpatialTreeNode* tree = findTreeNode(i, getHash(i, parentGrid), parentGrid);

			int child =
			    ((grid.x >> (shift - 1)) & 1) + ((grid.y >> (shift - 1)) & 1) * 2 + ((grid.z >> (shift - 1)) & 1) * 4;
			tree->childMask &= ~(1 << child);
			tree->children[child] = 0xffff;

			if (tree->refCount != 0 || tree->childMask != 0)
				break;

			releaseTreeNode(tree);
		}
	}
}


bool __cdecl intersects(const RBX::Vector3int32* a, const RBX::Vector3int32* b)
{
	if (a[0].x <= b[1].x && a[0].y <= b[1].y && a[0].z <= b[1].z && a[1].y >= b[0].y && a[1].x >= b[0].x &&
	    a[1].z >= b[0].z)
		return true;
	return false;
}

// INFERRED: free helper next to Inferred_00659460.cpp (cell index of a point at a hash level): 006594b0 (94 B, cdecl,

namespace RBX
{
	struct CellBounds
	{
		G3D::Vector3 lo, hi;

		CellBounds(const G3D::Vector3& l, const G3D::Vector3& h) : lo(l), hi(h) {}
	}; // INFERRED: six floats at +0..0x14

	CellBounds sub_006594b0(int shift, const G3D::Vector3& value)
	{
		G3D::Vector3 hiScaled = (value + G3D::Vector3(1.0f, 1.0f, 1.0f)) * (float)(SpatialHash::gridSize << shift);
		G3D::Vector3 loScaled = value * (float)(SpatialHash::gridSize << shift);
		return CellBounds(loScaled, hiScaled);
	}

}
