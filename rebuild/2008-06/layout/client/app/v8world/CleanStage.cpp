// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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

	void CleanStage::onEdgeRemoving(Edge* e)
	{
		if (e->downstreamOfStage(this))
			getDownstreamWS()->onEdgeRemoving(e);
		e->removeFromPipeline(this);
	}
}
