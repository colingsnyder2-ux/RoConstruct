// =============================================================================
// V8worldMiscI.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/V8worldMiscI.cpp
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

// 2008-06 native SpatialHash grid lookups 0065a6f0 and 0065a7d0 (inactive).
// INFERRED: the target inlines G3D::Array::append (recursive in the vendor header, so the compiler normally leaves it out of
// line; its recursive inner call is the separate instance 0059a190). Forcing the inline expansion reproduces 0065a6f0.
#define inline __forceinline
#include <G3D/Array.h>
#undef inline
#include "v8world/SpatialHash2008.h"
#include "v8world/Primitive2008.h"

namespace RBX
{
	// 0065a6f0
	void SpatialHash::getPrimitivesAtGrid(int level, const Vector3int32& grid, G3D::Array<Primitive*>& found)
	{
		int hash = getHash(level, grid);

		for (SpatialNode* node = levels[level][hash].nodes; node != NULL; node = node->nextHashLink)
		{
			if (node->gridId.x == grid.x && node->gridId.y == grid.y && node->gridId.z == grid.z)
				found.append(node->primitive);
		}
	}

	// 0065a7d0
	void SpatialHash::getPrimitivesAtAllLevels(const Vector3int32& grid, G3D::Array<Primitive*>& found)
	{
		Vector3int32 g = grid;

		for (int level = 0; level < spatialHashLevels; level++)
		{
			getPrimitivesAtGrid(level, g, found);
			g.x >>= 1;
			g.y >>= 1;
			g.z >>= 1;
		}
	}

	// 00659920 (`ret 8`; caller destroyNode 0065a080): clears the child bit (x + 2y + 4z of the original grid at each depth) in
	// the tree node of every level above `level` and releases tree nodes that end up unreferenced and childless, stopping at
	// the first one that is still in use. INFERRED name (the 2007 SpatialHash has no tree levels).
	// PARKED: 231 B vs 231 B, 96.1%: only the scheduling of the hash xor chain vs the pushes of the &parentGrid argument differs
	// (target pushes &parentGrid before finishing the hash). Rejected: hash in a local before the call, member-wise
	// parentGrid assignment.
	void SpatialHash::removeTreeChild(int level, const Vector3int32& grid)
	{
		for (int i = level + 1; i < spatialHashLevels; i++)
		{
			int shift = i - level;
			Vector3int32 parentGrid(grid.x >> shift, grid.y >> shift, grid.z >> shift);
			SpatialTreeNode* tree = findTreeNode(i, getHash(i, parentGrid), parentGrid);

			int child = ((grid.x >> (shift - 1)) & 1) + ((grid.y >> (shift - 1)) & 1) * 2 + ((grid.z >> (shift - 1)) & 1) * 4;
			tree->childMask &= ~(1 << child);
			tree->children[child] = 0xffff;

			if (tree->refCount != 0 || tree->childMask != 0)
				break;

			releaseTreeNode(tree);
		}
	}
}

// INFERRED: this is std::vector<pod8>::_Ufill(E* dest, size_t count, const E& val),
// which returns dest + count. The class name is not known, so self is a void*.
// INFERRED: the disassembly pushes only 6 args (add esp,0x18), so this
// declaration has 6 params. The convention and name are unchanged.
// INFERRED: the 5th argument is a pointer-sized struct passed by value, and the
// 6th is an empty tag struct passed by value.

struct E { int v[2]; };
struct Tag { };
struct PtrWrap { const E* p; };

extern "C" int fn_0067ca20(E* dest, unsigned int count, const E* val, void* alloc, PtrWrap val2, Tag tag);

extern "C" E* __fastcall fn_0065ac20(void* self, int unusedEdx, E* dest, unsigned int count, const E& val)
{
    PtrWrap w;
    w.p = &val;
    fn_0067ca20(dest, count, &val, (char*)self + 8, w, Tag());
    return dest + count;
}
