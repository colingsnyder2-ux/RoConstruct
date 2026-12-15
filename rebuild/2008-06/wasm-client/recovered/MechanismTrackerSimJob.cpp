// 2008-06 RBX::MechanismTracker::setSimJob 005e5350 / getSimJob 0071f210 (v8world/MechanismTracker.h). Same bodies as
// the analog-name rows Mechanism::setSimJob in native-classes/SimJob2008.cpp, written on the MechanismTracker header
// (companion of native-classes/MechanismTrackerStop.cpp, which defines stopTracking 005e5320).
#include "v8world/MechanismTracker.h"
#include <vector>

namespace RBX
{
	// INFERRED: local SimJob layout as in MechanismTrackerStop.cpp (real class v8world/SimJob2008.h); only the
	// tracker vector at +0x4 is touched.
	class SimJob
	{
	public:
		void* vptr;                                    // +0x0 INFERRED: not read here
		std::vector<MechanismTracker*> mechanisms;     // +0x4
	};

	// 0071f210: ICF-folded `mov eax, [ecx]; ret`
	SimJob* MechanismTracker::getSimJob()
	{
		return simJob;
	}

	// 005e5350
	void MechanismTracker::setSimJob(SimJob* job)
	{
		stopTracking();
		if (job)
		{
			job->mechanisms.push_back(this);
			simJob = job;
		}
	}
}
