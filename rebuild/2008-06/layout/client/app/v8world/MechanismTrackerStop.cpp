// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#undef _RELEASEASSERT
#include "v8world/MechanismTracker.h"
#include <vector>
#include <algorithm> // std::find for util/StlExtra.h (it does not include it)
#include "util/StlExtra.h" // fastRemoveShort 005e5200

namespace RBX
{
	// INFERRED: local SimJob layout (the real class is v8world/SimJob2008.h, whose +0x4 vector holds Mechanism* under the
	// analog name); only the vector of trackers at +0x4 is needed here. The header forward-declares RBX::SimJob.
	class SimJob
	{
	public:
		void* vptr;                                    // +0x0 INFERRED: not read here
		std::vector<MechanismTracker*> mechanisms;     // +0x4
	};

	void MechanismTracker::stopTracking()
	{
		if (simJob)
		{
			fastRemoveShort(simJob->mechanisms, this);
			simJob = NULL;
		}
	}
}
