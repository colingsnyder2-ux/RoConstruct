// =============================================================================
// MechanismTrackerStop.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/MechanismTrackerStop.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
