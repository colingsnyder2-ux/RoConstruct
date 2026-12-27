#pragma once
#include <boost/scoped_ptr.hpp>
#include "v8world/IWorldStage.h"
#include "util/Profiling.h"

namespace RBX
{
	// Workspace.cpp's view of the 2008 SleepStage (whole class: v8world/SleepStage2008.h, which cannot be included next to
	// the old v8world/World.h): only the three profilers WorkspaceStatsItem 005a5c90 reads.
	class SleepStage
	{
		char unknown0[0x1e0];

	public:
		boost::scoped_ptr<Profiling::CodeProfiler> profilingCollision;   // +0x1e0
		boost::scoped_ptr<Profiling::CodeProfiler> profilingWake;        // +0x1e4
		boost::scoped_ptr<Profiling::CodeProfiler> profilingSleep;       // +0x1e8
	};
}
