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

// 2008-06 native RBX::BlockBlockContact loadGeoPairEdgeEdge 00607ea0 / loadGeoPairEdgeEdgePlane 00608030.
// Statement order from the byte-exact mined analogs src/2008-06/00607ea0.cpp and src/2008-06/00608030.cpp.
// Real declarations: native-headers/leaves2008/BlockBlockContact2008.h and its included 2008 engine headers.
// Both functions proved byte-exact (238 B / 296 B) with identity by agent_prove.py 2026-11-19.
//
// GEO_BLOCK(i) loads Primitive::geometry (Primitive +0x9c, documented in Primitive2008.h) from the Edge's
// prim0/prim1 array (Edge +0xc, documented in Edge.h). The byte-exact analogs use the direct field chain
// `bodies[i]->faces`; the public inline accessors getPrimitive(i)->getGeometry() carry an inline-call
// boundary that makes MSVC evaluate the getEdgeVertex argument before the object pointer, changing the
// register/spill plan. The direct field access reproduces the original schedule. No struct is defined here.
//
// The std::pair<int,float> scratch reproduces the analog's `struct Saved { int value; float extent; }`
// stack layout (int in the lower slot +0x10, float in +0x14) without defining a type in this unit.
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
	// donor v8world/Contact.h inline (declared in BlockBlockContact2008.h); needs the complete 2008 Block.
	inline Block* BlockBlockContact::block(int i)
	{
		return static_cast<Block*>(getPrimitive(i)->getGeometry());
	}

	// Direct geometry-pointer load: Edge::prim0[i] (+0xc) -> Primitive::geometry (+0x9c).
	#define GEO_BLOCK(i) ((Block*)(*(char**)(*(char**)((char*)this + 0xc + 4*(i)) + 0x9c)))

	// 00607ea0: the analog loads the two bodies (second/b1 then first/b0) into locals before create, then
	// computes mappedSecond (b1) before mappedFirst (b0). Match that statement order with real classes.
	void BlockBlockContact::loadGeoPairEdgeEdge(int b0, int b1, int edge0, int edge1)
	{
		NormalId edgeNormal0 = block(b0)->getEdgeNormal(edge0);
		NormalId edgeNormal1 = block(b1)->getEdgeNormal(edge1);

		Body* body1 = getPrimitive(b1)->getBody();
		Body* body0 = getPrimitive(b0)->getBody();
		ContactConnector* matched = matchContactConnector(body0, body1, EDGE_EDGE_PAIR, edgeNormal0, edgeNormal1);

		const G3D::Vector3* offset1 = GEO_BLOCK(b1)->getEdgeVertex(edge1);
		const G3D::Vector3* offset0 = GEO_BLOCK(b0)->getEdgeVertex(edge0);
		matched->setEdgeEdge(offset0, offset1, edgeNormal0, edgeNormal1);
	}

	// 00608030: analog loads primitive1 (b1) / primitive0 (b0) bodies before create, computes saved.extent
	// from geometry0 (b0) first, then id1 (b1) before id0 (b0), then stores in setEdgeEdgePlane order.
	void BlockBlockContact::loadGeoPairEdgeEdgePlane(int edgeBody, int planeBody, int edge0, int edge1)
	{
		NormalId edgeNormal0 = block(edgeBody)->getEdgeNormal(edge0);
		NormalId edgeNormal1 = block(planeBody)->getEdgeNormal(edge1);

		Body* body1 = getPrimitive(planeBody)->getBody();
		Body* body0 = getPrimitive(edgeBody)->getBody();
		ContactConnector* matched = matchContactConnector(body0, body1, EDGE_EDGE_PLANE_PAIR, edgeNormal0, edgeNormal1);

		Block* geometry0 = GEO_BLOCK(edgeBody);
		std::pair<int, float> saved;
		saved.second = geometry0->getGridSize()[edgeNormal0 % 3];
		saved.first = planeID;

		const G3D::Vector3* offset1 = GEO_BLOCK(planeBody)->getEdgeVertex(edge1);
		const G3D::Vector3* offset0 = geometry0->getEdgeVertex(edge0);
		matched->setEdgeEdgePlane(offset0, offset1, edgeNormal0, edgeNormal1, (NormalId)saved.first, saved.second);
	}
}

// 00659330: translated from its byte-exact mined analog against the 2007 rbxgs donor headers (donor_translate.py); byte-proved standalone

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
// hidden result pointer, shift, point) writes six floats. Name and AABox result type inferred from the +0..0x14 store layout.
// NEAR MISS (92 of 94 B): target prefix through the (value + 1) sums matches; the target multiplies the three sums by one
// shared `fld st(0)`-duplicated cell (fld st0, fld st0, fmulp st5, fld st0, fmulp st3, fmulp st3) where this form emits
// two fewer dups. Rejected: AABox result (zero-inits the output), named cell float, per-component multiplies.
#include <G3D/Vector3.h>

namespace RBX {

struct CellBounds { G3D::Vector3 lo, hi; CellBounds(const G3D::Vector3& l, const G3D::Vector3& h) : lo(l), hi(h) {} };   // INFERRED: six floats at +0..0x14

CellBounds sub_006594b0(int shift, const G3D::Vector3& value)
{
	G3D::Vector3 hiScaled = (value + G3D::Vector3(1.0f, 1.0f, 1.0f)) * (float)(SpatialHash::gridSize << shift);
	G3D::Vector3 loScaled = value * (float)(SpatialHash::gridSize << shift);
	return CellBounds(loScaled, hiScaled);
}

}
