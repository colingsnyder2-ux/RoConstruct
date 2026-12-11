// 2008-06 native RBX::SpatialHash 0065abd0 (inactive); forwards the primitive's fast fuzzy extents to 0065a950.
#include "v8world/SpatialHash2008.h"
#include "v8world/Primitive2008.h"
#ifdef SPATIALHASH_HEADER_DECLARES_RELEASE_UNSHARED
#include "v8world/Contact2008.h"
#include "v8world/ContactManager2008.h"
#endif

namespace RBX
{
	// 0065abd0
	void SpatialHash::onPrimitiveExtentsChanged(Primitive* p)
	{
		onPrimitiveExtentsChanged(p, p->getFastFuzzyExtents());
	}

#ifdef SPATIALHASH_HEADER_DECLARES_GRID_QUERIES
	// GUARDED: v8world/SpatialHash2008.h (not owned here) does not declare these three members. Header proposal, after
	// shareCommonGrid:
	//   void getPrimitivesInGrid(int level, const Vector3int32& grid, G3D::Array<Primitive*>& found);   // 0065a6f0
	//   void getPrimitivesInGrid(const Vector3int32& grid, G3D::Array<Primitive*>& found);              // 0065a7d0
	//   void onPrimitivesExtentsChanged(const G3D::Array<Primitive*>& primitives);                     // 0065abf0

	// 0065a6f0 (registry placeholder func_0065a6f0; thiscall `ret 0xc`; callers 0065a809 and the extents query 0065ad64).
	// Donor SpatialHash::getPrimitivesInGrid with the 2008 grid level: getHash(level, grid) (0xffff >> level mask), the
	// level's bucket vector at +0xc + level * 0x18 (checked operator[], _invalid_parameter_noinfo), then the hash chain
	// (+4) collecting node->primitive for nodes whose gridId (+0x14) equals grid (inline G3D::Array::append, out-of-line
	// resize 00599a70 / aliasing append 0059a190).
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

	// 0065a7d0 (registry placeholder func_0065a7d0; `ret 8`; caller ContactManager 0060d397): the grid copied to a
	// local, one 0065a6f0 call per grid level (levelCount 009625a8), each grid component shifted right by one per level.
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

	// 0065abf0 (registry placeholder func_0065abf0; `ret 4`; only caller ContactManager 0060cc62, `mov ecx, [ecx]` then a
	// tail jump, beside the 0060cc50 -> 0065abd0 forwarder): for each primitive of the array, 0065a950 with the
	// primitive's cached fuzzyExtents (+0x80, read directly; SpatialHash is a friend of Primitive).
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
	// 0065a870 (registry placeholder func_0065a870; thiscall `ret 4`; callers 0065a950 at 0065aa79 / 0065aaa1). GUARDED:
	// needs `void releaseUnsharedContacts(Primitive* p);` in v8world/SpatialHash2008.h, its +0x80 G3D::Array typed
	// G3D::Array<Primitive*> (this body appends contact partners to it and passes them to the pair release), and
	// `void onReleasePair(Primitive* p0, Primitive* p1);` (0060cc00) in v8world/ContactManager2008.h.
	// Body: the +0x80 array cleared (resize(0) 00599a70), each contact of p (getFirstContact 005e7bd0 / getNextContact
	// 005e7be0) whose other primitive (+0xc / +0x10) no longer shares a grid cell with p (shareCommonGrid 006593d0) is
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
	// 0065a080 (registry placeholder func_0065a080; thiscall `ret 4`; callers 0065a6ad and onPrimitiveRemoved 0065aad6).
	// Donor SpatialHash::destroyNode in its 2008 grid-level form: unlink from the primitive's node list (+8 / +0xc,
	// head Primitive +0x64), removeNodeFromHash 00659830, then look for another node in the same cell at this level and
	// above (grid shifted right per level, getHash(level, grid)); a level-0 hit only counts, a hit above level 0 stops
	// the search. A level > 0 node drops its tree node's reference (+0x14) and, when the tree node is unreferenced and
	// childless (+0x12), destroys it (006597d0) and clears it from its parents (00659920); an unshared level-0 cell is
	// cleared from its parents too. The node goes back on the level-0 (+0x6c) or level > 0 (+0x70) free list and
	// nodesOut (+0x78) drops. GUARDED: needs the header declarations of destroyNode and the three helpers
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

// 2008-06 native RBX::SpatialHash (inactive); evidence in native-headers/v8world/SpatialHash2008.h.
#include <string.h>
#include <algorithm>
#include <G3D/System.h>
#include <utility>

namespace RBX
{
	// 0065b4e0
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

	// 0065b1b0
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

	// 00659670 (registry func_00659670, `ret 0xc`; callers newNode 00659f90 and addNode 0065a220): walks the tree-node
	// chain of levels[level][hash] (.treeNodes +4, next +0x28) for the node whose grid (+0x1c..+0x24) equals grid.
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

	// 0065a220 (registry func_0065a220, `ret 0xc`): donor SpatialHash::addNode for one grid level, then the same pair search
	// in each coarser level (grid >> 1 per level up to spatialHashLevels 009625a8), linking the cell into the tree nodes
	// (00659670 find / 006596d0 new; child bit x + 2y + 4z of the original grid at that depth) until a child is already
	// present; a level > 0 node then pairs against its tree (00659a10). onNewPair 0060d8b0 through contactManager +0x8,
	// Primitive::getContact 005e7d30, nodesOut +0x78, maxBucket +0x7c (std::max form).
	// PARKED (batch 29, 698 B vs 695 B): same stack frame, call order and control flow; the residue is register
	// allocation only (target keeps grid in edi / the node in ebp and the bucket pointer in ebx, so the child bit uses bl;
	// here grid is ebp and the bit goes through dl/cl). Rejected: `childMask & (1 << child)` inline (731 B), the
	// coarser grid as `Vector3int32(x >> 1, y >> 1, z >> 1)` (699 B, worse shift order), reading childMask into a local
	// first (no change). Kept: getHash written x, y, z (donor order) halves the diff against the z, y, x spelling.
	// Batch 37 rejected: getHash as the rbxgs donor two-statement form (`int result = ...; result &= mask;`, unchanged
	// 698 B), `childMask & (unsigned char)(1 << child)` inline in both uses (732 B), the openrbx insertNodeToPrimitive
	// helper inlined for the node stores (unchanged 698 B). The hash itself already matches (z, y, x products, same
	// xor association); the residue is the this / grid / node register permutation (target ebx / edi / ebp).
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
	// fresh 0x24-byte node and is returned as is (a fresh one is not filled in, addNode stores primitive / grid / hash
	// itself); a higher level takes the second free list +0x70 or a fresh 0x28-byte SpatialLevelNode, stores the hash and
	// grid, finds (00659670) or builds (006596d0) the tree node of its cell and counts a reference on it.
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
	// (childMask +0x12) the nodes of its hash chain one level down (children[] holds the hash) that sit in the doubled
	// grid cell and are not yet paired with p start a contact pair (onNewPair 0060d8b0); a child above level 1 is a tree
	// node of its own (00659670) and is walked the same way.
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

	// 00659370 (placeholder sub_00659370, body in native-classes/Inferred_00659370.cpp): the int box shifted from one
	// grid level to another. Declared here exactly as that unit defines it.
	std::pair<Vector3int32, Vector3int32> __cdecl sub_00659370(int fromLevel, int toLevel, const std::pair<Vector3int32, Vector3int32>& source);

	// 00659b60 (registry placeholder func_00659b60; cdecl, `ret`; caller onPrimitiveAdded 0065a4e0): level = 0, the
	// extents' integer box at that level (00659510); while the box holds more than 100 cells and level < levels - 1
	// (009625a8) the level grows (with an early stop through 005e5f00 / gridSize 009625ac). INFERRED: placeholder name
	// and parameter types (the pushes at 0065a50b..0065a51e: &level, p, extents, &min, &max). Body not recovered here.
	void __cdecl sub_00659b60(int& level, Primitive* p, const Extents& extents, Vector3int32& min, Vector3int32& max);
}

// 00659330 (cdecl int-box overlap, body in native-classes/DonorCtx_00659330.cpp, declared as it defines it).
bool __cdecl intersects(const RBX::Vector3int32* a, const RBX::Vector3int32* b);

namespace RBX
{
	// 006593d0 (registry placeholder func_006593d0; caller onPrimitiveExtentsChanged / the pair release path): both
	// primitives need a spatial node (+0x64); equal levels (+0x20) test the two old spatial boxes (+0x68: min, +0x74:
	// max) directly, otherwise the box of the lower-level primitive is shifted up to the higher level first. INFERRED:
	// the box view of oldSpatialMin / oldSpatialMax as one pair (the two members are contiguous).
	// PARKED (batch 46): 142 B, same instructions and control flow, register permutation only (target: me edi, other
	// eax, high esi; here me esi, other edx, high edi). Rejected: level reads inline in both compares (144 B), named
	// SpatialNode locals tested one by one (144 B).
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

	// 0065a4e0 (registry func_0065a4e0; `ret 4`; donor SpatialHash::onPrimitiveAdded, reached through the
	// ContactManager::onPrimitiveAdded forwarder 0060cc30): the primitive's grid level and integer box from its fast fuzzy
	// extents (getFastFuzzyExtents 005e7a50, then the cdecl level/box helper 00659b60), cached in oldSpatialMin (+0x68)
	// / oldSpatialMax (+0x74), then one addNode 0065a220 per cell, x outermost and z innermost.
	// PARKED (batch 56): 205 B vs 233 B, same calls and loop nest. The target keeps `this` in ebp and max.z in ebx (push
	// ebx, frame 0x2c with its own level slot at +0x14, y counter in the p argument slot, grid x / y stored once per y
	// iteration); this build spills `this`, puts level in the p slot and stores all three grid words per call. Rejected:
	// the donor `const Extents& extents` local before the call (getFastFuzzyExtents moves ahead of the pushes, worse);
	// level declared after newMin / newMax (identical codegen).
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

// 2008-06 native ContactManager forwarder 0060cc60 and SpatialHash 0065abf0 (inactive): batch variant of
// onPrimitiveExtentsChanged over a G3D::Array<Primitive*>.

namespace RBX
{
	// 0060cc60
	void ContactManager::onPrimitivesExtentsChanged(const G3D::Array<Primitive*>& primitives)
	{
		spatialHash->onPrimitivesExtentsChanged(primitives);
	}

	// 0065abf0
	void SpatialHash::onPrimitivesExtentsChanged(const G3D::Array<Primitive*>& primitives)
	{
		for (int i = 0; i < primitives.size(); i++)
			onPrimitiveExtentsChanged(primitives[i], primitives[i]->fuzzyExtents);
	}
}

// 2008-06 native RBX::SpatialHash::onPrimitiveExtentsChanged 0065a950 with its helpers changeMinMax 0065a5d0 and
// SpatialBox::unionOf 006595d0 (skeletons: mined analogs src/2008-06/0065a950.cpp / 0065a5d0.cpp / 006595d0.cpp).
// SpatialHash2008.h is read-only and lacks SpatialBox / changeMinMax / computeMinMax, so this unit includes the copy in
// native-headers/_scratch_spatial (original plus those declarations); drop the /I flag when the owner adds them.
#include "util/Extents.h"
#include <cmath>
#include <G3D/g3dmath.h>

namespace RBX
{
	// 0065a950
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

	// 006595d0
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
