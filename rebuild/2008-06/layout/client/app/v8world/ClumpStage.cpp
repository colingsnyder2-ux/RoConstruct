// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/ClumpStage2008.h"
#include "v8world/Joints2008.h"
#include "v8world/Primitive2008.h"
#define NATIVE_CLUMP_DECL // the native 2008 RBX::Clump / RBX::Assembly (getCanSleep inline, onPrimitiveCanSleepChanged 005e6530)
#include "v8world/SleepStage2008.h"
#include "v8world/CleanStage2008.h"
#include "v8world/JointStage2008.h"

namespace RBX
{
	Joint* getJoint(Primitive* p, Joint::JointType jointType);

	void ClumpStage::onPrimitiveRemoving(Primitive* p)
	{
		Joint* j = p->getFirstJoint();
		static_cast<IWorldStage*>(getDownstream())->onEdgeRemoving(j);
		static_cast<TreeStage*>(getDownstream())->onPrimitiveRemoving(p);
		j->removeFromPipeline(this);
		delete j;
		p->removeFromStage(this);
	}

	void ClumpStage::onPrimitiveAdded(Primitive* p)
	{
		p->putInStage(this);
		static_cast<TreeStage*>(getDownstream())->onPrimitiveAdded(p);

		Joint* joint;

		if (p->getAnchor())
			joint = new AnchorJoint(p);
		else
			joint = new FreeJoint(p);

		joint->putInStage(this);
		static_cast<IWorldStage*>(getDownstream())->onEdgeAdded(joint);
	}

	void ClumpStage::stepUi(int uiStepId)
	{
		for (std::set<Edge*>::iterator it = set10.begin(); it != set10.end(); ++it)
			static_cast<Joint*>(*it)->stepUi(uiStepId);
	}

	void ClumpStage::onPrimitiveAddedAnchor(Primitive* p)
	{
		Joint* freeJoint = getJoint(p, Joint::FREE_JOINT);
		Joint* anchorJoint = new AnchorJoint(p);
		anchorJoint->putInStage(this);
		static_cast<IWorldStage*>(getDownstream())
		    ->onEdgeAdded(anchorJoint); // plain cast: no rbx_static_cast check in 2008
		onEdgeRemoving(freeJoint);
	}

	void ClumpStage::onPrimitiveRemovedAnchor(Primitive* p)
	{
		Joint* anchorJoint = getJoint(p, Joint::ANCHOR_JOINT);
		Joint* freeJoint = new FreeJoint(p);
		freeJoint->putInStage(this);
		static_cast<IWorldStage*>(getDownstream())->onEdgeAdded(freeJoint);
		onEdgeRemoving(anchorJoint);
	}

	ClumpStage::ClumpStage(IStage* upstream, World* world) : IWorldStage(upstream, new TreeStage(this, world), world) {}

	ClumpStage::~ClumpStage() {}

	void ClumpStage::process()
	{
		static_cast<TreeStage*>(getDownstream())->process();
	}

	void ClumpStage::onPrimitiveCanSleepChanged(Primitive* p)
	{
		static_cast<TreeStage*>(getDownstream())->process();

		Assembly* assembly = p->getAssemblyNoCheck();
		bool before = assembly->getCanSleep();
		assembly->onPrimitiveCanSleepChanged(p);

		if (before != assembly->getCanSleep())
			static_cast<SleepStage*>(findStage(IStage::SLEEP_STAGE))->onWakeUpRequest(assembly, false);
	}

	// 0064a3d0
	int IWorldStage::getMetric(MetricType metricType)
	{
		return getDownstreamWS()->getMetric(metricType);
	}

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

	CleanStage::CleanStage(IStage* upstream, World* world) : IWorldStage(upstream, new JointStage(this, world), world)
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
