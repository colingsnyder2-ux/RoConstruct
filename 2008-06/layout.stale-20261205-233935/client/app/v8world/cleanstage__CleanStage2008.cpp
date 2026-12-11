// =============================================================================
// cleanstage__CleanStage2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/cleanstage__CleanStage2008.cpp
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
#include "v8world/Primitive.h"

namespace RBX
{
	CleanStage::CleanStage(IStage* upstream, World* world)
		: IWorldStage(upstream, new JointStage(this, world), world)
	{
	}

	IStage::StageType CleanStage::getStageType()
	{
		return CLEAN_STAGE;
	}

	void CleanStage::onPrimitiveAdded(Primitive* p)
	{
		p->putInStage(this);
		getJointStage()->onPrimitiveAdded(p);
	}

	void CleanStage::onPrimitiveRemoving(Primitive* p)
	{
		getJointStage()->onPrimitiveRemoving(p);
		p->removeFromPipeline(this);
	}

	void CleanStage::onJointPrimitiveNulling(Joint* j, Primitive* nulling)
	{
		if (j->downstreamOfStage(this))
			getDownstreamWS()->onEdgeRemoving(j);
	}

	void CleanStage::onJointPrimitiveSet(Joint* j, Primitive* p)
	{
		if (j->getPrimitive(0) && j->getPrimitive(1) && j->getPrimitive(0) != j->getPrimitive(1))
		{
			if (!j->downstreamOfStage(this))
				getDownstreamWS()->onEdgeAdded(j);
		}
		else
		{
			if (j->downstreamOfStage(this))
				getDownstreamWS()->onEdgeRemoving(j);
		}
	}

	void CleanStage::onEdgeAdded(Edge* e)
	{
		e->putInStage(this);
		if (e->getPrimitive(0) && e->getPrimitive(1) && e->getPrimitive(0) != e->getPrimitive(1))
			// STOPGAP: the downstream pointer is an IWorldStage from this pipeline's constructor.
			static_cast<IWorldStage*>(getDownstream())->onEdgeAdded(e);
	}

	void CleanStage::onEdgeRemoving(Edge* e)
	{
		if (e->downstreamOfStage(this))
			getDownstreamWS()->onEdgeRemoving(e);
		e->removeFromPipeline(this);
	}
}
