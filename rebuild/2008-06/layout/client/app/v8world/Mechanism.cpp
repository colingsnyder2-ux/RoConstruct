// Mechanism.cpp
// Keeps mechanism trackers attached to physics simulation jobs.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#include "v8world/MechanismTracker.h"
#include "v8world/SimJob2008.h"
#include "util/StlExtra.h"
#include "v8world/Primitive2008.h"
#define NATIVE_CLUMP_DECL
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
