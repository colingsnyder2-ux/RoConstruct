// =============================================================================
// AddrRange_00606000-00607fff.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/AddrRange_00606000-00607fff.cpp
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

// INFERRED: the target inlines G3D::Array::append (recursive in the vendor header, so the compiler normally leaves it out of
#define inline __forceinline
#include <G3D/Array.h>
#undef inline
#include "v8world/SpatialHash2008.h"
#include "v8world/Primitive2008.h"

namespace RBX
{

	// the first one that is still in use. INFERRED name (the 2007 SpatialHash has no tree levels).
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

#define NATIVE_PRIMITIVE_NATIVE_BODY
#include <utility>
#include <G3D/CoordinateFrame.h>
#include <G3D/Vector2.h>
#include <G3D/Vector3int16.h>
#include "AppUnit658/Edge.h"
#include "v8kernel/KernelIndex.h"
#include "v8world/Geometry2008.h"
#include "util/Guid.h"
#include "util/Vector3int32.h"
#include "util/Extents.h"
#include "util/SurfaceType.h"
#include "util/ComputeProp.h"
#include "util/NormalId.h"
#include "v8kernel/Connector2008.h"
#include "v8world/Contact2008.h"
#include "v8world/Block2008.h"
#include "leaves2008/BlockBlockContact2008.h"

namespace RBX
{
	inline Block* BlockBlockContact::block(int i)
	{
		return static_cast<Block*>(getPrimitive(i)->getGeometry());
	}

	// Direct geometry-pointer load: Edge::prim0[i] (+0xc) -> Primitive::geometry (+0x9c).
	#define GEO_BLOCK(i) ((Block*)(*(char**)(*(char**)((char*)this + 0xc + 4*(i)) + 0x9c)))

}

bool __cdecl intersects(const RBX::Vector3int32* a, const RBX::Vector3int32* b)
{
	if (a[0].x <= b[1].x &&
		a[0].y <= b[1].y &&
		a[0].z <= b[1].z &&
		a[1].y >= b[0].y &&
		a[1].x >= b[0].x &&
		a[1].z >= b[0].z)
		return true;
	return false;
}

// INFERRED: free helper next to Inferred_00659460.cpp (cell index of a point at a hash level): 006594b0 (94 B, cdecl,
#include <G3D/Vector3.h>

namespace RBX
{

	struct CellBounds { G3D::Vector3 lo, hi; CellBounds(const G3D::Vector3& l, const G3D::Vector3& h) : lo(l), hi(h) {} };   // INFERRED: six floats at +0..0x14

	CellBounds sub_006594b0(int shift, const G3D::Vector3& value)
	{
		G3D::Vector3 hiScaled = (value + G3D::Vector3(1.0f, 1.0f, 1.0f)) * (float)(SpatialHash::gridSize << shift);
		G3D::Vector3 loScaled = value * (float)(SpatialHash::gridSize << shift);
		return CellBounds(loScaled, hiScaled);
	}

}
