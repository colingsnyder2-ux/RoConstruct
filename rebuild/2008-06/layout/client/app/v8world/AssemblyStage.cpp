// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#include "AppUnit66C/AssemblyStage.h"
#include "v8world/Joints2008.h"
#include "v8world/SleepStage2008.h"
#include "v8world/SimJobStage2008.h"
#include "util/Profiling.h"
#include "v8world/Contact2008.h"
#include "v8world/Primitive2008.h"
#include "v8world/AssemblyLayout.h"

namespace RBX
{
	IStage::StageType AssemblyStage::getStageType()
	{
		return ASSEMBLY_STAGE;
	}

	SleepStage::SleepStage(IStage* upstream, World* world)
	    : IWorldStage(upstream, new SimJobStage(this, world), world),
	      numContactsInStage(0),
	      numContactsInKernel(0),
	      throttling(false),
	      uiStepId(-1),
	      field1d8(0),
	      externalBodyForceAdded(false),
	      profilingCollision(new Profiling::CodeProfiler("Collision")),
	      profilingWake(new Profiling::CodeProfiler("Wake")),
	      profilingSleep(new Profiling::CodeProfiler("Sleep"))
	{
	}

	AssemblyStage::AssemblyStage(IStage* upstream, World* world)
	    : IWorldStage(upstream, new SleepStage(this, world), world)
	{
	}

	AssemblyStage::~AssemblyStage() {}

	void AssemblyStage::stepWorld(int worldStepId, int uiStepId, bool throttling, bool moveBodiesTest)
	{
		for (std::set<Joint*>::iterator it = joints.begin(); it != joints.end(); ++it)
			(*it)->stepWorld();
		IStage::stepWorld(worldStepId, uiStepId, throttling, moveBodiesTest);
	}

	void AssemblyStage::wakeAssembly(Assembly* assembly)
	{
		static_cast<SleepStage*>(getDownstream())->onWakeUpRequest(assembly, false);
	}

	void AssemblyStage::onAssemblyAdded(Assembly* assembly)
	{
		assembly->putInStage(this);
		static_cast<SleepStage*>(getDownstream())->onAssemblyAdded(assembly);
	}

	void AssemblyStage::onAssemblyRemoving(Assembly* assembly)
	{
		static_cast<SleepStage*>(getDownstream())->onAssemblyRemoving(assembly);
		assembly->removeFromStage(this);
	}

	void AssemblyStage::onEdgeAdded(Edge* e)
	{
		// INFERRED: both assemblies' externalEdgesDirty (+0x14) is set before the edge enters the stage.
		Assembly* a0 = e->getPrimitive(0)->getAssemblyNoCheck();
		Assembly* a1 = e->getPrimitive(1)->getAssemblyNoCheck();
		a0->externalEdgesDirty = true;
		a1->externalEdgesDirty = true;

		e->putInStage(this);

		if (e->getEdgeType() == Edge::CONTACT)
		{
			Joint* j = Primitive::getJoint(e->getPrimitive(0), e->getPrimitive(1));
			if (!j || !j->downstreamOfStage(this))
				getDownstreamWS()->onEdgeAdded(e);
		}
		else
		{
			Contact* c = Primitive::getContact(e->getPrimitive(0), e->getPrimitive(1));
			if (c && c->downstreamOfStage(this))
				getDownstreamWS()->onEdgeRemoving(c);

			getDownstreamWS()->onEdgeAdded(e);

			Joint* j = static_cast<Joint*>(e);
			if (j->canStepWorld())
				joints.insert(j);
		}
	}
}

#undef _RELEASEASSERT
#define NATIVE_CLUMP_DECL

namespace RBX
{
	void AssemblyStage::onEdgeRemoving(Edge* e)
	{
		Assembly* a0 = e->getPrimitive(0)->getAssemblyNoCheck();
		Assembly* a1 = e->getPrimitive(1)->getAssemblyNoCheck();
		a0->externalEdgesDirty = true;
		a1->externalEdgesDirty = true;

		if (e->downstreamOfStage(this))
			getDownstreamWS()->onEdgeRemoving(e);

		if (e->getEdgeType() != Edge::CONTACT)
		{
			Joint* j = static_cast<Joint*>(e);
			joints.erase(j);
			j->canStepWorld(); // INFERRED: slot 11 is called and its result unused

			Contact* c = Primitive::getContact(e->getPrimitive(0), e->getPrimitive(1));
			if (c && c->inStage(this))
				getDownstreamWS()->onEdgeAdded(c);
		}

		e->removeFromStage(this);
	}
}
