// SimJobStage.h
// Stage that groups assemblies into simulation jobs.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <list>
#include "v8world/IWorldStage.h"
#include "v8world/SimJob.h" // getNextSimJob reads SimJob::stageIterator (+0x1c)

struct NativeKernelStagesLayout;

namespace RBX
{
	class Assembly;
	class SimJob;
	class Edge;
	class World;
	class MechanismTracker; // v8world/MechanismTracker.h (reportMechanisms)

	class SimJobStage : public IWorldStage
	{
		friend struct ::NativeKernelStagesLayout; // tests/NativeKernelStagesLayout.cpp offset asserts

	private:
		std::list<SimJob*> simJobs;                       // +0x10

	public:
		SimJobStage(IStage* upstream, World* world);      // 0064d300 (SimJobStage2008Ctor.cpp: 2008 Kernel)
		virtual ~SimJobStage()                            // slot 0 (??_G 0064d380)
		{
		}
		virtual StageType getStageType();                 // slot 1 (005cb9d0; opt-in kernel-stages IStage)
		virtual void onEdgeAdded(Edge* e);                // slot 4 (0064d060)
		virtual void onEdgeRemoving(Edge* e);             // slot 5 (0064d090)

		void addSimJob(SimJob* job);                      // 0064d1e0 (`jmp 0064d0f0`; analog name)
		void removeSimJob(SimJob* job);                   // 0064d1f0 (`jmp 0064d180`; analog name)
		void addAssembly(Assembly* a);                    // 0064d200 (analog name; SleepStage 0064ae90 calls it)
		void removeAssembly(Assembly* a);                 // 0064d2a0 (analog name; SleepStage 0064ae90 / 0064b0a0 / 0064c470)
		void notifyMovingPrimitives();                    // 0064d3d0 (openrbx name; caller 005e9fd0)

		// 004cbad0 (instantiation Class = Network::RoundRobinPhysicsSender::JobSender; thiscall on the stage, ret 0xc;
		// registry placeholder func_004cbad0). Donor name and signature: SimJobStage::reportMechanisms(Class& callback,
		// MechanismTracker& tracker, const Mechanism* ignore) (tools/rbxgs v8world/SimJobStage.h; the donor body is not
		// in the tree). Body from the binary: return at once when simJobs.size() (+0x28) is 0; when the tracker is not
		// tracking (005e50e0) it starts at *simJobs.begin() (head +0x24, checked deref) through setSimJob 005e5350; then
		// visits at most simJobs.size() jobs from the tracked one (getter 0071f210), stepping with getNextSimJob 004cb480
		// before reporting, skips `ignore`, stops when callback.report (JobSender::report 004cac30) returns false, and
		// finally points the tracker at the next unvisited job. Caller: RoundRobinPhysicsSender::sendPackets 004cd420.
		template<typename Class>
		void reportMechanisms(Class& callback, MechanismTracker& tracker, const SimJob* ignore)
		{
			if (simJobs.empty())
			{
				return;
			}
			if (!tracker.tracking())
			{
				tracker.setSimJob(*simJobs.begin());
			}
			size_t i = 0;
			SimJob* next = tracker.getSimJob();
			while (i < simJobs.size())
			{
				SimJob* job = next;
				++i;
				next = getNextSimJob(job);
				if (job != ignore && !callback.report(job))
				{
					break;
				}
			}
			tracker.setSimJob(next);
		}

	private:
		void insertSimJob(SimJob* job);                   // 0064d0f0 (analog name)
		void eraseSimJob(SimJob* job);                    // 0064d180 (analog name)

		SimJob* getNextSimJob(SimJob* job)                // 004cb480 (folded COMDAT; analog name)
		{
			std::list<SimJob*>::iterator it = job->stageIterator;
			++it;
			return (it == simJobs.end()) ? *simJobs.begin() : *it;
		}
	};
}
