// 2008-06 native RBX::helpers of SpatialHash::onPrimitiveExtentsChanged: unionOf 006595d0, floorCells 006592b0, computeMinMax 00659510 (skeletons: mined analogs src/2008-06/0065a950.cpp / 0065a5d0.cpp / 006595d0.cpp).
// SpatialHash2008.h is read-only and lacks SpatialBox / changeMinMax / computeMinMax, so this unit includes the copy in
// native-headers/_scratch_spatial (original plus those declarations); drop the /I flag when the owner adds them.
#include "v8world/SpatialHash2008.h"
#include "v8world/Primitive2008.h"
#include "v8world/Contact2008.h"
#include "v8world/ContactManager2008.h"
#include "util/Extents.h"
#include <algorithm>
#include <cmath>
#include <G3D/g3dmath.h>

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

	// 00659510 (cdecl): the extents' min / max scaled by 1 / (gridSize << level) and floored to int cells.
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

// Draft of RBX::Primitive::getJoint (005e7ce0), the joint sibling of Contact rows (005e7d30).
// Verified via agent_prove.py against the native header; the declaration landed in v8world/Primitive2008.h.
#undef _RELEASEASSERT
#include "v8world/Joints2008.h"

namespace RBX
{
	// 005e7ce0: pick the primitive whose joint list is smaller and walk it; the joint is the edge whose other
	// primitive is the other argument. Edge and joint lists are the EdgeList at Primitive +0x34
	// (owner +0x34, G3D::Array<Edge*> edges +0x38 (data +0x38, num +0x3c), G3D::Array<Primitive*> otherPrimitives
	// +0x44, sizes num at +0x48).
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

// 2008-06 native RBX::SimJobStage constructor (inactive); evidence in native-headers/v8world/SimJobStage2008.h.
// Split from native-classes/SimJobStage2008.cpp because it news the 2008 Kernel (native-headers/v8kernel/Kernel2008.h,
// 0x24), which cannot share a unit with the donor v8world/Edge.h (IPipelined.h includes the donor v8kernel/Kernel.h).
// Verified by tests/record_native_kernel_stages.py: the constructor 0064d300 and the scalar deleting destructor
// 0064d380 (the destructor is inline; vtable 0084b174 is emitted here).
#include "v8world/SimJobStage2008.h"
#include "v8world/SimJob2008.h"
#include "v8kernel/Kernel2008.h"

namespace RBX
{
	// 0064d300
	SimJobStage::SimJobStage(IStage* upstream, World* world)
		: IWorldStage(upstream, new Kernel(this), world)
	{
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::SimJob *> >;
template class std::allocator<RBX::SimJob *>;
template class std::allocator<std::_List_nod<RBX::SimJob *,std::allocator<RBX::SimJob *> >::_Node *>;
template class std::allocator<std::_List_nod<RBX::SimJob *,std::allocator<RBX::SimJob *> >::_Node>;
