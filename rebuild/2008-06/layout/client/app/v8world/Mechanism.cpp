// Mechanism.cpp
// Keeps mechanism trackers attached to physics simulation jobs.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/MechanismTracker.h"
#include "v8world/SimJob.h"
#include "util/StlExtra.h"
#include "v8world/Primitive.h"
#include "v8world/AssemblyLayout.h"

namespace RBX
{
	// True if attached to a simulation job.
	bool MechanismTracker::tracking()
	{
		if (this->simJob)
			return true;
		return false;
	}

	// Returns the simulation job of a primitive's assembly, or null.
	SimJob* SimJob::getSimJobFromPrimitive(const Primitive* primitive)
	{
		Assembly* assembly;
		if (primitive && (assembly = primitive->getAssembly()))
			return assembly->getSimJob();
		return 0;
	}

	SimJob::SimJob() {}

	AssemblySimJob::AssemblySimJob(Assembly* assembly) : assembly(assembly) {}

	// Detaches from the current simulation job.
	void MechanismTracker::stopTracking()
	{
		if (simJob)
		{
			fastRemoveShort(simJob->mechanisms, this);
			simJob = NULL;
		}
	}

	SimJob* MechanismTracker::getSimJob()
	{
		return simJob;
	}

	// Moves the tracker to another simulation job.
	void MechanismTracker::setSimJob(SimJob* job)
	{
		stopTracking();
		if (job)
		{
			job->mechanisms.push_back(this);
			simJob = job;
		}
	}

	// Moves every tracker from one job to another.
	void SimJob::transferMechanisms(SimJob* from, SimJob* to)
	{
		while (!from->mechanisms.empty())
		{
			from->mechanisms.back()->setSimJob(to);
		}
	}
}

#include "v8world/IPipelined.h"
#include "v8kernel/Kernel.h"

namespace RBX
{
	// Walks up or down the stage chain to the requested stage type.
	IStage* IPipelined::getStage(IStage::StageType stageType) const
	{
		IStage* stage = currentStage;
		while (stage->getStageType() != stageType)
		{
			stage = static_cast<int>(stage->getStageType()) > static_cast<int>(stageType) ? stage->getUpstream()
			                                                                              : stage->getDownstream();
		}
		return stage;
	}

	void IPipelined::removeFromPipeline(IStage*)
	{
		currentStage = NULL;
	}

	void IPipelined::putInKernel(Kernel* kernel)
	{
		currentStage = kernel;
	}

	void IPipelined::putInPipeline(IStage* stage)
	{
		currentStage = stage;
	}

	void IPipelined::putInStage(IStage* stage)
	{
		currentStage = stage;
	}

	void IPipelined::removeFromStage(IStage*)
	{
		currentStage = currentStage->getUpstream();
	}

	Kernel* IPipelined::getKernel() const
	{
		return static_cast<Kernel*>(getStage(static_cast<IStage::StageType>(7)));
	}

	void IPipelined::removeFromKernel()
	{
		currentStage = currentStage->getUpstream();
	}
}
