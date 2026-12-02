// =============================================================================
// IWorldStage.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/IWorldStage.cpp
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

// 2008-06 IWorldStage::getMetric (inactive): slot 6 of every 2008 world-stage vtable that does not override it
// (CleanStage 0084b05c, JointStage 0084cf64, ClumpStage, AssemblyStage, SimJobStage 0084b174) holds 0064a3d0, a tail
// call of the downstream stage's slot 6. The donor v8world/IWorldStage.h declares getMetric without a body; this unit
// supplies it (in 2008 the body sits among the CleanStage COMDATs, so it is header-inline there: see PROPOSALS in
// tests/record_native_kernel_stages.py). Verified by that recorder.
#include "v8world/IWorldStage.h"

namespace RBX
{
	// 0064a3d0
	int IWorldStage::getMetric(MetricType metricType)
	{
		return getDownstreamWS()->getMetric(metricType);
	}
}

// 2008-06 native RBX::ClumpStage::onEdgeAdded 0064cec0 and onEdgeRemoving 0064cf10 (inactive). Evidence in
// native-headers/v8world/ClumpStage2008.h; vtable 0084b14c slots 4 / 5. Both bodies read the edge's slot 3
// (Edge::getEdgeType, JOINT == 0) and, for joints, the edge's slot 12 (Joint::canStepUi, offset 0x30), maintain the
// +0x10 set of Edge* pointers, and reach the IWorldStage base bodies (native-classes/AppUnit668IWorldStage.cpp:
// 00669cf0 onEdgeAdded / 00669d10 onEdgeRemoving) through a qualified non-virtual call. The call order differs per
// slot: onEdgeAdded forwards to the base first and then maintains the set; onEdgeRemoving erases from the set first
// and then forwards. The +0x10 set stores the Edge* argument itself (mov [local], esi; lea arg, &local).
// IWorldStage::onEdgeAdded / onEdgeRemoving come from the donor IWorldStage (included via ClumpStage2008.h); both
// bodies are built by native-classes/AppUnit668IWorldStage.cpp.
#include "v8world/ClumpStage2008.h"
#include "v8world/Joints2008.h"

namespace RBX
{
	// 0064cec0
	void ClumpStage::onEdgeAdded(Edge* e)
	{
		IWorldStage::onEdgeAdded(e);
		if (e->getEdgeType() == Edge::JOINT)
		{
			Joint* joint = static_cast<Joint*>(e);
			Edge* entry = e;
			if (joint->canStepUi())
				set10.insert(entry);
		}
	}

	// 0064cf10
	void ClumpStage::onEdgeRemoving(Edge* e)
	{
		if (e->getEdgeType() == Edge::JOINT)
		{
			Joint* joint = static_cast<Joint*>(e);
			Edge* entry = e;
			if (joint->canStepUi())
				set10.erase(entry);
		}
		IWorldStage::onEdgeRemoving(e);
	}
}
