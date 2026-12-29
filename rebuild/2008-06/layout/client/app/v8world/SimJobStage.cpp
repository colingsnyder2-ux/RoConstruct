// SimJobStage.cpp
// Physics stage that gives each assembly a simulation job.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/SimJobStage.h"
#include "v8world/Edge.h"
#include "v8world/AssemblyLayout.h"
#include "v8kernel/Kernel.h"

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

		SimJobStage::SimJobStage(IStage* upstream, World* world) : IWorldStage(upstream, new Kernel(this), world) {}
}

#include "v8world/IMoving.h"

namespace RBX
{
	IMovingManager::~IMovingManager() {}

	IMoving::IMoving() : iMovingManager(NULL), stepsToSleep(0) {}

	// makeMoving and moved have no out-of-line copy in the image; inlined into notifyMoved / setMovingManager.
	void IMovingManager::moved(IMoving* iMoving)
	{
		moving.insert(iMoving);
	}

	// Ends aggregation and tells the manager the object moved.
	void IMoving::makeMoving()
	{
		onCanAggregateChanged(false);
		if (iMovingManager)
			iMovingManager->moved(this);
	}

	// Wakes a sleeping object and adds it to the moving set.
	void IMoving::notifyMoved(void)
	{
		if (stepsToSleep == 0)
		{
			stepsToSleep = 30;
			onCanAggregateChanged(false);
			if (iMovingManager != 0)
			{
				iMovingManager->moving.insert(this);
			}
		}
	}

	IMovingManager::IMovingManager()
	{
		current = moving.end();
	}

	// Removes an object from the moving set while keeping the iterator valid.
	void IMovingManager::remove(IMoving* iMoving)
	{
		if (current != moving.end() && *current == iMoving)
			current = moving.erase(current);
		else
			moving.erase(iMoving);
	}

	// Counts down each moving object and removes those that reached sleep.
	void IMovingManager::onMovingHeartbeat()
	{
		current = moving.begin();
		while (current != moving.end())
		{
			IMoving* iMoving = *current;
			if (iMoving->stepsToSleep > 1)
			{
				iMoving->stepsToSleep--;
				++current;
			}
			else
			{
				iMoving->stepsToSleep = 0;
				iMoving->onCanAggregateChanged(true);
				remove(iMoving);
			}
		}
	}

	// Moves the object from one moving manager to another.
	void IMoving::setMovingManager(IMovingManager* _iMovingManager)
	{
		if (iMovingManager != 0)
		{
			iMovingManager->remove(this);
		}
		iMovingManager = _iMovingManager;
		if (_iMovingManager != 0 && stepsToSleep > 0)
		{
			onCanAggregateChanged(false);
			if (iMovingManager != 0)
			{
				IMoving* m = this;
				iMovingManager->moving.insert(m);
			}
		}
	}
}
