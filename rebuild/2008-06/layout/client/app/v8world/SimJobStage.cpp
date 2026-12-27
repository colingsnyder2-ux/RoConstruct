// SimJobStage.cpp
// Physics stage that gives each assembly a simulation job.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/SimJobStage2008.h"
#include "v8world/Edge.h"
#define NATIVE_IPIPELINED2008_DONOR
#define NATIVE_CLUMP_DECL // the native 2008 RBX::Clump / RBX::Assembly (+0x40 SimJob back-link)
#include "v8world/AssemblyLayout.h"
#include "v8kernel/Kernel2008.h"

namespace RBX
{
	IStage::StageType SimJobStage::getStageType()
	{
		return SIMJOB_STAGE;
	}

	void SimJobStage::onEdgeAdded(Edge* e)
	{
		e->putInStage(this);
		e->putInKernel(getKernel());
	}

	void SimJobStage::onEdgeRemoving(Edge* e)
	{
		e->removeFromKernel();
		e->removeFromStage(this);
	}

	// Adds a job to the list and links it to its assembly.
	void SimJobStage::insertSimJob(SimJob* job)
	{
		if (job->getAssembly())
		{
			job->getAssembly()->setSimJob(job);
		}
		simJobs.push_back(job);
		job->stageIterator = --simJobs.end();
	}

	void SimJobStage::addSimJob(SimJob* job)
	{
		insertSimJob(job);
	}

	// Removes a job, moving its mechanisms to another job.
	void SimJobStage::eraseSimJob(SimJob* job)
	{
		SimJob* other = (simJobs.size() > 1) ? getNextSimJob(job) : NULL;
		SimJob::transferMechanisms(job, other);
		simJobs.erase(job->stageIterator);
		if (job->getAssembly())
		{
			job->getAssembly()->setSimJob(NULL);
		}
	}

	void SimJobStage::removeSimJob(SimJob* job)
	{
		eraseSimJob(job);
	}

	// Puts an assembly into the kernel and gives it a job.
	void SimJobStage::addAssembly(Assembly* a)
	{
		a->putInStage(this);
		a->putInKernel(getKernel());
		getKernel()->insertBody(a->getBody());
		insertSimJob(new AssemblySimJob(a));
	}

	// Deletes the assembly's job and removes it from the kernel.
	void SimJobStage::removeAssembly(Assembly* a)
	{
		SimJob* job = a->getSimJob();
		eraseSimJob(job);
		delete job;
		getKernel()->removeBody(a->getBody());
		a->removeFromKernel();
		a->removeFromStage(this);
	}

	// Notifies the job's assembly that it moved.
	static void notifyJobMovingPrimitives(SimJob* job)
	{
		if (job->getAssembly())
		{
			job->getAssembly()->notifyMoved();
		}
	}

	void SimJobStage::notifyMovingPrimitives()
	{
		std::for_each(simJobs.begin(), simJobs.end(), notifyJobMovingPrimitives);
	}

	//: the constructor 0064d300 and the scalar deleting destructor
	// 0064d380 (the destructor is inline; vtable 0084b174 is emitted here).

		// 0064d300
		SimJobStage::SimJobStage(IStage* upstream, World* world) : IWorldStage(upstream, new Kernel(this), world) {}
}
