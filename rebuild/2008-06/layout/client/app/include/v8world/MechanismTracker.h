// MechanismTracker.h
// Declares MechanismTracker.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <stddef.h>

namespace RBX
{
	class SimJob;

	class MechanismTracker
	{
	private:
		SimJob* simJob;                                  // +0x0

		// 005e5320 (donor: private; tests/record_native_network_physics.py binds ?stopTracking@MechanismTracker@RBX@@AAEXXZ)
		void stopTracking();

	public:
		MechanismTracker()
			: simJob(NULL)
		{
		}
		~MechanismTracker()                              // out-of-line copy 004c99b0 (`jmp 005e5320`)
		{
			stopTracking();
		}

		bool tracking();                                 // 005e50e0 ?tracking@MechanismTracker@RBX@@QAE_NXZ (registry)
		SimJob* getSimJob();                             // 0071f210 (ICF-folded getter; donor getMechanism; analog name)
		void setSimJob(SimJob* job);                     // 005e5350 (donor setMechanism; analog name)
	};
}
