// =============================================================================
// CleanStage__CleanStageRecovery_0064a420.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CleanStage__CleanStageRecovery_0064a420.cpp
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

#include "v8world/CleanStage2008.h"
#include "v8world/JointStage2008.h"
#include "v8world/Joints2008.h"

namespace RBX
{
	void CleanStage::sub_0064a420(Joint* j, Primitive* nulling)
	{
		if (j->downstreamOfStage(this))
			static_cast<IWorldStage*>(getDownstream())->onEdgeRemoving(j);
	}

	void CleanStage::sub_0064a460(Joint* j, Primitive* p)
	{
		if (j->getPrimitive(0) && j->getPrimitive(1) && j->getPrimitive(0) != j->getPrimitive(1))
		{
			if (!j->downstreamOfStage(this))
				static_cast<IWorldStage*>(getDownstream())->onEdgeAdded(j);
		}
		else
		{
			if (j->downstreamOfStage(this))
				static_cast<IWorldStage*>(getDownstream())->onEdgeRemoving(j);
		}
	}

	void CleanStage::sub_0064a510(Edge* e)
	{
		if (e->downstreamOfStage(this))
			static_cast<IWorldStage*>(getDownstream())->onEdgeRemoving(e);
		e->removeFromPipeline(this);
	}
}
